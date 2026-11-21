// Copyright (C) 2026 Jon S. Lindberg
// SPDX-License-Identifier: LGPL-3.0-or-later

#include "TreeParserVirtualDispatch.h"

#include "NameIdentity.h"
#include "OperationIdentity.h"
#include "TreeParser.h"
#include "TreeParserComments.h"
#include "TreeParserOperation.h"
#include "TreeParserStatement.h"
#include "TreeParserType.h"
#include "UMLImplementations.h"

#include <CombinedFragment.h>
#include <Comment.h>
#include <InteractionConstraint.h>

#include <clang/AST/CXXInheritance.h>
#include <clang/AST/ExprCXX.h>
#include <clang/AST/ParentMapContext.h>
#include <clang/Basic/SourceManager.h>

#include <algorithm>
#include <map>
#include <set>
#include <unordered_map>
#include <utility>

namespace
{
using clang::CXXRecordDecl;
using BasePath = std::vector<const CXXRecordDecl *>;

const CXXRecordDecl * recordOf(clang::QualType type)
{
	if (type->isPointerType())
		type = type->getPointeeType();

	const auto *	record	= type->getAsCXXRecordDecl();

	return record ? record->getCanonicalDecl() : nullptr;
}

bool isBaseConversion(const clang::CastExpr & cast)
{
	return cast.getCastKind() == clang::CK_DerivedToBase ||
	  cast.getCastKind() == clang::CK_UncheckedDerivedToBase;
}

void prependBasePath(BasePath & path, const clang::CastExpr & cast)
{
	BasePath	prefix;

	for (const auto *base : cast.path())
		prefix.push_back(recordOf(base->getType()));

	path.insert(path.begin(), prefix.begin(), prefix.end());
}

const clang::Expr * staticReceiver(const clang::Expr * expression, BasePath & path)
{
	expression	= expression->IgnoreParens();

	while (const auto *cast = llvm::dyn_cast<clang::ImplicitCastExpr>(expression))
	{
		if (isBaseConversion(*cast))
			prependBasePath(path, *cast);
		else if (cast->getCastKind() != clang::CK_NoOp && cast->getCastKind() != clang::CK_LValueToRValue)
			break;

		expression	= cast->getSubExpr()->IgnoreParens();
	}

	return expression;
}

bool inConstructorOrDestructor(const clang::CXXMemberCallExpr & call,
  const clang::CXXMethodDecl & method, const CXXRecordDecl * record)
{
	clang::ASTContext &	context	= method.getASTContext();
	auto			node	= clang::DynTypedNode::create(call);

	for (auto parents = context.getParents(node); parents.size() == 1; parents = context.getParents(node))
	{
		node	= parents[0];

		if (const auto *function = node.get<clang::FunctionDecl>())
		{
			const auto *	enclosingMethod	= llvm::dyn_cast<clang::CXXMethodDecl>(function);

			return enclosingMethod && enclosingMethod->getParent()->getCanonicalDecl() == record &&
			  llvm::isa<clang::CXXConstructorDecl, clang::CXXDestructorDecl>(enclosingMethod);
		}
	}

	return false;
}

void restrictReceiver(TreeParserVirtualDispatch::Call & result,
  const clang::CXXMemberCallExpr & call, const clang::Expr * expression)
{
	//
	// An explicit upcast identifies the originating subobject even if its dynamic type is unknown.
	// Keep these edges separate from the implicit conversion for member access.
	//
	BasePath	path;

	expression	= expression->IgnoreParens();

	while (true)
	{
		if (const auto *cast = llvm::dyn_cast<clang::CastExpr>(expression))
		{
			if (isBaseConversion(*cast))
				prependBasePath(path, *cast);
			else if (cast->getCastKind() != clang::CK_NoOp && cast->getCastKind() != clang::CK_LValueToRValue)
				break;

			expression	= cast->getSubExpr()->IgnoreParens();
		}
		else if (const auto *temporary = llvm::dyn_cast<clang::MaterializeTemporaryExpr>(expression))
			expression = temporary->getSubExpr()->IgnoreParens();
		else if (const auto *temporary = llvm::dyn_cast<clang::CXXBindTemporaryExpr>(expression))
			expression = temporary->getSubExpr()->IgnoreParens();
		else if (const auto *unary = llvm::dyn_cast<clang::UnaryOperator>(expression);
		  unary && (unary->getOpcode() == clang::UO_AddrOf || unary->getOpcode() == clang::UO_Deref))
			expression = unary->getSubExpr()->IgnoreParens();
		else
			break;
	}

	const auto *	record	= recordOf(expression->getType());

	if (!record)
		return;

	bool	exactObject	= !expression->getType()->isPointerType() && expression->isPRValue();

	if (const auto *reference = llvm::dyn_cast<clang::DeclRefExpr>(expression))
		exactObject = reference->getDecl()->getType()->isRecordType();

	if (const auto *member = llvm::dyn_cast<clang::MemberExpr>(expression))
		exactObject = member->getMemberDecl()->getType()->isRecordType();

	if (llvm::isa<clang::CXXNewExpr>(expression))
		exactObject = true;

	result.duringConstructionOrDestruction	= llvm::isa<clang::CXXThisExpr>(expression) &&
	  inConstructorOrDestructor(call, *result.method, record);

	if (path.empty() ? record == result.receiver : path.back() == result.receiver)
	{
		result.receiverOrigin = record;
		result.receiverBasePath = std::move(path);
		result.exactObject = exactObject || result.duringConstructionOrDestruction;
	}
}

template<typename Record>
struct Subobject
{
	Record				record;
	unsigned			number;
	std::vector<std::size_t>	bases;
};

class Subobjects
{
	std::vector<Subobject<const CXXRecordDecl *>>		m_nodes;
	std::unordered_map<const CXXRecordDecl *, std::size_t>	m_virtualBases;
	std::unordered_map<const CXXRecordDecl *, unsigned>	m_nonvirtualCounts;

	std::size_t add(const CXXRecordDecl & definition, bool isVirtual)
	{
		const auto *	record	= definition.getCanonicalDecl();
		const auto	index	= m_nodes.size();

		if (isVirtual)
		{
			auto [base, inserted]	= m_virtualBases.try_emplace(record, index);

			if (!inserted)
				return base->second;
		}

		//
		// Clang's final-overrider map numbers nonvirtual occurrences of each class
		// in depth-first declared-base order and uses zero for its virtual base.
		//
		m_nodes.push_back({record, isVirtual ? 0 : ++m_nonvirtualCounts[record], {}});

		for (const auto &base : definition.bases())
		{
			const auto *	baseRecord	= recordOf(base.getType());
			const auto *	baseDefinition	= baseRecord ? baseRecord->getDefinition() : nullptr;

			if (baseDefinition && baseDefinition->isPolymorphic())
			{
				const auto child = add(*baseDefinition, base.isVirtual());
				m_nodes[index].bases.push_back(child);
			}
		}

		return index;
	}

public:
	explicit Subobjects(const CXXRecordDecl & definition) { add(definition, false); }

	const std::vector<Subobject<const CXXRecordDecl *>> &	nodes() const { return m_nodes; }
};

template<typename Record>
const Subobject<Record> * followBasePath(const std::vector<Subobject<Record>> & nodes, const Subobject<Record> & start,
  const std::vector<Record> & path)
{
	const auto *	node	= &start;

	for (const auto & record : path)
	{
		auto	edge	= std::ranges::find_if(node->bases, [&](std::size_t child)
		{
			return nodes[child].record == record;
		});

		if (edge == node->bases.end())
			return nullptr;

		node	= &nodes[*edge];
	}

	return node;
}

template<typename Record, typename Call, typename Function>
void forEachDeclaringSubobject(const std::vector<Subobject<Record>> & nodes, const Call & call,
  const Record & declaringClass, Function append)
{
	const auto	appendForOrigin	= [&](const Subobject<Record> & origin)
	{
		if (origin.record != call.receiverOrigin)
			return;

		const auto *	receiver	= followBasePath(nodes, origin, call.receiverBasePath);

		if (!receiver || receiver->record != call.receiver)
			return;

		const auto *	declaring	= followBasePath(nodes, *receiver, call.declaringBasePath);

		if (declaring && declaring->record == declaringClass)
			append(declaring->number);
	};

	if (call.exactObject)
		appendForOrigin(nodes.front());
	else
		for (const auto & origin : nodes)
			appendForOrigin(origin);
}

const CXXRecordDecl * dispatchDefinition(const CXXRecordDecl & record)
{
	const auto *	definition	= record.getDefinition();

	return definition && !definition->isInvalidDecl() && !definition->isDependentContext() &&
	  definition->isPolymorphic() ? definition : nullptr;
}

using MethodIdentity = std::pair<std::string, std::string>;
using SubobjectTargets = std::map<unsigned, TreeParserVirtualDispatch::Target>;

struct ClassDispatch
{
	bool						isAbstract;
	std::vector<Subobject<std::string>>		nodes;
	std::map<MethodIdentity, SubobjectTargets>	overriders;
};

struct PendingCall
{
	std::shared_ptr<UML::Interactions::CombinedFragment>	fragment;
	std::string						locationComment;
	std::string						receiver;
	MethodIdentity						method;
	std::vector<std::string>				declaringBasePath;
	std::string						receiverOrigin;
	bool							exactObject;
	std::vector<std::string>				receiverBasePath;
	bool							duringConstructionOrDestruction;
	TreeParserVirtualDispatch::Target			selectedDeclaration;
};

std::string dispatchRecordIdentity(const CXXRecordDecl & record, TreeParserVisitor & parser)
{
	const std::string	identity(getRecordIdentity(parser.recordOrdinals(), &record));

	if (record.isExternallyVisible())
		return identity;

	//
	// The same spelling in an anonymous namespace can denote different classes
	// in different translation units, even when both include the same header.
	//
	const clang::SourceManager &	sourceManager(record.getASTContext().getSourceManager());
	const auto			mainFile(sourceManager.getFileEntryRefForID(sourceManager.getMainFileID()));

	return (mainFile ? mainFile->getName().str() : std::string()) + "\n" + identity;
}

MethodIdentity methodIdentity(const clang::CXXMethodDecl & method, TreeParserVisitor & parser)
{
	return {dispatchRecordIdentity(*method.getParent(), parser),
	  buildFunctionDeclSignatureKey(method, [&parser](const clang::QualType & type)
	  {
		return buildMatchingTypeIdentity(type, &parser);
	  })};
}

std::vector<std::string> saveBasePath(const BasePath & path, TreeParserVisitor & parser)
{
	std::vector<std::string>	identities;

	identities.reserve(path.size());

	for (const auto * record : path)
		identities.push_back(dispatchRecordIdentity(*record, parser));

	return identities;
}

void appendAlternative(const PendingCall & call, const TreeParserVirtualDispatch::Target & target,
  const std::string & guardText, const std::string & locationComment)
{
	auto	operand	= std::make_shared<InteractionOperandImpl>();
	auto	guard	= std::make_shared<UML::Interactions::InteractionConstraint>();

	TreeParserOperation::initializeOperand(call.fragment, operand);
	guard->setSpecification(std::make_shared<LiteralStringImpl>(guardText));
	guard->addConstrainedElement(operand);
	operand->setGuard(guard);

	auto	message	= TreeParserStatement::appendFunctionCall(operand, target.operation,
	  target.endpoint->interaction->getLifeline().front(), UML::Interactions::SYNCHCALL);

	if (!locationComment.empty())
	{
		auto	comment	= std::make_shared<UML::CommonStructure::Comment>();

		comment->setBody(locationComment);
		message->addOwnedComment(comment);
		comment->addAnnotatedElement(message);
	}
}
}

namespace TreeParserVirtualDispatch
{
std::optional<Call> describeCall(const clang::CXXMemberCallExpr & expression)
{
	const auto *	member	= llvm::dyn_cast<clang::MemberExpr>(expression.getCallee()->IgnoreParenImpCasts());
	const auto *	method	= expression.getMethodDecl();

	if (!member || member->hasQualifier() || !method || !method->isVirtual())
		return std::nullopt;

	Call result{};

	result.method	= method->getCanonicalDecl();

	const auto *	receiver	= staticReceiver(member->getBase(), result.declaringBasePath);

	result.receiver			= recordOf(receiver->getType());

	if (!result.receiver)
		return std::nullopt;

	result.receiverOrigin = result.receiver;
	restrictReceiver(result, expression, receiver);

	return result;
}

std::vector<const clang::CXXMethodDecl *> resolveInClass(const Call & call, const CXXRecordDecl & candidate)
{
	const auto *	definition	= dispatchDefinition(candidate);

	if (!definition || (definition->isAbstract() && !call.duringConstructionOrDestruction) ||
	  (call.exactObject && call.receiverOrigin != definition->getCanonicalDecl()))
		return {};

	clang::CXXFinalOverriderMap	overriders;

	definition->getFinalOverriders(overriders);

	const auto	method	= overriders.find(call.method);

	if (method == overriders.end())
		return {};

	const Subobjects				subobjects(*definition);
	std::vector<const clang::CXXMethodDecl *>	targets;

	forEachDeclaringSubobject(subobjects.nodes(), call, call.method->getParent()->getCanonicalDecl(),
	  [&](unsigned subobject)
	  {
		for (const auto &[number, implementations] : method->second)
			if (number == subobject && implementations.size() == 1)
			{
				const auto *target = implementations.front().Method->getCanonicalDecl();

				if (!target->isPureVirtual() && std::ranges::find(targets, target) == targets.end())
					targets.push_back(target);
			}
	  });

	return targets;
}

static Target prepareMethod(const clang::CXXMethodDecl & method, TreeParserVisitor & parser, bool resolveImplementation)
{
	const auto *		owner		= method.getParent();
	const std::string	ownerName	= getRecordIdentity(parser.recordOrdinals(), owner);
	auto			endpoint	= parser.findDummyClass(owner, ownerName);

	if (resolveImplementation)
	{
		if (auto operation = parser.findModeledMethod(method))
			return {endpoint, operation};

		for (const auto & operation : endpoint->interaction->getOwnedOperation())
			if (auto impl = std::dynamic_pointer_cast<OperationImpl>(operation);
			  impl && operationMatchesFunctionDecl(*impl, method, &parser))
				return {endpoint, impl};
	}

	auto [resultType, resultName, cardinality]	=
	  TreeParserType::buildType(method.getReturnType(), endpoint->interaction, &parser);
	auto	operation	= TreeParserOperation::buildOperation(buildFunctionIdentityName(method), resultType,
	  endpoint->interaction, &method, &parser, resolveImplementation);

	return {std::move(endpoint), std::move(operation)};
}

Target prepareTarget(const clang::CXXMethodDecl & method, TreeParserVisitor & parser)
{
	return prepareMethod(method, parser, true);
}

struct PendingCalls::State
{
	std::set<const CXXRecordDecl *>		translationUnitClasses;
	std::map<std::string, ClassDispatch>	classes;
	std::vector<PendingCall>		calls;
	std::map<MethodIdentity, Target>		declarations;
};

PendingCalls::PendingCalls() : m_state(std::make_unique<State>()) {}
PendingCalls::~PendingCalls() = default;

void PendingCalls::observeClass(const CXXRecordDecl & record)
{
	if (const auto * definition = dispatchDefinition(record))
		m_state->translationUnitClasses.insert(definition);
}

void PendingCalls::reserve(const Call & call, std::shared_ptr<UML::Interactions::InteractionFragment> scope,
  const clang::FullSourceLoc & location, TreeParserVisitor & parser)
{
	auto	fragment	= std::make_shared<UML::Interactions::CombinedFragment>();

	fragment->setInteractionOperator(UML::Interactions::ALT);
	TreeParserOperation::appendFragment(scope, fragment);
	observeClass(*call.receiverOrigin);

	const MethodIdentity	method(methodIdentity(*call.method, parser));
	auto [declaration, inserted]	= m_state->declarations.try_emplace(method);

	//
	// An unresolved branch carries the declaration's signature. Its operation
	// has no owning class or behavior to bind it to an implementation.
	//
	if (inserted)
		declaration->second = prepareMethod(*call.method, parser, false);

	m_state->calls.push_back({fragment, TreeParserComments::locationCommentText(parser.config(), location),
	  dispatchRecordIdentity(*call.receiver, parser), method, saveBasePath(call.declaringBasePath, parser),
	  dispatchRecordIdentity(*call.receiverOrigin, parser), call.exactObject, saveBasePath(call.receiverBasePath, parser),
	  call.duringConstructionOrDestruction, declaration->second});
}

void PendingCalls::collectTranslationUnit(TreeParserVisitor & parser)
{
	std::unordered_map<const clang::CXXMethodDecl *, Target>	preparedTargets;

	for (const auto * definition : m_state->translationUnitClasses)
	{
		const std::string	identity(dispatchRecordIdentity(*definition, parser));

		if (m_state->classes.contains(identity))
			continue;

		const Subobjects		subobjects(*definition);
		ClassDispatch			snapshot{definition->isAbstract(), {}, {}};
		clang::CXXFinalOverriderMap	overriders;

		for (const auto & node : subobjects.nodes())
			snapshot.nodes.push_back({dispatchRecordIdentity(*node.record, parser), node.number, node.bases});

		definition->getFinalOverriders(overriders);

		for (const auto &[method, subobjects] : overriders)
		{
			auto &	slots	= snapshot.overriders[methodIdentity(*method, parser)];

			for (const auto &[number, implementations] : subobjects)
				if (implementations.size() == 1 && !implementations.front().Method->isPureVirtual())
				{
					const auto *	implementation	= implementations.front().Method->getCanonicalDecl();
					auto [target, inserted]		= preparedTargets.try_emplace(implementation);

					if (inserted)
						target->second = prepareTarget(*implementation, parser);

					slots.emplace(number, target->second);
				}
		}

		m_state->classes.emplace(identity, std::move(snapshot));
	}

	clearTranslationUnit();
}

void PendingCalls::clearTranslationUnit()
{
	m_state->translationUnitClasses.clear();
}

void PendingCalls::complete()
{
	for (const PendingCall & call : m_state->calls)
	{
		std::set<const OperationImpl *>	seen;
		const auto			appendFromClass	= [&](const std::string & identity, const ClassDispatch & candidate)
		{
			if ((candidate.isAbstract && !call.duringConstructionOrDestruction) ||
			  (call.exactObject && call.receiverOrigin != identity))
				return;

			const auto	method	= candidate.overriders.find(call.method);

			if (method == candidate.overriders.end())
				return;

			forEachDeclaringSubobject(candidate.nodes, call, call.method.first, [&](unsigned number)
			{
				const auto	implementation	= method->second.find(number);

				if (implementation == method->second.end())
					return;

				const Target &	target	= implementation->second;

				if (seen.insert(target.operation.get()).second)
					appendAlternative(call, target, "virtual call in " + target.endpoint->fullyQualifiedName,
					  seen.size() == 1 ? call.locationComment : "");
			});
		};

		//
		// Prefer the originating type itself, then visit descendants in stable class-identity order.
		//
		if (auto receiver = m_state->classes.find(call.receiverOrigin); receiver != m_state->classes.end())
			appendFromClass(receiver->first, receiver->second);

		for (const auto &[identity, candidate] : m_state->classes)
			if (identity != call.receiverOrigin)
				appendFromClass(identity, candidate);

		if (seen.empty())
			appendAlternative(call, call.selectedDeclaration, "virtual call target unresolved", call.locationComment);
	}

	m_state->calls.clear();
	m_state->declarations.clear();
	m_state->classes.clear();
}
}
