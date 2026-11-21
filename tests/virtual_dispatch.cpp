// Copyright (C) 2026 Jon S. Lindberg
// SPDX-License-Identifier: LGPL-3.0-or-later

#include "TreeParser.h"
#include "TreeParserComments.h"
#include "TreeParserVirtualDispatch.h"
#include "UMLImplementations.h"

#include <CombinedFragment.h>
#include <InteractionConstraint.h>
#include <Lifeline.h>
#include <MessageOccurrenceSpecification.h>

#include <clang/AST/RecursiveASTVisitor.h>
#include <clang/Tooling/Tooling.h>

#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <map>
#include <set>

namespace
{
void require(bool condition, const std::string & message)
{
	if (!condition)
	{
		std::cerr << message << '\n';
		std::exit(EXIT_FAILURE);
	}
}

class Fixture : public clang::RecursiveASTVisitor<Fixture>
{
public:
	std::map<std::string, const clang::CXXRecordDecl *> classes;
	std::map<std::string, const clang::CXXMemberCallExpr *> calls;

	bool VisitCXXRecordDecl(clang::CXXRecordDecl * record)
	{
		if (record->isCompleteDefinition())
			classes.emplace(record->getNameAsString(), record);
		return true;
	}

	bool VisitFunctionDecl(clang::FunctionDecl * function)
	{
		const auto *body = llvm::dyn_cast_or_null<clang::CompoundStmt>(function->getBody());
		if (body && !body->body_empty())
			if (const auto *call = llvm::dyn_cast<clang::CXXMemberCallExpr>(*body->body_begin()))
				calls.emplace(function->getNameAsString(), call);
		return true;
	}

	TreeParserVirtualDispatch::Call describe(const std::string & name) const
	{
		auto call = TreeParserVirtualDispatch::describeCall(*calls.at(name));
		require(call.has_value(), name + " was not identified as a virtual call");
		return *call;
	}

	void expect(const std::string & name, const std::string & candidate,
	  const std::set<std::string> & expected) const
	{
		std::set<std::string> actual;
		const auto targets = TreeParserVirtualDispatch::resolveInClass(describe(name), *classes.at(candidate));
		for (const auto *target : targets)
			actual.insert(target->getParent()->getNameAsString());
		require(actual == expected && actual.size() == targets.size(),
		  name + " has incorrect final overriders in " + candidate);
	}
};

using UML::Interactions::CombinedFragment;
using UML::Interactions::Interaction;
using UML::Interactions::MessageOccurrenceSpecification;

std::shared_ptr<Interaction> findInteraction(const TreeParserVisitor & parser, const std::string & function)
{
	for (const auto & owner : parser.getClasses())
		if (owner->getName() == "Caller")
			for (const auto & operation : owner->getOwnedOperation())
				if (operation->getName() == function && !operation->getMethod().empty())
					return std::dynamic_pointer_cast<Interaction>(operation->getMethod().front());

	return {};
}

void verifyOperand(const std::shared_ptr<Interaction> & interaction,
  const std::shared_ptr<UML::Interactions::InteractionOperand> & operand,
  const std::string & guard, const std::string & receiver, const std::string & method, bool sourceLocation)
{
	require(operand->getGuard() && operand->getGuard()->getSpecification()->stringValue() == guard &&
	  operand->getFragment().size() == 2, "Wrong guard or fragment count for " + guard);

	const auto	send	= std::dynamic_pointer_cast<MessageOccurrenceSpecification>(operand->getFragment()[0]);
	const auto	receive	= std::dynamic_pointer_cast<MessageOccurrenceSpecification>(operand->getFragment()[1]);

	require(send && receive && send->getEnclosingOperand() == operand && receive->getEnclosingOperand() == operand &&
	  send->getOwner() == operand && receive->getOwner() == operand, "Branch occurrences have incorrect ownership");

	const auto	message		= send->getMessage();
	const auto &	messages	= interaction->getMessage();

	require(message && message == receive->getMessage() && message->getSendEvent() == send &&
	  message->getReceiveEvent() == receive && message->getInteraction() == interaction &&
	  std::ranges::find(messages, message) != messages.end(), "Branch message is not owned by its interaction");

	const auto	operation	= std::dynamic_pointer_cast<OperationImpl>(message->getSignature());
	const auto	endpoint	= receive->getCoveredRedefined()->getInteraction();

	require(operation && operation->getName() == method && endpoint->getName() == receiver,
	  "Branch lost the selected operation or receiver");

	if (guard == "virtual call target unresolved")
		require(!operation->getClassKW() && operation->getMethod().empty(),
		  "An unresolved branch binds an implementation");
	else
		require(operation->getClassKW() && operation->getClassKW() != endpoint &&
		  operation->getClassKW()->getName() == receiver && !operation->getMethod().empty(),
		  "A resolved branch does not point to the class-owned implementation");
	require(bool(TreeParserComments::getLocationComment(message)) == sourceLocation,
	  "Wrong source-location comment for " + guard);
}

void verifyParsedAlternatives(bool derivedFirst)
{
	const std::string	declarations	= R"cpp(
struct Base { virtual int f(double) = 0; virtual int f(int) = 0; };
struct Unresolved { virtual void g() = 0; };
namespace { struct InternalBase { virtual void h() = 0; }; }
)cpp";
	const std::string	callers		= declarations + R"cpp(
int before();
int arg();
void consume(int);
void after();
namespace { struct InternalFirst : InternalBase { void h() override {} }; }
struct Caller {
    void run(Base &receiver) {
        before();
        consume(receiver.f(arg() + 0.5));
        after();
    }
    void missing(Unresolved *receiver) { receiver->g(); }
    void local(InternalBase *receiver) { receiver->h(); }
};
)cpp";
	const std::string	implementations	= declarations + R"cpp(
namespace { struct InternalSecond : InternalBase { void h() override {} }; }
struct Second : Base {
    int f(double) override { return 2; }
    int f(int) override { return 0; }
};
struct First : Base {
    int f(double) override { return 1; }
    int f(int) override { return 0; }
};
)cpp";
	UMLConfig		config;
	TreeParserVisitor	parser(config);
	TreeParserActionFactory	factory(parser);

	const auto	parse	= [&](const std::string & source, const std::string & filename)
	{
		require(clang::tooling::runToolOnCodeWithArgs(factory.create(), source, {"-std=c++23"}, filename),
		  "Parsing failed for " + filename);
		require(!parser.getContext(), "Parser retained the AST context after " + filename);
	};

	if (derivedFirst)
		parse(implementations, "implementations.cpp");

	parse(callers, "callers.cpp");

	if (!derivedFirst)
		parse(implementations, "implementations.cpp");

	parser.completeVirtualCalls();

	const auto	interaction	= findInteraction(parser, "run");

	require(bool(interaction), "Missing the caller's interaction");

	std::vector<std::string>		statements;
	std::shared_ptr<CombinedFragment>	alternatives;

	for (const auto & statement : interaction->getFragment())
	{
		if (const auto fragment = std::dynamic_pointer_cast<CombinedFragment>(statement))
		{
			require(!alternatives, "Found more than one ALT at the virtual call site");
			alternatives = fragment;
			statements.push_back("ALT");
		}
		else if (const auto occurrence = std::dynamic_pointer_cast<MessageOccurrenceSpecification>(statement))
			if (const auto message = occurrence->getMessage(); message && message->getSendEvent() == occurrence)
				statements.push_back(message->getSignature()->getName());
	}

	require(statements == std::vector<std::string>{"before", "arg", "ALT", "consume", "after"},
	  "The virtual call or its argument was reordered or duplicated");
	require(alternatives && alternatives->getInteractionOperator() == UML::Interactions::ALT &&
	  alternatives->getOperand().size() == 2, "Both concrete implementations must share one ALT");

	const auto &	operands	= alternatives->getOperand();

	verifyOperand(interaction, operands[0], "virtual call in First", "First", "f", true);
	verifyOperand(interaction, operands[1], "virtual call in Second", "Second", "f", false);

	for (const auto & operand : operands)
	{
		const auto	send		= std::dynamic_pointer_cast<MessageOccurrenceSpecification>(operand->getFragment()[0]);
		const auto	signature	= std::dynamic_pointer_cast<OperationImpl>(send->getMessage()->getSignature());

		require(buildOperationSignatureKey(*signature).starts_with("f(double)"), "Branch selected the wrong overload");
	}

	const auto	missing	= findInteraction(parser, "missing");

	require(bool(missing), "Missing the unresolved call's interaction");

	const auto	unresolved	= std::dynamic_pointer_cast<CombinedFragment>(missing->getFragment()[2]);

	require(unresolved && unresolved->getInteractionOperator() == UML::Interactions::ALT &&
	  unresolved->getOperand().size() == 1, "An unresolved virtual call needs one operand");
	verifyOperand(missing, unresolved->getOperand().front(), "virtual call target unresolved", "Unresolved", "g", true);

	const auto	local	= findInteraction(parser, "local");

	require(bool(local), "Missing the translation-unit-local call's interaction");

	const auto	localAlternatives	= std::dynamic_pointer_cast<CombinedFragment>(local->getFragment()[2]);

	require(localAlternatives && localAlternatives->getOperand().size() == 1,
	  "An unrelated translation-unit-local class was included as a dispatch target");
	verifyOperand(local, localAlternatives->getOperand().front(), "virtual call in InternalFirst", "InternalFirst", "h", true);
}

}

int main()
{
	auto ast = clang::tooling::buildASTFromCodeWithArgs(R"cpp(
struct A { virtual void f(int); virtual void f(double); };
struct B : A {};
struct Sibling : A { void f(double) override; };
struct D : B { void f(int) override; void f(double) override; };
struct E : D { void f(double) override; };
void inherited(B *b) { b->f(1.0); }
void intermediate(D &d) { d.f(1.0); }
void exact(D d) { d.f(1.0); }
void qualified(D *d) { d->A::f(1.0); }

struct V { virtual void g(); };
struct Left : virtual V {};
struct Right : virtual V { void g() override; };
struct Shared : Left, Right {};
struct SharedSubclass : Shared { void g() override; };
void shared(Left *p) { p->g(); }
void sharedRef(Shared &p) { static_cast<Left &>(p).g(); }
void sharedPointer(Shared *p) { static_cast<Left *>(p)->g(); }

struct N { virtual void g(); };
struct First : N { void g() override; };
struct Second : N { void g() override; };
struct Repeated : First, Second {};
struct ViaFirst : First {};
struct RepeatedWithVia : Second, ViaFirst {};
struct Choice : First, Second { using Second::g; };
void repeated(N &p) { p.g(); }
void first(ViaFirst *p) { p->g(); }
void selectedByUsing(Choice &p) { p.g(); }
void viaSecond(Repeated r) { static_cast<Second &>(r).g(); }
void throughCast(Repeated r) { static_cast<N &>(static_cast<Second &>(r)).g(); }
void throughReference(Repeated &r) { static_cast<N &>(static_cast<Second &>(r)).g(); }

struct WithVirtualOccurrence : virtual N { void g() override; };
struct Mixed : WithVirtualOccurrence, Second {};
void mixedReceiver(N &p) { p.g(); }

struct Abstract { virtual void pure() = 0; virtual void f(); };
struct Concrete : Abstract { void pure() override; };
void pure(Abstract *p) { p->pure(); }
void concreteBody(Abstract *p) { p->f(); }

struct Phase : Abstract { Phase() { f(); } ~Phase() { f(); } void ordinary() { f(); } };
struct Finished : Phase { void f() override; void pure() override; };
)cpp", {"-std=c++23"});
	require(ast && !ast->getDiagnostics().hasErrorOccurred(), "Could not parse virtual dispatch fixture");

	Fixture fixture;
	fixture.TraverseDecl(ast->getASTContext().getTranslationUnitDecl());

	const auto inherited = fixture.describe("inherited");
	require(inherited.receiver == fixture.classes.at("B")->getCanonicalDecl() &&
	  inherited.method->getParent()->getName() == "A" && inherited.method->getParamDecl(0)->getType()->isSpecificBuiltinType(clang::BuiltinType::Double) &&
	  inherited.declaringBasePath.size() == 1, "Lost static receiver, overload, or base path");
	fixture.expect("inherited", "B", {"A"});
	fixture.expect("inherited", "D", {"D"});
	fixture.expect("inherited", "Sibling", {});
	fixture.expect("intermediate", "E", {"E"});
	fixture.expect("exact", "D", {"D"});
	fixture.expect("exact", "E", {});
	require(!TreeParserVirtualDispatch::describeCall(*fixture.calls.at("qualified")),
	  "Explicit qualification must suppress dispatch");

	fixture.expect("shared", "Shared", {"Right"});
	fixture.expect("shared", "Right", {});
	fixture.expect("sharedRef", "Left", {});
	fixture.expect("sharedRef", "Shared", {"Right"});
	fixture.expect("sharedRef", "SharedSubclass", {"SharedSubclass"});
	fixture.expect("sharedPointer", "Left", {});
	fixture.expect("sharedPointer", "Shared", {"Right"});
	fixture.expect("repeated", "Repeated", {"First", "Second"});
	fixture.expect("first", "ViaFirst", {"First"});
	fixture.expect("first", "RepeatedWithVia", {"First"});
	fixture.expect("selectedByUsing", "Choice", {"Second"});
	fixture.expect("viaSecond", "Repeated", {"Second"});
	fixture.expect("throughCast", "Repeated", {"Second"});
	fixture.expect("throughReference", "First", {});
	fixture.expect("throughReference", "Repeated", {"Second"});
	fixture.expect("mixedReceiver", "Mixed", {"Second", "WithVirtualOccurrence"});
	fixture.expect("pure", "Abstract", {});
	fixture.expect("pure", "Concrete", {"Concrete"});
	fixture.expect("concreteBody", "Concrete", {"Abstract"});
	fixture.expect("Phase", "Phase", {"Abstract"});
	fixture.expect("Phase", "Finished", {});
	fixture.expect("~Phase", "Phase", {"Abstract"});
	fixture.expect("ordinary", "Finished", {"Finished"});

	UMLConfig config;
	TreeParserVisitor parser(config);
	parser.setContext(&ast->getASTContext());
	const auto targets = TreeParserVirtualDispatch::resolveInClass(inherited, *fixture.classes.at("D"));
	require(targets.size() == 1, "Expected one overload target to prepare");
	const auto target = TreeParserVirtualDispatch::prepareTarget(*targets.front(), parser);
	const auto duplicate = TreeParserVirtualDispatch::prepareTarget(*targets.front(), parser);
	require(target.endpoint == duplicate.endpoint && target.endpoint->interaction->getName() == "D" &&
	  target.operation == duplicate.operation && target.operation->getClassKW() == target.endpoint->interaction,
	  "The prepared target did not reuse its endpoint and operation");

	verifyParsedAlternatives(false);
	verifyParsedAlternatives(true);
}
