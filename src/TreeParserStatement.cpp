// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 
// Program:  PlantUML-Generation Plugin
// File:     Functions for extracting statements and expressions
// Date:     08 October 2025
// Author:   J. S. Lindberg
//
// Copyright (C) 2026 Jon S. Lindberg
//
// This file is part of cppuml.
//
// cppuml is free software: you can redistribute it and/or modify it under the
// terms of the GNU Lesser General Public License as published by the Free
// Software Foundation, either version 3 of the License, or (at your option)
// any later version.
//
// cppuml is distributed in the hope that it will be useful, but WITHOUT ANY
// WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR
// A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more
// details.
//
// You should have received a copy of the GNU Lesser General Public License
// along with cppuml. If not, see <https://www.gnu.org/licenses/>.
//
// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 

#include "CPPStereotypes.h"
#include "TreeParser.h"
#include "TreeParserClass.h"
#include "TreeParserComments.h"
#include "TreeParserOperation.h"
#include "TreeParserStatement.h"
#include "TreeParserType.h"
#include "NameIdentity.h"
#include "UMLConfig.h"
#include "UMLImplementations.h"
#include "UtilityFunctions.h"

#include <BehaviorExecutionSpecification.h>
#include <ExecutionOccurrenceSpecification.h>
#include <Class.h>
#include <CombinedFragment.h>
#include <DestructionOccurrenceSpecification.h>
#include <GeneralOrdering.h>
#include <InteractionsEnumerations.h>
#include <Interaction.h>
#include <InteractionConstraint.h>
#include <InteractionOperand.h>
#include <Lifeline.h>
#include <Comment.h>
#include <MessageOccurrenceSpecification.h>

#include <llvm/Support/Debug.h>			// for LLVM_DEBUG

#include <clang/AST/Decl.h>			// for Decl, DeclContext
#include <clang/AST/Expr.h>			// for Expr, CallExpr, etc.

#include <string_view>

#define DEBUG_TYPE "TreeParserStatement"

using namespace TreeParserComments;
using namespace TreeParserOperation;
using namespace TreeParserType;

namespace
{
	template <typename ENUM_TYPE>
	struct EnumStringSpec
	{
		ENUM_TYPE		value;
		std::string_view	text;
	};

	template <typename ENUM_TYPE, std::size_t N>
	std::string_view lookupEnumString(ENUM_TYPE value,
	  const std::array<EnumStringSpec<ENUM_TYPE>, N> & specs,
	  std::string_view defaultValue = "?")
	{
		for (const EnumStringSpec<ENUM_TYPE> & spec : specs)
			if (spec.value == value)
				return spec.text;

		return defaultValue;
	}

	template <typename STMT_TYPE>
	bool dispatchStatementNode(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
	  std::shared_ptr<OperationImpl> function,
	  std::shared_ptr<UML::Interactions::Interaction> fragment,
	  const clang::Stmt * statement,
	  TreeParserVisitor * treeParser,
	  void (*handler)(std::shared_ptr<UML::StructuredClassifiers::Class>,
	    std::shared_ptr<OperationImpl>,
	    std::shared_ptr<UML::Interactions::Interaction>,
	    const STMT_TYPE *,
	    TreeParserVisitor *))
	{
		if (const STMT_TYPE * typedStatement = clang::dyn_cast<STMT_TYPE>(statement))
		{
			handler(owningClass, function, fragment, typedStatement, treeParser);
			return true;
		}

		return false;
	}

	template <typename EXPR_TYPE>
	bool dispatchInteractionExpressionNode(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
	  std::shared_ptr<OperationImpl> function,
	  std::shared_ptr<UML::Interactions::Interaction> fragment,
	  const clang::Expr * expression,
	  TreeParserVisitor * treeParser,
	  void (*handler)(std::shared_ptr<UML::StructuredClassifiers::Class>,
	    std::shared_ptr<OperationImpl>,
	    std::shared_ptr<UML::Interactions::Interaction>,
	    const EXPR_TYPE *,
	    TreeParserVisitor *))
	{
		if (const EXPR_TYPE * typedExpression = clang::dyn_cast<EXPR_TYPE>(expression))
		{
			handler(owningClass, function, fragment, typedExpression, treeParser);
			return true;
		}

		return false;
	}

	template <typename EXPR_TYPE>
	bool dispatchStringExpressionNode(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
	  std::stringstream & sstream,
	  const clang::Expr * expression,
	  TreeParserVisitor * treeParser,
	  std::stringstream & (*handler)(std::shared_ptr<UML::StructuredClassifiers::Class>,
	    std::stringstream &,
	    const EXPR_TYPE *,
	    TreeParserVisitor *))
	{
		if (const EXPR_TYPE * typedExpression = clang::dyn_cast<EXPR_TYPE>(expression))
		{
			handler(owningClass, sstream, typedExpression, treeParser);
			return true;
		}

		return false;
	}
}

#define TREEPARSER_STATEMENT_DISPATCH_LIST(X) \
	X(clang::DeclStmt, buildDeclStmt) \
	X(clang::NullStmt, buildNullStmt) \
	X(clang::CompoundStmt, buildCompoundStmt) \
	X(clang::SwitchCase, buildSwitchCase) \
	X(clang::LabelStmt, buildLabelStmt) \
	X(clang::AttributedStmt, buildAttributedStmt) \
	X(clang::IfStmt, buildIfStmt) \
	X(clang::SwitchStmt, buildSwitchStmt) \
	X(clang::WhileStmt, buildWhileStmt) \
	X(clang::DoStmt, buildDoStmt) \
	X(clang::ForStmt, buildForStmt) \
	X(clang::CXXForRangeStmt, buildCXXForRangeStmt) \
	X(clang::GotoStmt, buildGotoStmt) \
	X(clang::IndirectGotoStmt, buildIndirectGotoStmt) \
	X(clang::ContinueStmt, buildContinueStmt) \
	X(clang::BreakStmt, buildBreakStmt) \
	X(clang::ReturnStmt, buildReturnStmt) \
	X(clang::CapturedStmt, buildCapturedStmt) \
	X(clang::CXXCatchStmt, buildCXXCatchStmt) \
	X(clang::CXXTryStmt, buildCXXTryStmt) \
	X(clang::CoroutineBodyStmt, buildCoroutineBodyStmt) \
	X(clang::CoreturnStmt, buildCoreturnStmt)

#define TREEPARSER_EXPRESSION_DISPATCH_LIST(X) \
	X(clang::CXXRewrittenBinaryOperator, buildCXXRewrittenBinaryOperator) \
	X(clang::CXXBoolLiteralExpr, buildCXXBoolLiteralExpr) \
	X(clang::CXXNullPtrLiteralExpr, buildCXXNullPtrLiteralExpr) \
	X(clang::CXXStdInitializerListExpr, buildCXXStdInitializerListExpr) \
	X(clang::CXXTypeidExpr, buildCXXTypeidExpr) \
	X(clang::CXXThisExpr, buildCXXThisExpr) \
	X(clang::CXXThrowExpr, buildCXXThrowExpr) \
	X(clang::CXXDefaultArgExpr, buildCXXDefaultArgExpr) \
	X(clang::CXXDefaultInitExpr, buildCXXDefaultInitExpr) \
	X(clang::CXXBindTemporaryExpr, buildCXXBindTemporaryExpr) \
	X(clang::CXXConstructExpr, buildCXXConstructExpr) \
	X(clang::CXXInheritedCtorInitExpr, buildCXXInheritedCtorInitExpr) \
	X(clang::LambdaExpr, buildLambdaExpr) \
	X(clang::CXXScalarValueInitExpr, buildCXXScalarValueInitExpr) \
	X(clang::CXXNewExpr, buildCXXNewExpr) \
	X(clang::CXXDeleteExpr, buildCXXDeleteExpr) \
	X(clang::CXXPseudoDestructorExpr, buildCXXPseudoDestructorExpr) \
	X(clang::TypeTraitExpr, buildTypeTraitExpr) \
	X(clang::ArrayTypeTraitExpr, buildArrayTypeTraitExpr) \
	X(clang::ExpressionTraitExpr, buildExpressionTraitExpr) \
	X(clang::OverloadExpr, buildOverloadExpr) \
	X(clang::DependentScopeDeclRefExpr, buildDependentScopeDeclRefExpr) \
	X(clang::CXXUnresolvedConstructExpr, buildCXXUnresolvedConstructExpr) \
	X(clang::CXXDependentScopeMemberExpr, buildCXXDependentScopeMemberExpr) \
	X(clang::CXXNoexceptExpr, buildCXXNoexceptExpr) \
	X(clang::PackExpansionExpr, buildPackExpansionExpr) \
	X(clang::SizeOfPackExpr, buildSizeOfPackExpr) \
	X(clang::SubstNonTypeTemplateParmExpr, buildSubstNonTypeTemplateParmExpr) \
	X(clang::SubstNonTypeTemplateParmPackExpr, buildSubstNonTypeTemplateParmPackExpr) \
	X(clang::FunctionParmPackExpr, buildFunctionParmPackExpr) \
	X(clang::MaterializeTemporaryExpr, buildMaterializeTemporaryExpr) \
	X(clang::CXXFoldExpr, buildCXXFoldExpr) \
	X(clang::CoroutineSuspendExpr, buildCoroutineSuspendExpr) \
	X(clang::DependentCoawaitExpr, buildDependentCoawaitExpr) \
	X(clang::FullExpr, buildFullExpr) \
	X(clang::OpaqueValueExpr, buildOpaqueValueExpr) \
	X(clang::DeclRefExpr, buildDeclRefExpr) \
	X(clang::IntegerLiteral, buildIntegerLiteral) \
	X(clang::FixedPointLiteral, buildFixedPointLiteral) \
	X(clang::CharacterLiteral, buildCharacterLiteral) \
	X(clang::FloatingLiteral, buildFloatingLiteral) \
	X(clang::ImaginaryLiteral, buildImaginaryLiteral) \
	X(clang::StringLiteral, buildStringLiteral) \
	X(clang::PredefinedExpr, buildPredefinedExpr) \
	X(clang::ParenExpr, buildParenExpr) \
	X(clang::UnaryOperator, buildUnaryOperator) \
	X(clang::OffsetOfExpr, buildOffsetOfExpr) \
	X(clang::UnaryExprOrTypeTraitExpr, buildUnaryExprOrTypeTraitExpr) \
	X(clang::ArraySubscriptExpr, buildArraySubscriptExpr) \
	X(clang::MatrixSubscriptExpr, buildMatrixSubscriptExpr) \
	X(clang::CallExpr, buildCallExpr) \
	X(clang::MemberExpr, buildMemberExpr) \
	X(clang::CompoundLiteralExpr, buildCompoundLiteralExpr) \
	X(clang::CastExpr, buildCastExpr) \
	X(clang::BinaryOperator, buildBinaryOperator) \
	X(clang::ConditionalOperator, buildConditionalOperator) \
	X(clang::BinaryConditionalOperator, buildBinaryConditionalOperator) \
	X(clang::AddrLabelExpr, buildAddrLabelExpr) \
	X(clang::StmtExpr, buildStmtExpr) \
	X(clang::ShuffleVectorExpr, buildShuffleVectorExpr) \
	X(clang::ConvertVectorExpr, buildConvertVectorExpr) \
	X(clang::ChooseExpr, buildChooseExpr) \
	X(clang::GNUNullExpr, buildGNUNullExpr) \
	X(clang::VAArgExpr, buildVAArgExpr) \
	X(clang::SourceLocExpr, buildSourceLocExpr) \
	X(clang::InitListExpr, buildInitListExpr) \
	X(clang::DesignatedInitExpr, buildDesignatedInitExpr) \
	X(clang::NoInitExpr, buildNoInitExpr) \
	X(clang::DesignatedInitUpdateExpr, buildDesignatedInitUpdateExpr) \
	X(clang::ArrayInitLoopExpr, buildArrayInitLoopExpr) \
	X(clang::ArrayInitIndexExpr, buildArrayInitIndexExpr) \
	X(clang::ImplicitValueInitExpr, buildImplicitValueInitExpr) \
	X(clang::ParenListExpr, buildParenListExpr) \
	X(clang::GenericSelectionExpr, buildGenericSelectionExpr) \
	X(clang::ExtVectorElementExpr, buildExtVectorElementExpr) \
	X(clang::BlockExpr, buildBlockExpr) \
	X(clang::AsTypeExpr, buildAsTypeExpr) \
	X(clang::PseudoObjectExpr, buildPseudoObjectExpr) \
	X(clang::AtomicExpr, buildAtomicExpr)

bool ignoreMacroContent(clang::SourceRange sourceRange, TreeParserVisitor * treeParser)
{
	clang::SourceLocation	loc(sourceRange.getBegin());

	if (!loc.isValid() || !loc.isMacroID())
	{
		loc	= sourceRange.getEnd();

		if (!loc.isValid() || !loc.isMacroID())
			return false;
	}

	while (loc.isValid() && loc.isMacroID())
	{
		std::string	name(clang::Lexer::getImmediateMacroName(loc,
				  treeParser->getContext()->getSourceManager(),
				  clang::LangOptions()));

		if (treeParser->isMacroCached(name))
			return true;

		for (std::set<std::string>::const_iterator m = UMLConfig().beginIgnoredMacros();
		  m != UMLConfig().endIgnoredMacros();
		  m++)
			if (name.contains(*m))
			{
				treeParser->cacheMacro(*m);

				return true;
			}

		loc	= treeParser->getContext()->getSourceManager().getImmediateMacroCallerLoc(loc);
	}

	return false;
}

std::string extractNestedName(clang::NestedNameSpecifier * qualifier, TreeParserVisitor * treeParser)
{
	switch(qualifier->getKind())
	{
	case clang::NestedNameSpecifier::Identifier:
		return std::string(qualifier->getAsIdentifier()->getName()) + "::";
	case clang::NestedNameSpecifier::Namespace:
		return getPseudoQualifiedName(qualifier->getAsNamespace()) + "::";
	case clang::NestedNameSpecifier::NamespaceAlias:
		return getPseudoQualifiedName(qualifier->getAsNamespaceAlias()) + "::";
	case clang::NestedNameSpecifier::TypeSpec:
	{
		std::shared_ptr<clang::QualType>
		  tempQualType(std::make_shared<clang::QualType>(qualifier->getAsType(), 0));
		auto dummyClass(std::make_shared<ClassImpl>());
		auto [nestedType, memberQualifier, nestedCardinality]	= buildType(*tempQualType, dummyClass, treeParser);

		memberQualifier	+= "::";

		return memberQualifier;
	}
	case clang::NestedNameSpecifier::Global:
	case clang::NestedNameSpecifier::Super:
		return "";
	}
}

std::string_view getBinaryOperatorString(clang::BinaryOperatorKind op)
{
	static const std::array<EnumStringSpec<clang::BinaryOperatorKind>, 33>	specs =
	{{
		{clang::BO_PtrMemD, ".*"},
		{clang::BO_PtrMemI, "->*"},
		{clang::BO_Mul, "*"},
		{clang::BO_Div, "/"},
		{clang::BO_Rem, "%"},
		{clang::BO_Add, "+"},
		{clang::BO_Sub, "-"},
		{clang::BO_Shl, "<<"},
		{clang::BO_Shr, ">>"},
		{clang::BO_Cmp, "<=>"},
		{clang::BO_LT, "<"},
		{clang::BO_GT, ">"},
		{clang::BO_LE, "<="},
		{clang::BO_GE, ">="},
		{clang::BO_EQ, "=="},
		{clang::BO_NE, "!="},
		{clang::BO_And, "&"},
		{clang::BO_Xor, "^"},
		{clang::BO_Or, "|"},
		{clang::BO_LAnd, "&&"},
		{clang::BO_LOr, "||"},
		{clang::BO_Assign, "="},
		{clang::BO_MulAssign, "*="},
		{clang::BO_DivAssign, "/="},
		{clang::BO_RemAssign, "%="},
		{clang::BO_AddAssign, "+="},
		{clang::BO_SubAssign, "-="},
		{clang::BO_ShlAssign, "<<="},
		{clang::BO_ShrAssign, ">>="},
		{clang::BO_AndAssign, "&="},
		{clang::BO_XorAssign, "^="},
		{clang::BO_OrAssign, "|="},
		{clang::BO_Comma, ","}
	}};

	return lookupEnumString(op, specs);
}

std::string_view getUnaryOperatorString(clang::UnaryOperatorKind op)
{
	static const std::array<EnumStringSpec<clang::UnaryOperatorKind>, 14>	specs =
	{{
		{clang::UO_PostInc, "++"},
		{clang::UO_PostDec, "--"},
		{clang::UO_PreInc, "++"},
		{clang::UO_PreDec, "--"},
		{clang::UO_AddrOf, "&"},
		{clang::UO_Deref, "*"},
		{clang::UO_Plus, "+"},
		{clang::UO_Minus, "-"},
		{clang::UO_Not, "~"},
		{clang::UO_LNot, "!"},
		{clang::UO_Real, "__real"},
		{clang::UO_Imag, "__imag"},
		{clang::UO_Extension, "__extension__"},
		{clang::UO_Coawait, "co_await"}
	}};

	return lookupEnumString(op, specs);
}

std::string_view getOverloadedOperatorString(clang::OverloadedOperatorKind op)
{
	static const std::array<EnumStringSpec<clang::OverloadedOperatorKind>, 45>	specs =
	{{
		{clang::OO_New, "new"},
		{clang::OO_Delete, "delete"},
		{clang::OO_Array_New, "new[]"},
		{clang::OO_Array_Delete, "delete[]"},
		{clang::OO_Plus, "+"},
		{clang::OO_Minus, "-"},
		{clang::OO_Star, "*"},
		{clang::OO_Slash, "/"},
		{clang::OO_Percent, "%"},
		{clang::OO_Caret, "^"},
		{clang::OO_Amp, "&"},
		{clang::OO_Pipe, "|"},
		{clang::OO_Tilde, "~"},
		{clang::OO_Exclaim, "!"},
		{clang::OO_Equal, "="},
		{clang::OO_Less, "<"},
		{clang::OO_Greater, ">"},
		{clang::OO_PlusEqual, "+="},
		{clang::OO_MinusEqual, "-="},
		{clang::OO_StarEqual, "*="},
		{clang::OO_SlashEqual, "/="},
		{clang::OO_PercentEqual, "%="},
		{clang::OO_CaretEqual, "^="},
		{clang::OO_AmpEqual, "&="},
		{clang::OO_PipeEqual, "|="},
		{clang::OO_LessLess, "<<"},
		{clang::OO_GreaterGreater, ">>"},
		{clang::OO_LessLessEqual, "<<="},
		{clang::OO_GreaterGreaterEqual, ">>="},
		{clang::OO_EqualEqual, "=="},
		{clang::OO_ExclaimEqual, "!="},
		{clang::OO_LessEqual, "<="},
		{clang::OO_GreaterEqual, ">="},
		{clang::OO_Spaceship, "<=>"},
		{clang::OO_AmpAmp, "&&"},
		{clang::OO_PipePipe, "||"},
		{clang::OO_PlusPlus, "++"},
		{clang::OO_MinusMinus, "--"},
		{clang::OO_Comma, ","},
		{clang::OO_ArrowStar, "->*"},
		{clang::OO_Arrow, "->"},
		{clang::OO_Call, "()"},
		{clang::OO_Subscript, "[]"},
		{clang::OO_Conditional, "?"},
		{clang::OO_Coawait, "co_await"}
	}};

	return lookupEnumString(op, specs);
}

std::string getConstructorName(const clang::FunctionDecl * constructor)
{
	std::string	functionName;

	switch(constructor->getTemplatedKind())
	{
	case clang::FunctionDecl::TK_NonTemplate:
		functionName	= constructor->getNameAsString();
		break;
	case clang::FunctionDecl::TK_FunctionTemplate:
		LLVM_DEBUG({llvm::dbgs() << __FUNCTION__ << ":  2 ";});
		functionName	= constructor->getDescribedFunctionTemplate()->getNameAsString();
		break;
	case clang::FunctionDecl::TK_MemberSpecialization:
		functionName	= constructor->getInstantiatedFromMemberFunction()->getNameInfo().getName().getAsString();
		break;
	case clang::FunctionDecl::TK_FunctionTemplateSpecialization:
		functionName	= constructor->getPrimaryTemplate()->getNameAsString();
		// constructor->getTemplateSpecializationArgs()
		break;
	case clang::FunctionDecl::TK_DependentFunctionTemplateSpecialization:
		for (const clang::FunctionTemplateDecl * decl : constructor->getDependentSpecializationInfo()->getCandidates())
		{
			functionName	= decl->getNameAsString();
			break;
		}
		break;
	case clang::FunctionDecl::TK_DependentNonTemplate:
		functionName	= constructor->getNameAsString();
		break;
	}

	size_t		templateStart(functionName.find('<'));

	//
	// [Some?] templated methods ALWAYS have their template parameters appended to the name string.  Remove that.
	//
	if (templateStart != std::string::npos)
		functionName	= functionName.substr(0, templateStart);

	return functionName.empty() ? "<anonymous function>" : functionName;
}

namespace TreeParserStatement
{

void buildFunctionBody(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  const clang::FunctionDecl * functionDecl,
  TreeParserVisitor * treeParser)
{
	if (!function->getMethod().empty())
	{
		LLVM_DEBUG({llvm::dbgs() << __FUNCTION__ <<
		  ":  Skipping already implemented function " << owningClass->getName() << "::" << function->getName();});

		return;
	}

	if (functionDecl->hasBody())
	{
		buildStatement(owningClass,
		  function,
		  buildFunctionFoundation(owningClass, function),
		  functionDecl->getBody(),
		  treeParser);
	}
	else if (functionDecl->isDefined() && functionDecl->getDefinition()->getBody())
	{
		buildStatement(owningClass,
		  function,
		  buildFunctionFoundation(owningClass, function),
		  functionDecl->getDefinition()->getBody(),
		  treeParser);
	}
	else
		LLVM_DEBUG({llvm::dbgs() << __FUNCTION__ <<
		  ":  No function definition found for " << owningClass->getName() << "::" << function->getName();});
}

bool isVirtualPointerCall(const clang::CXXMemberCallExpr * memberCallExpr)
{
	if (!memberCallExpr || !memberCallExpr->getMethodDecl() || !memberCallExpr->getMethodDecl()->isVirtual())
		return false;

	if (const clang::MemberExpr * memberExpr = clang::dyn_cast<clang::MemberExpr>
	  (memberCallExpr->getCallee()->IgnoreParenImpCasts()))
		return memberExpr->isArrow();

	const clang::Expr * objectArgument(memberCallExpr->getImplicitObjectArgument());

	return objectArgument && objectArgument->IgnoreParenImpCasts()->getType()->isPointerType();
}

std::shared_ptr<MessageImpl> appendFunctionCall(std::shared_ptr<UML::Interactions::Interaction> compoundStmt,
  std::shared_ptr<OperationImpl> operation,
  std::shared_ptr<UML::Interactions::Lifeline> otherLifeline,
  const clang::FullSourceLoc & callLocation,
  UML::Interactions::MessageSort callType)
{
	//
	// Insert Message to otherLifeline into compoundStmt's order.
	//
	// compoundStmt-(D)->existingOrder-(B)->messageOccurrenceSpecification/after-(C)->existingOrder/toAfter
	//             -(E)->newOrder-(F)->messageOccurrenceSpecification/before-(H)->message-(I)
	//                                                                      -(G)->newOrder/toBefore
	//                           -(K)->existingFinish/after-(L)->newOrder/toAfter
	//
	std::shared_ptr<UML::Interactions::BehaviorExecutionSpecification>
	  existingBeSpec(getBehaviorSpecification(compoundStmt));
	std::shared_ptr<UML::Interactions::ExecutionOccurrenceSpecification>
	  existingFinish
	    (std::dynamic_pointer_cast<UML::Interactions::ExecutionOccurrenceSpecification>(existingBeSpec->getFinish()));
	std::shared_ptr<UML::Interactions::GeneralOrdering>
	  existingOrder(existingFinish->getToAfter()[0]);
	std::shared_ptr<UML::Interactions::MessageOccurrenceSpecification>
	  messageOccurrenceSpecification(new UML::Interactions::MessageOccurrenceSpecification);
	std::shared_ptr<GeneralOrderingImpl>
	  newOrder(new GeneralOrderingImpl);
	std::shared_ptr<MessageImpl>
	  message(new MessageImpl);

	ownInteractionOccurrence(compoundStmt, messageOccurrenceSpecification, compoundStmt->getLifeline()[0]);
	newOrder->setOwner(compoundStmt);
	compoundStmt->addMessage(message);
	message->setInteraction(compoundStmt);

	message->setMessageSort(callType);
	message->setMessageKind(UML::Interactions::COMPLETE);

	compoundStmt->addGeneralOrdering(newOrder);			// (E)  (D) is already set on entering this function.
	newOrder->setBefore(messageOccurrenceSpecification);		// (F)
	newOrder->setAfter(existingFinish);				// (K)
	messageOccurrenceSpecification->addToBefore(newOrder);		// (G)
	existingFinish->removeToAfter(existingOrder);			// (L) Breaks the old connection before making the new one.
	existingFinish->addToAfter(newOrder);				// (L)
	existingOrder->setAfter(messageOccurrenceSpecification);	// (B)
	messageOccurrenceSpecification->addToAfter(existingOrder);	// (C)
	messageOccurrenceSpecification->setMessage(message);		// (H)
	message->setSendEvent(messageOccurrenceSpecification);		// (H)

	std::shared_ptr<UML::Interactions::MessageOccurrenceSpecification>
	  receiver(new UML::Interactions::MessageOccurrenceSpecification);

	ownInteractionOccurrence(compoundStmt, receiver, otherLifeline);
	receiver->setMessage(message);
	receiver->setCoveredRedefined(otherLifeline);
	message->setReceiveEvent(receiver);
	message->setSignature(operation);

	(void )appendLocationCommentOnce(message, callLocation, "");

	return message;
}

void buildStatement(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::Stmt * compoundStatement,
  TreeParserVisitor * treeParser)
{
	if (!compoundStatement)
	{
		LLVM_DEBUG({llvm::dbgs() << "Skipping null statement.";});
		return;
	}

	if (ignoreMacroContent(compoundStatement->getSourceRange(), treeParser))
		return;

	bool	handled(false);

#define TREEPARSER_DISPATCH_STATEMENT(TYPE, HANDLER) \
	if (!handled) \
		handled = dispatchStatementNode<TYPE>(owningClass, function, fragment, compoundStatement, treeParser, HANDLER);

	TREEPARSER_STATEMENT_DISPATCH_LIST(TREEPARSER_DISPATCH_STATEMENT)

#undef TREEPARSER_DISPATCH_STATEMENT

	if (!handled)
		if (const clang::Expr * expression = clang::dyn_cast<clang::Expr>(compoundStatement))
			buildExpression(owningClass, function, fragment, expression, treeParser);

	//
	// Eventually do this loop.
	//
	for (const clang::Stmt * statment : compoundStatement->children())
	{
//		buildExpression(owningClass, function, fragment, clang::dyn_cast<clang::Expr>(compoundStatement), treeParser);
	}
}

//
// This is present because there are places in the Stmt parsers that may contain an explicit Expr instead of a Stmt.
// Just call this instead of casting up to Stmt and back down and going through 20 unnecessary Stmt type tests.
//
// There are two versions of this functino and its descendants because we need two different outputs with very different
// "expressions" of the content for different purposes.  One is just looking to extract all of the Interactions, i.e.,
// function calls, from the expressions.  The other is looking for a string representation to place in the non-UML
// constraint expressions scattered around the language, particularly in InteractionOperands.
//
void buildExpression(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::Expr * expression,
  TreeParserVisitor * treeParser)
{
	if (!expression)
	{
		LLVM_DEBUG({llvm::dbgs() << "Skipping null expression.";});
		return;
	}

	if (ignoreMacroContent(expression->getSourceRange(), treeParser))
		return;

#define TREEPARSER_DISPATCH_INTERACTION_EXPRESSION(TYPE, HANDLER) \
	if (dispatchInteractionExpressionNode<TYPE>(owningClass, function, fragment, expression, treeParser, HANDLER)) \
		return;

	TREEPARSER_EXPRESSION_DISPATCH_LIST(TREEPARSER_DISPATCH_INTERACTION_EXPRESSION)

#undef TREEPARSER_DISPATCH_INTERACTION_EXPRESSION
}

//
// These functions return their stringstream argument.
//
std::stringstream & buildExpression(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::Expr * expression,
  TreeParserVisitor * treeParser)
{
	if (!expression)
	{
		LLVM_DEBUG({llvm::dbgs() << "Skipping null expression string.";});
		return sstream;
	}

#define TREEPARSER_DISPATCH_STRING_EXPRESSION(TYPE, HANDLER) \
	if (dispatchStringExpressionNode<TYPE>(owningClass, sstream, expression, treeParser, HANDLER)) \
		return sstream;

	TREEPARSER_EXPRESSION_DISPATCH_LIST(TREEPARSER_DISPATCH_STRING_EXPRESSION)

#undef TREEPARSER_DISPATCH_STRING_EXPRESSION

	return sstream;
}

#undef TREEPARSER_EXPRESSION_DISPATCH_LIST
#undef TREEPARSER_STATEMENT_DISPATCH_LIST

//
// These dependencies are not used anywhere in the current diagrams, but capturing the information
// could be useful for other purposes.
//
void addDependencyToOperation(std::shared_ptr<OperationImpl> containerOp,
  std::shared_ptr<UML::CommonStructure::Type> dependentType,
  std::shared_ptr<UML::Packages::Stereotype> stereotype = nullptr)
{
	if (!containerOp)
		return;

	std::shared_ptr<DependencyImpl>	dependency(std::make_shared<DependencyImpl>());

	//
	// Exclude duplicate types.
	//
	for (const std::shared_ptr<UML::CommonStructure::Dependency> oldDep : containerOp->getClientDependency())
		for (const std::shared_ptr<UML::CommonStructure::NamedElement> oldSupplier : oldDep->getSupplier())
			if (oldSupplier->getName() == dependentType->getName())
				return;

	dependency->addClient(containerOp);
	dependency->addSupplier(dependentType);

	if (stereotype)
		dependency->addStereotype(stereotype);

	containerOp->addClientDependency(dependency);
}

void buildDeclStmt(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::DeclStmt * declStatement,
  TreeParserVisitor * treeParser)
{
	for (const clang::Decl * decl : declStatement->decls())
	{
		const clang::VarDecl *	varDecl(clang::dyn_cast<clang::VarDecl>(decl));

		if (!varDecl || !varDecl->isThisDeclarationADefinition())
			continue;

		if (!varDecl->getType().isNull())
		{
			auto	varType(std::get<0>(buildType(varDecl->getType(), owningClass, treeParser)));

			TreeParserClass::addDependencyToClass(owningClass, varType);
			addDependencyToOperation(function, varType);
		}

		if (varDecl->hasInit())
			buildExpression(owningClass, function, fragment, varDecl->getInit(), treeParser);
	}
}

void buildNullStmt(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::NullStmt * nullStatement,
  TreeParserVisitor * treeParser)
{
	// Nothing to see here.
}

//
// This function differs from buildStatement by creating the nested statement instead of differentiating the statement types.
//
void buildCompoundStmt(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::CompoundStmt * compoundStatement,
  TreeParserVisitor * treeParser)
{
	//
	// In C++ this would be a block that establishes an anonymous scope for variables, but doesn't have
	// a diagramming representation in UML.  Hopefully we can rely on other statements in the AST to
	// represent implicitly calling destructors.
	//
	// Therefore just iterate the statements into the current fragment instead of creating a new one.
	//
	for (const clang::Stmt * statement : compoundStatement->body())
		buildStatement(owningClass, function, fragment, statement, treeParser);
}

void buildSwitchCase(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::SwitchCase * switchCaseStatement,
  TreeParserVisitor * treeParser)
{
	for (const clang::Stmt * statement : switchCaseStatement->children())
		buildStatement(owningClass, function, fragment, statement, treeParser);
}

void buildLabelStmt(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::LabelStmt * labelStatement,
  TreeParserVisitor * treeParser)
{
	addLabelComment(fragment, labelStatement->getName());
	buildStatement(owningClass, function, fragment, labelStatement->getSubStmt(), treeParser);
}

void buildAttributedStmt(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::AttributedStmt * attributedStatement,
  TreeParserVisitor * treeParser)
{
	addAttributeComment(fragment, attributedStatement->getAttrs());
	buildStatement(owningClass, function, fragment, attributedStatement->getSubStmt(), treeParser);
}

void buildIfStmt(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::IfStmt * ifStatement,
  TreeParserVisitor * treeParser)
{
	std::stringstream					condition;
	std::shared_ptr<InteractionImpl>			interaction(new InteractionImpl);
	std::shared_ptr<UML::Interactions::CombinedFragment>	cf(new UML::Interactions::CombinedFragment);

	cf->setInteractionOperator(UML::Interactions::ALT);

	appendFragment(fragment, interaction, cf);
	//
	// We need both of these calls here, one to add any function calls to the interaction sequence,
	// and one to put the text of the expression in the ALT block in the diagram.
	//
	buildExpression(owningClass, function, interaction, ifStatement->getCond(), treeParser);
	(void )buildExpression(owningClass, condition, ifStatement->getCond(), treeParser);


	if (ifStatement->getThen())	// This will probably always be true, unless empty blocks get left out of the AST.
	{
		std::shared_ptr<UML::Interactions::InteractionConstraint>
								caseConstraint(new UML::Interactions::InteractionConstraint);
		std::shared_ptr<StringValueSpecification>	caseValue(new StringValueSpecification(condition.str()));

		caseConstraint->setSpecification(caseValue);

		std::shared_ptr<UML::Interactions::InteractionOperand>	operand(new UML::Interactions::InteractionOperand);
		std::shared_ptr<InteractionImpl>			interactionBody(new InteractionImpl);

		initializeOperand(cf, operand, interaction, interactionBody, fragment);
		initializeInteraction(interactionBody, interaction->getLifeline()[0]);

		caseConstraint->addConstrainedElement(operand);
		operand->setGuard(caseConstraint);

		buildStatement(owningClass, function, interactionBody, ifStatement->getThen(), treeParser);
		(void )appendLocationCommentOnce(operand, treeParser->getContext()->getFullLoc(ifStatement->getBeginLoc()), "");
	}

	if (ifStatement->getElse())
	{
		if (clang::isa<clang::IfStmt>(ifStatement->getElse()))
			//
			// If this is an else-if-statement, make it a continuation of the if-statement at the same level.
			//
			buildIfStmt(owningClass, function, fragment, clang::dyn_cast<clang::IfStmt>(ifStatement->getElse()),
			  treeParser);
		else
		{
			std::shared_ptr<UML::Interactions::InteractionConstraint>
			  caseConstraint(new UML::Interactions::InteractionConstraint);
			std::shared_ptr<StringValueSpecification>
			  caseValue(new StringValueSpecification(ifStatement->getThen() ?
			    "else" :							// If there's an if-statement call this
			    std::string("!(") + condition.str() + std::string(")")));	// block "else", otherwise call it the
											// negation of the expression.

			caseConstraint->setSpecification(caseValue);

			std::shared_ptr<UML::Interactions::InteractionOperand>	operand(new UML::Interactions::InteractionOperand);
			std::shared_ptr<InteractionImpl>			interactionBody(new InteractionImpl);

			initializeOperand(cf, operand, interaction, interactionBody, fragment);
			initializeInteraction(interactionBody, interaction->getLifeline()[0]);

			caseConstraint->addConstrainedElement(operand);
			operand->setGuard(caseConstraint);

			buildStatement(owningClass, function, interactionBody, ifStatement->getElse(), treeParser);
			(void )appendLocationCommentOnce(operand,
			  treeParser->getContext()->getFullLoc(ifStatement->getElse()->getBeginLoc()), "");
		}
	}
}

void buildSwitchStmt(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::SwitchStmt * switchStatement,
  TreeParserVisitor * treeParser)
{
	std::shared_ptr<InteractionImpl>			interaction(new InteractionImpl);
	std::shared_ptr<UML::Interactions::CombinedFragment>	cf(new UML::Interactions::CombinedFragment);

	cf->setInteractionOperator(UML::Interactions::ALT);

	appendFragment(fragment, interaction, cf);
	buildExpression(owningClass, function, interaction, switchStatement->getCond(), treeParser);

	for (const clang::SwitchCase * switchCaseStatement = switchStatement->getSwitchCaseList();
	  switchCaseStatement != nullptr;
	  switchCaseStatement = switchCaseStatement->getNextSwitchCase())
	{
		std::shared_ptr<UML::Interactions::InteractionOperand>	operand(new UML::Interactions::InteractionOperand);
		std::shared_ptr<InteractionImpl>			interactionBody(new InteractionImpl);

		initializeOperand(cf, operand, interaction, interactionBody, fragment);
		initializeInteraction(interactionBody, interaction->getLifeline()[0]);

		std::shared_ptr<UML::Interactions::InteractionConstraint>
								caseConstraint(new UML::Interactions::InteractionConstraint);

		caseConstraint->addConstrainedElement(operand);
		operand->setGuard(caseConstraint);

		if (clang::isa<clang::CaseStmt>(switchCaseStatement))
		{
			const clang::CaseStmt *	caseStmt(clang::dyn_cast<clang::CaseStmt>(switchCaseStatement));
			std::stringstream	condition;

			//
			// We don't need the non-string version of this function here because it can't be a function call.
			//
			(void )buildExpression(owningClass, condition, caseStmt->getLHS(), treeParser);
			//
			// We don't need the RHS for C++, right?
			//

			std::shared_ptr<StringValueSpecification>	caseValue(new StringValueSpecification(condition.str()));

			caseConstraint->setSpecification(caseValue);
		}
		else if (clang::isa<clang::DefaultStmt>(switchCaseStatement))
		{
			std::shared_ptr<StringValueSpecification>	caseValue(new StringValueSpecification("default"));

			caseConstraint->setSpecification(caseValue);
		}

		buildSwitchCase(owningClass, function, interactionBody, switchCaseStatement, treeParser);
		(void )appendLocationCommentOnce(operand, treeParser->getContext()->getFullLoc(switchCaseStatement->getBeginLoc()),
		  "");
	}
}

void buildWhileStmt(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::WhileStmt * whileStatement,
  TreeParserVisitor * treeParser)
{
	if (!whileStatement->getBody())
		return;

	std::stringstream					condition;
	std::shared_ptr<InteractionImpl>			interaction(new InteractionImpl);
	std::shared_ptr<UML::Interactions::CombinedFragment>	cf(new UML::Interactions::CombinedFragment);

	cf->setInteractionOperator(UML::Interactions::LOOP);

	appendFragment(fragment, interaction, cf);
	//
	// We need both of these calls here, one to add any function calls to the interaction sequence,
	// and one to put the text of the expression in the ALT block in the diagram.
	//
	buildExpression(owningClass, function, interaction, whileStatement->getCond(), treeParser);
	(void )buildExpression(owningClass, condition, whileStatement->getCond(), treeParser);


	std::shared_ptr<UML::Interactions::InteractionConstraint>
							caseConstraint(new UML::Interactions::InteractionConstraint);
	std::shared_ptr<StringValueSpecification>	caseValue(new StringValueSpecification(condition.str()));

	caseConstraint->setSpecification(caseValue);

	std::shared_ptr<UML::Interactions::InteractionOperand>	operand(new UML::Interactions::InteractionOperand);
	std::shared_ptr<InteractionImpl>			interactionBody(new InteractionImpl);

	initializeOperand(cf, operand, interaction, interactionBody, fragment);
	initializeInteraction(interactionBody, interaction->getLifeline()[0]);

	caseConstraint->addConstrainedElement(operand);
	operand->setGuard(caseConstraint);

	buildStatement(owningClass, function, interactionBody, whileStatement->getBody(), treeParser);
	(void )appendLocationCommentOnce(operand, treeParser->getContext()->getFullLoc(whileStatement->getBeginLoc()), "");
}

void buildDoStmt(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::DoStmt * doStatement,
  TreeParserVisitor * treeParser)
{
	if (!doStatement->getBody())
		return;

	std::stringstream					condition;
	std::shared_ptr<InteractionImpl>			interaction(new InteractionImpl);
	std::shared_ptr<UML::Interactions::CombinedFragment>	cf(new UML::Interactions::CombinedFragment);

	cf->setInteractionOperator(UML::Interactions::LOOP);

	appendFragment(fragment, interaction, cf);
	//
	// We need both of these calls here, one to add any function calls to the interaction sequence,
	// and one to put the text of the expression in the ALT block in the diagram.
	//
	buildExpression(owningClass, function, interaction, doStatement->getCond(), treeParser);
	(void )buildExpression(owningClass, condition, doStatement->getCond(), treeParser);


	std::shared_ptr<UML::Interactions::InteractionConstraint>
							caseConstraint(new UML::Interactions::InteractionConstraint);
	std::shared_ptr<StringValueSpecification>	caseValue(new StringValueSpecification(condition.str()));

	caseConstraint->setSpecification(caseValue);

	std::shared_ptr<UML::Interactions::InteractionOperand>	operand(new UML::Interactions::InteractionOperand);
	std::shared_ptr<InteractionImpl>			interactionBody(new InteractionImpl);

	initializeOperand(cf, operand, interaction, interactionBody, fragment);
	initializeInteraction(interactionBody, interaction->getLifeline()[0]);

	caseConstraint->addConstrainedElement(operand);
	operand->setGuard(caseConstraint);

	buildStatement(owningClass, function, interactionBody, doStatement->getBody(), treeParser);
	(void )appendLocationCommentOnce(operand, treeParser->getContext()->getFullLoc(doStatement->getBeginLoc()), "");
}

void buildForStmt(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::ForStmt * forStatement,
  TreeParserVisitor * treeParser)
{
	buildStatement(owningClass, function, fragment, forStatement->getInit(), treeParser);

	std::stringstream					condition;
	std::shared_ptr<InteractionImpl>			interaction(new InteractionImpl);
	std::shared_ptr<UML::Interactions::CombinedFragment>	cf(new UML::Interactions::CombinedFragment);

	cf->setInteractionOperator(UML::Interactions::LOOP);

	appendFragment(fragment, interaction, cf);
	//
	// We need both of these calls here, one to add any function calls to the interaction sequence,
	// and one to put the text of the expression in the ALT block in the diagram.
	//
	buildExpression(owningClass, function, interaction, forStatement->getCond(), treeParser);
	(void )buildExpression(owningClass, condition, forStatement->getCond(), treeParser);


	std::shared_ptr<UML::Interactions::InteractionConstraint>
							caseConstraint(new UML::Interactions::InteractionConstraint);
	std::shared_ptr<StringValueSpecification>	caseValue(new StringValueSpecification(condition.str()));

	caseConstraint->setSpecification(caseValue);

	std::shared_ptr<UML::Interactions::InteractionOperand>	operand(new UML::Interactions::InteractionOperand);
	std::shared_ptr<InteractionImpl>			interactionBody(new InteractionImpl);

	initializeOperand(cf, operand, interaction, interactionBody, fragment);
	initializeInteraction(interactionBody, interaction->getLifeline()[0]);

	caseConstraint->addConstrainedElement(operand);
	operand->setGuard(caseConstraint);

	buildStatement(owningClass, function, interactionBody, forStatement->getBody(), treeParser);
	buildExpression(owningClass, function, interactionBody, forStatement->getInc(), treeParser);
	(void )appendLocationCommentOnce(operand, treeParser->getContext()->getFullLoc(forStatement->getBeginLoc()), "");
}

void buildCXXForRangeStmt(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::CXXForRangeStmt * cxxForRangeStatement,
  TreeParserVisitor * treeParser)
{
	std::stringstream					condition;
	std::shared_ptr<InteractionImpl>			interaction(new InteractionImpl);
	std::shared_ptr<UML::Interactions::CombinedFragment>	cf(new UML::Interactions::CombinedFragment);

	cf->setInteractionOperator(UML::Interactions::LOOP);

	appendFragment(fragment, interaction, cf);
	//
	// We need both of these calls here, one to add any function calls to the interaction sequence,
	// and one to put the text of the expression in the ALT block in the diagram.
	//
	buildExpression(owningClass, function, interaction, cxxForRangeStatement->getRangeInit(), treeParser);
	(void )buildExpression(owningClass, condition, cxxForRangeStatement->getRangeInit(), treeParser);


	std::shared_ptr<UML::Interactions::InteractionConstraint>
							caseConstraint(new UML::Interactions::InteractionConstraint);
	std::shared_ptr<StringValueSpecification>	caseValue(new StringValueSpecification(condition.str()));

	caseConstraint->setSpecification(caseValue);

	std::shared_ptr<UML::Interactions::InteractionOperand>	operand(new UML::Interactions::InteractionOperand);
	std::shared_ptr<InteractionImpl>			interactionBody(new InteractionImpl);

	initializeOperand(cf, operand, interaction, interactionBody, fragment);
	initializeInteraction(interactionBody, interaction->getLifeline()[0]);

	caseConstraint->addConstrainedElement(operand);
	operand->setGuard(caseConstraint);

	buildStatement(owningClass, function, interactionBody, cxxForRangeStatement->getBody(), treeParser);
	(void )appendLocationCommentOnce(operand, treeParser->getContext()->getFullLoc(cxxForRangeStatement->getBeginLoc()), "");
}

void buildGotoStmt(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::GotoStmt * gotoStatement,
  TreeParserVisitor * treeParser)
{
	addGotoComment(fragment, gotoStatement->getLabel()->getNameAsString().c_str());
}

void buildIndirectGotoStmt(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::IndirectGotoStmt * indirectGotoStatement,
  TreeParserVisitor * treeParser)
{
	std::stringstream					condition;

	buildExpression(owningClass, function, fragment, indirectGotoStatement->getTarget(), treeParser);
	(void )buildExpression(owningClass, condition, indirectGotoStatement->getTarget(), treeParser);
	addGotoComment(fragment, condition.str().c_str());
}

void buildContinueStmt(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::ContinueStmt * continueStatement,
  TreeParserVisitor * treeParser)
{
	// No-op
}

void buildBreakStmt(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::BreakStmt * breakStatement,
  TreeParserVisitor * treeParser)
{
	// No-op
}

void buildReturnStmt(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::ReturnStmt * returnStatement,
  TreeParserVisitor * treeParser)
{
	buildExpression(owningClass, function, fragment, returnStatement->getRetValue(), treeParser);

	std::shared_ptr<DummyEndpointRecord>		endpointRecord(treeParser->findDummyClass(nullptr, "<return placeholder>"));
	std::shared_ptr<UML::Interactions::Lifeline>	otherLifeline(endpointRecord->interaction->getLifeline()[0]);
	std::shared_ptr<OperationImpl>			returnStmt(std::make_shared<OperationImpl>());

	returnStmt->setName("<return>");
	returnStmt->setClassKW(endpointRecord->interaction);
	endpointRecord->interaction->addOwnedOperation(returnStmt);
	appendFunctionCall(fragment, returnStmt, otherLifeline, treeParser->getContext()->getFullLoc(returnStatement->getBeginLoc()),
	  UML::Interactions::REPLY);
}

std::shared_ptr<InteractionImpl> buildBlockStatement
  (UML::Interactions::InteractionOperatorKind interactionOperator,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const std::string & constraintString)
{
	std::shared_ptr<InteractionImpl>			interaction(new InteractionImpl);
	std::shared_ptr<UML::Interactions::CombinedFragment>	cf(new UML::Interactions::CombinedFragment);

	cf->setInteractionOperator(interactionOperator);

	appendFragment(fragment, interaction, cf);

	std::shared_ptr<UML::Interactions::InteractionConstraint>
							caseConstraint(new UML::Interactions::InteractionConstraint);
	std::shared_ptr<StringValueSpecification>	caseValue(new StringValueSpecification(constraintString));

	caseConstraint->setSpecification(caseValue);

	std::shared_ptr<UML::Interactions::InteractionOperand>	operand(new UML::Interactions::InteractionOperand);
	std::shared_ptr<InteractionImpl>			interactionBody(new InteractionImpl);

	initializeOperand(cf, operand, interaction, interactionBody, fragment);
	initializeInteraction(interactionBody, fragment->getLifeline()[0]);

	caseConstraint->addConstrainedElement(operand);
	operand->setGuard(caseConstraint);

	return interactionBody;
}

void buildCapturedStmt(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::CapturedStmt * capturedStatement,
  TreeParserVisitor * treeParser)
{
	buildStatement(owningClass,
	  function,
	  buildBlockStatement(UML::Interactions::SEQ, fragment, "capture"),
	  capturedStatement->getCapturedStmt(),
	  treeParser);
}

void buildCXXCatchStmt(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::CXXCatchStmt * cxxCatchStatement,
  TreeParserVisitor * treeParser)
{
	buildStatement(owningClass,
	  function,
	  buildBlockStatement(UML::Interactions::ALT, fragment, "catch"),
	  cxxCatchStatement->getHandlerBlock(),
	  treeParser);
}

void buildCXXTryStmt(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::CXXTryStmt * cxxTryStatement,
  TreeParserVisitor * treeParser)
{
	buildStatement(owningClass,
	  function,
	  buildBlockStatement(UML::Interactions::SEQ, fragment, "try"),
	  cxxTryStatement->getTryBlock(),
	  treeParser);
}

void buildCoroutineBodyStmt(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::CoroutineBodyStmt * coroutineBodyStatement,
  TreeParserVisitor * treeParser)
{
	buildStatement(owningClass, function, fragment, coroutineBodyStatement->getPromiseDeclStmt(), treeParser);
	buildStatement(owningClass, function, fragment, coroutineBodyStatement->getInitSuspendStmt(), treeParser);
	buildStatement(owningClass, function, fragment, coroutineBodyStatement->getFinalSuspendStmt(), treeParser);
	buildStatement(owningClass, function, fragment, coroutineBodyStatement->getExceptionHandler(), treeParser);
	buildStatement(owningClass, function, fragment, coroutineBodyStatement->getFallthroughHandler(), treeParser);
	buildExpression(owningClass, function, fragment, coroutineBodyStatement->getAllocate(), treeParser);
	buildExpression(owningClass, function, fragment, coroutineBodyStatement->getDeallocate(), treeParser);
	buildStatement(owningClass, function, fragment, coroutineBodyStatement->getResultDecl(), treeParser);
	buildExpression(owningClass, function, fragment, coroutineBodyStatement->getReturnValueInit(), treeParser);
	buildExpression(owningClass, function, fragment, coroutineBodyStatement->getReturnValue(), treeParser);
	buildStatement(owningClass, function, fragment, coroutineBodyStatement->getReturnStmt(), treeParser);
	buildStatement(owningClass, function, fragment, coroutineBodyStatement->getReturnStmtOnAllocFailure(), treeParser);

	std::stringstream	declString;

	//
	// Build the operand guard from the coroutine declaration.
	//
	declString << "coroutine ";
	(void )buildExpression(owningClass, declString, coroutineBodyStatement->getAllocate(), treeParser);
	declString << " -> ";
	(void )buildExpression(owningClass, declString, coroutineBodyStatement->getReturnValueInit(), treeParser);

	std::shared_ptr<InteractionImpl> interactionBody(buildBlockStatement(UML::Interactions::PAR, fragment, declString.str()));

	for (const clang::Stmt * statement : coroutineBodyStatement->children())
		buildStatement(owningClass, function, interactionBody, statement, treeParser);
}

void buildCoreturnStmt(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::CoreturnStmt * coreturnStatement,
  TreeParserVisitor * treeParser)
{
	buildExpression(owningClass, function, fragment, coreturnStatement->getOperand(), treeParser);
	buildExpression(owningClass, function, fragment, coreturnStatement->getPromiseCall(), treeParser);

	std::stringstream	declString;

	//
	// Build the operand guard from the coreturn declaration.
	//
	declString << "coreturn ";
	(void )buildExpression(owningClass, declString, coreturnStatement->getOperand(), treeParser);
	declString << " -> ";
	(void )buildExpression(owningClass, declString, coreturnStatement->getPromiseCall(), treeParser);

	std::shared_ptr<InteractionImpl> interactionBody(buildBlockStatement(UML::Interactions::PAR, fragment, declString.str()));

	for (const clang::Stmt * statement : coreturnStatement->children())
		buildStatement(owningClass, function, interactionBody, statement, treeParser);
}

void buildCXXRewrittenBinaryOperator(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::CXXRewrittenBinaryOperator * cxxRewrittenBinaryOperator,
  TreeParserVisitor * treeParser)
{
	buildExpression(owningClass, function, fragment, cxxRewrittenBinaryOperator->getLHS(), treeParser);
	buildExpression(owningClass, function, fragment, cxxRewrittenBinaryOperator->getRHS(), treeParser);
}

std::stringstream & buildCXXRewrittenBinaryOperator
  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::CXXRewrittenBinaryOperator * cxxRewrittenBinaryOperator,
  TreeParserVisitor * treeParser)
{
	buildExpression(owningClass, sstream, cxxRewrittenBinaryOperator->getLHS(), treeParser);
	sstream << " " << getBinaryOperatorString(cxxRewrittenBinaryOperator->getOperator()) << " ";
	buildExpression(owningClass, sstream, cxxRewrittenBinaryOperator->getRHS(), treeParser);

	return sstream;
}

void buildCXXBoolLiteralExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::CXXBoolLiteralExpr * cxxBoolLiteralExpr,
  TreeParserVisitor * treeParser)
{
	// No-op
}

std::stringstream & buildCXXBoolLiteralExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::CXXBoolLiteralExpr * cxxBoolLiteralExpr,
  TreeParserVisitor * treeParser)
{
	sstream << (cxxBoolLiteralExpr->getValue() ? "true" : "false");
	return sstream;
}

void buildCXXNullPtrLiteralExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::CXXNullPtrLiteralExpr * cxxNullPtrLiteralExpr,
  TreeParserVisitor * treeParser)
{
	// No-op
}

std::stringstream & buildCXXNullPtrLiteralExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::CXXNullPtrLiteralExpr * cxxNullPtrLiteralExpr,
  TreeParserVisitor * treeParser)
{
	sstream << "nullptr";
	return sstream;
}

void buildCXXStdInitializerListExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::CXXStdInitializerListExpr * cxxStdInitializerListExpr,
  TreeParserVisitor * treeParser)
{
	buildExpression(owningClass, function, fragment, cxxStdInitializerListExpr->getSubExpr(), treeParser);
}

std::stringstream & buildCXXStdInitializerListExpr
  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::CXXStdInitializerListExpr * cxxStdInitializerListExpr,
  TreeParserVisitor * treeParser)
{
	sstream << "{ ";
	buildExpression(owningClass, sstream, cxxStdInitializerListExpr->getSubExpr(), treeParser);
	sstream << " }";

	return sstream;
}

void buildCXXTypeidExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::CXXTypeidExpr * cxxTypeidExpr,
  TreeParserVisitor * treeParser)
{
	if (!cxxTypeidExpr->isTypeOperand())
		buildExpression(owningClass, function, fragment, cxxTypeidExpr->getExprOperand(), treeParser);
}

std::stringstream & buildCXXTypeidExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::CXXTypeidExpr * cxxTypeidExpr,
  TreeParserVisitor * treeParser)
{
	sstream << "typeid(";

	if (!cxxTypeidExpr->isTypeOperand())
		buildExpression(owningClass, sstream, cxxTypeidExpr->getExprOperand(), treeParser);
	else
	{
		auto [operandType, operandTypeName, operandCardinality]	=
		  buildType(cxxTypeidExpr->getTypeOperand(*treeParser->getContext()), owningClass, treeParser);

		sstream << operandTypeName;
	}

	sstream << ")";

	return sstream;
}

void buildCXXThisExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::CXXThisExpr * cxxThisExpr,
  TreeParserVisitor * treeParser)
{
	// No-op, this [pun intended] is essentially a literal value.
}

std::stringstream & buildCXXThisExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::CXXThisExpr * cxxThisExpr,
  TreeParserVisitor * treeParser)
{
	sstream << "this";
	return sstream;
}

void buildCXXThrowExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::CXXThrowExpr * cxxThrowExpr,
  TreeParserVisitor * treeParser)
{
	buildExpression(owningClass, function, fragment, cxxThrowExpr->getSubExpr(), treeParser);
}

std::stringstream & buildCXXThrowExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::CXXThrowExpr * cxxThrowExpr,
  TreeParserVisitor * treeParser)
{
	sstream << "throw ";
	buildExpression(owningClass, sstream, cxxThrowExpr->getSubExpr(), treeParser);

	return sstream;
}

void buildCXXDefaultArgExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::CXXDefaultArgExpr * cxxDefaultArgExpr,
  TreeParserVisitor * treeParser)
{
	buildExpression(owningClass, function, fragment, cxxDefaultArgExpr->getExpr(), treeParser);
}

std::stringstream & buildCXXDefaultArgExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::CXXDefaultArgExpr * cxxDefaultArgExpr,
  TreeParserVisitor * treeParser)
{
	buildExpression(owningClass, sstream, cxxDefaultArgExpr->getExpr(), treeParser);
	return sstream;
}

void buildCXXDefaultInitExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::CXXDefaultInitExpr * cxxDefaultInitExpr,
  TreeParserVisitor * treeParser)
{
	buildExpression(owningClass, function, fragment, cxxDefaultInitExpr->getExpr(), treeParser);
}

std::stringstream & buildCXXDefaultInitExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::CXXDefaultInitExpr * cxxDefaultInitExpr,
  TreeParserVisitor * treeParser)
{
	buildExpression(owningClass, sstream, cxxDefaultInitExpr->getExpr(), treeParser);
	return sstream;
}

void buildCXXBindTemporaryExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::CXXBindTemporaryExpr * cxxBindTemporaryExpr,
  TreeParserVisitor * treeParser)
{
	buildExpression(owningClass, function, fragment, cxxBindTemporaryExpr->getSubExpr(), treeParser);
}

std::stringstream & buildCXXBindTemporaryExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::CXXBindTemporaryExpr * cxxBindTemporaryExpr,
  TreeParserVisitor * treeParser)
{
	buildExpression(owningClass, sstream, cxxBindTemporaryExpr->getSubExpr(), treeParser);
	return sstream;
}

void buildCXXConstructExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::CXXConstructExpr * cxxConstructExpr,
  TreeParserVisitor * treeParser)
{
	for (const clang::Expr * arg : cxxConstructExpr->arguments())
		buildExpression(owningClass, function, fragment, arg, treeParser);

	clang::CXXConstructorDecl *	constructor(cxxConstructExpr->getConstructor());
	clang::CXXRecordDecl *		calledClass(constructor ? constructor->getParent() : nullptr);

	if (calledClass)
	{
		std::shared_ptr<DummyEndpointRecord>		endpointRecord(treeParser->findDummyClass(calledClass,
								  getPseudoQualifiedName(calledClass)));
		std::shared_ptr<UML::Interactions::Lifeline>	otherLifeline(endpointRecord->interaction->getLifeline()[0]);
		std::shared_ptr<OperationImpl>			op(buildOperation(getConstructorName(constructor),
								  std::shared_ptr<UML::CommonStructure::Type>(),
								  endpointRecord->interaction,
								  constructor,
								  treeParser));

		appendFunctionCall(fragment, op, otherLifeline,
		  treeParser->getContext()->getFullLoc(cxxConstructExpr->getBeginLoc()), UML::Interactions::CREATEMESSAGE);
	}
}

std::stringstream & buildCXXConstructExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::CXXConstructExpr * cxxConstructExpr,
  TreeParserVisitor * treeParser)
{
	clang::CXXConstructorDecl *	constructor(cxxConstructExpr->getConstructor());
	clang::CXXRecordDecl *		calledClass(constructor ? constructor->getParent() : nullptr);

	sstream << getConstructorName(constructor) << "(";

	for (const clang::Expr * arg : cxxConstructExpr->arguments())
		buildExpression(owningClass, sstream, arg, treeParser);

	sstream << ")";

	return sstream;
}

void buildCXXInheritedCtorInitExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::CXXInheritedCtorInitExpr * cxxInheritedCtorInitExpr,
  TreeParserVisitor * treeParser)
{
	// No-op
}

std::stringstream & buildCXXInheritedCtorInitExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::CXXInheritedCtorInitExpr * cxxInheritedCtorInitExpr,
  TreeParserVisitor * treeParser)
{
	// No-op

	return sstream;
}

void buildLambdaExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::LambdaExpr * lambdaExpr,
  TreeParserVisitor * treeParser)
{
	buildStatement(owningClass,
	  function,
	  buildBlockStatement(UML::Interactions::ALT, fragment, "capture"),
	  lambdaExpr->getBody(),
	  treeParser);
}

std::stringstream & buildLambdaExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::LambdaExpr * lambdaExpr,
  TreeParserVisitor * treeParser)
{
	return sstream;
}

void buildCXXScalarValueInitExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::CXXScalarValueInitExpr * cxxScalarValueInitExpr,
  TreeParserVisitor * treeParser)
{
	for (const clang::Stmt * stmt : cxxScalarValueInitExpr->children())
		buildStatement(owningClass, function, fragment, stmt, treeParser);
}
 
std::stringstream & buildCXXScalarValueInitExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::CXXScalarValueInitExpr * cxxScalarValueInitExpr,
  TreeParserVisitor * treeParser)
{
	return sstream;
}
 
void buildCXXNewExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::CXXNewExpr * cxxNewExpr,
  TreeParserVisitor * treeParser)
{
	buildExpression(owningClass, function, fragment, cxxNewExpr->getInitializer(), treeParser);

	if (cxxNewExpr->getConstructExpr())
		buildExpression(owningClass, function, fragment, cxxNewExpr->getConstructExpr(), treeParser);
}

std::stringstream & buildCXXNewExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::CXXNewExpr * cxxNewExpr,
  TreeParserVisitor * treeParser)
{
	return sstream;
}

void buildCXXDeleteExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::CXXDeleteExpr * cxxDeleteExpr,
  TreeParserVisitor * treeParser)
{
	if (!cxxDeleteExpr->getDestroyedType().getTypePtrOrNull())
	{
		LLVM_DEBUG({llvm::dbgs() << __FUNCTION__ << ":  Delete of type identified by template parameter.  "
		  "Future work to find the type for this particular method instantiation.";});
		return;
	}
	else if (!cxxDeleteExpr->getDestroyedType()->isClassType() &&
	  !cxxDeleteExpr->getDestroyedType()->isRecordType() &&
	  !cxxDeleteExpr->getDestroyedType()->isUnionType() &&
	  !cxxDeleteExpr->getDestroyedType()->isStructureType())
	{
		LLVM_DEBUG({llvm::dbgs() << __FUNCTION__ <<
		  ":  Delete of templated type.  Future work to find the type for this particular template instantiation.";});
		return;
	}

	//
	// fragment-(D)->existingOrder-(B)->messageOccurrenceSpecification/after-(C)->existingOrder/toAfter
	//         -(E)->newOrder-(F)->messageOccurrenceSpecification/before-(H)->message-(I)
	//                                                                  -(G)->newOrder/toBefore
	//                       -(K)->existingFinish/after-(L)->newOrder/toAfter
	//
	std::shared_ptr<UML::Interactions::BehaviorExecutionSpecification>
	  existingBeSpec(getBehaviorSpecification(fragment));
	std::shared_ptr<UML::Interactions::ExecutionOccurrenceSpecification>
	  existingFinish
	    (std::dynamic_pointer_cast<UML::Interactions::ExecutionOccurrenceSpecification>(existingBeSpec->getFinish()));
	std::shared_ptr<UML::Interactions::GeneralOrdering>
	  existingOrder(existingFinish->getToAfter()[0]);
	std::shared_ptr<UML::Interactions::DestructionOccurrenceSpecification>
	  messageOccurrenceSpecification(new UML::Interactions::DestructionOccurrenceSpecification);
	std::shared_ptr<GeneralOrderingImpl>
	  newOrder(new GeneralOrderingImpl);
	std::shared_ptr<MessageImpl>
	  message(new MessageImpl);

	ownInteractionOccurrence(fragment, messageOccurrenceSpecification, fragment->getLifeline()[0]);
	newOrder->setOwner(fragment);
	fragment->addMessage(message);
	message->setInteraction(fragment);

	message->setMessageSort(UML::Interactions::DELETEMESSAGE);
	message->setMessageKind(UML::Interactions::COMPLETE);

	fragment->addGeneralOrdering(newOrder);				// (E)  (D) is already set on entering this function.
	newOrder->setBefore(messageOccurrenceSpecification);		// (F)
	newOrder->setAfter(existingFinish);				// (K)
	messageOccurrenceSpecification->addToBefore(newOrder);		// (G)
	existingFinish->removeToAfter(existingOrder);			// (L) Breaks the old connection before making the new one.
	existingFinish->addToAfter(newOrder);				// (L)
	existingOrder->setAfter(messageOccurrenceSpecification);	// (B)
	messageOccurrenceSpecification->addToAfter(existingOrder);	// (C)
	messageOccurrenceSpecification->setMessage(message);		// (H)
	message->setSendEvent(messageOccurrenceSpecification);		// (H)

	std::shared_ptr<UML::Interactions::DestructionOccurrenceSpecification>
	  receiver(new UML::Interactions::DestructionOccurrenceSpecification);
	std::shared_ptr<OperationImpl>			calledOperation(new OperationImpl);
	clang::CXXRecordDecl *				destroyedClass(cxxDeleteExpr->getDestroyedType()->getAsCXXRecordDecl());

	if (!destroyedClass)
	{
		LLVM_DEBUG({llvm::dbgs() << __FUNCTION__ << ": deleting a non-class type";});
		return;
	}

	std::shared_ptr<DummyEndpointRecord>		endpointRecord(treeParser->findDummyClass(destroyedClass,
							  getPseudoQualifiedName(destroyedClass)));
	std::shared_ptr<UML::Interactions::Lifeline>	otherLifeline(endpointRecord->interaction->getLifeline()[0]);

	ownInteractionOccurrence(fragment, receiver, otherLifeline);
	receiver->setMessage(message);
	receiver->setCoveredRedefined(otherLifeline);
	message->setReceiveEvent(receiver);
	message->setSignature(calledOperation);
	calledOperation->setName("<delete>");
	//
	// Eventually match the disjoint otherLifeline and calledOperation with the real operation in the real class
	// when creating the diagram.  This will probably need some more parameter specification to deal with overloaded
	// functions.
	//
}

std::stringstream & buildCXXDeleteExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::CXXDeleteExpr * cxxDeleteExpr,
  TreeParserVisitor * treeParser)
{
	return sstream;
}

void buildCXXPseudoDestructorExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::CXXPseudoDestructorExpr * cxxPseudoDestructorExpr,
  TreeParserVisitor * treeParser)
{
	// No-op
}
 
std::stringstream & buildCXXPseudoDestructorExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::CXXPseudoDestructorExpr * cxxPseudoDestructorExpr,
  TreeParserVisitor * treeParser)
{
	// No-op

	return sstream;
}
 
void buildTypeTraitExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::TypeTraitExpr * typeTraitExpr,
  TreeParserVisitor * treeParser)
{
	// No-op
}

std::stringstream & buildTypeTraitExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::TypeTraitExpr * typeTraitExpr,
  TreeParserVisitor * treeParser)
{
	clang::PrintingPolicy	policy(treeParser->getContext()->getLangOpts());
	std::string		separator;

	policy.SuppressScope	= false;

	sstream << clang::getTraitName(typeTraitExpr->getTrait()) << "(";

	for (unsigned i = 0; i < typeTraitExpr->getNumArgs(); ++i)
	{
		auto [traitType, traitTypeName, traitCardinality] =
		  buildType(typeTraitExpr->getArg(i)->getType(), owningClass, treeParser);

		sstream << separator << traitTypeName;
		separator = ", ";
	}

	return sstream;
}

void buildArrayTypeTraitExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::ArrayTypeTraitExpr * arrayTypeTraitExpr,
  TreeParserVisitor * treeParser)
{
	// No-op
}

std::stringstream & buildArrayTypeTraitExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::ArrayTypeTraitExpr * arrayTypeTraitExpr,
  TreeParserVisitor * treeParser)
{
	// No-op

	return sstream;
}

void buildExpressionTraitExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::ExpressionTraitExpr * expressionTraitExpr,
  TreeParserVisitor * treeParser)
{
	// No-op
}

std::stringstream & buildExpressionTraitExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::ExpressionTraitExpr * expressionTraitExpr,
  TreeParserVisitor * treeParser)
{
	// No-op

	return sstream;
}

void buildOverloadExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::OverloadExpr * overloadExpr,
  TreeParserVisitor * treeParser)
{
	// No-op
}
 
std::stringstream & buildOverloadExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::OverloadExpr * overloadExpr,
  TreeParserVisitor * treeParser)
{
	// No-op

	return sstream;
}
 
void buildDependentScopeDeclRefExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::DependentScopeDeclRefExpr * dependentScopeDeclRefExpr,
  TreeParserVisitor * treeParser)
{
	// No-op
}
 
std::stringstream & buildDependentScopeDeclRefExpr
  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::DependentScopeDeclRefExpr * dependentScopeDeclRefExpr,
  TreeParserVisitor * treeParser)
{
	// No-op

	return sstream;
}
 
void buildCXXUnresolvedConstructExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::CXXUnresolvedConstructExpr * cxxUnresolvedConstructExpr,
  TreeParserVisitor * treeParser)
{
	// No-op

}
 
std::stringstream & buildCXXUnresolvedConstructExpr
  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::CXXUnresolvedConstructExpr * cxxUnresolvedConstructExpr,
  TreeParserVisitor * treeParser)
{
	// No-op
	return sstream;
}
 
void buildCXXDependentScopeMemberExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::CXXDependentScopeMemberExpr * cxxDependentScopeMemberExpr,
  TreeParserVisitor * treeParser)
{
	// No-op

}

std::stringstream & buildCXXDependentScopeMemberExpr
  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::CXXDependentScopeMemberExpr * cxxDependentScopeMemberExpr,
  TreeParserVisitor * treeParser)
{
	// No-op
	return sstream;
}

void buildCXXNoexceptExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::CXXNoexceptExpr * cxxNoexceptExpr,
  TreeParserVisitor * treeParser)
{
	// No-op
}

std::stringstream & buildCXXNoexceptExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::CXXNoexceptExpr * cxxNoexceptExpr,
  TreeParserVisitor * treeParser)
{
	// No-op

	return sstream;
}

void buildPackExpansionExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::PackExpansionExpr * packExpansionExpr,
  TreeParserVisitor * treeParser)
{
	buildExpression(owningClass, function, fragment, packExpansionExpr->getPattern(), treeParser);
}
 
std::stringstream & buildPackExpansionExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::PackExpansionExpr * packExpansionExpr,
  TreeParserVisitor * treeParser)
{
	buildExpression(owningClass, sstream, packExpansionExpr->getPattern(), treeParser);

	return sstream;
}
 
void buildSizeOfPackExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::SizeOfPackExpr * sizeOfPackExpr,
  TreeParserVisitor * treeParser)
{
	// No-op
}

std::stringstream & buildSizeOfPackExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::SizeOfPackExpr * sizeOfPackExpr,
  TreeParserVisitor * treeParser)
{
	// No-op

	return sstream;
}

void buildSubstNonTypeTemplateParmExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::SubstNonTypeTemplateParmExpr * substNonTypeTemplateParmExpr,
  TreeParserVisitor * treeParser)
{
	buildExpression(owningClass, function, fragment, substNonTypeTemplateParmExpr->getReplacement(), treeParser);
}

std::stringstream & buildSubstNonTypeTemplateParmExpr
  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::SubstNonTypeTemplateParmExpr * substNonTypeTemplateParmExpr,
  TreeParserVisitor * treeParser)
{
	buildExpression(owningClass, sstream, substNonTypeTemplateParmExpr->getReplacement(), treeParser);

	return sstream;
}

void buildSubstNonTypeTemplateParmPackExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::SubstNonTypeTemplateParmPackExpr * substNonTypeTemplateParmPackExpr,
  TreeParserVisitor * treeParser)
{
	// No-op
}
 
std::stringstream & buildSubstNonTypeTemplateParmPackExpr
  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::SubstNonTypeTemplateParmPackExpr * substNonTypeTemplateParmPackExpr,
  TreeParserVisitor * treeParser)
{
	// No-op

	return sstream;
}
 
void buildFunctionParmPackExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::FunctionParmPackExpr * functionParmPackExpr,
  TreeParserVisitor * treeParser)
{
	// No-op
}

std::stringstream & buildFunctionParmPackExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::FunctionParmPackExpr * functionParmPackExpr,
  TreeParserVisitor * treeParser)
{
	// No-op

	return sstream;
}

void buildMaterializeTemporaryExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::MaterializeTemporaryExpr * materializeTemporaryExpr,
  TreeParserVisitor * treeParser)
{
	buildExpression(owningClass, function, fragment, materializeTemporaryExpr->getSubExpr(), treeParser);
}

std::stringstream & buildMaterializeTemporaryExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::MaterializeTemporaryExpr * materializeTemporaryExpr,
  TreeParserVisitor * treeParser)
{
	buildExpression(owningClass, sstream, materializeTemporaryExpr->getSubExpr(), treeParser);

	return sstream;
}

void buildCXXFoldExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::CXXFoldExpr * cxxFoldExpr,
  TreeParserVisitor * treeParser)
{
	if (cxxFoldExpr->getLHS())
		buildExpression(owningClass, function, fragment, cxxFoldExpr->getLHS(), treeParser);
	if (cxxFoldExpr->getRHS())
		buildExpression(owningClass, function, fragment, cxxFoldExpr->getRHS(), treeParser);
	if (cxxFoldExpr->getPattern())
		buildExpression(owningClass, function, fragment, cxxFoldExpr->getPattern(), treeParser);
	if (cxxFoldExpr->getInit())
		buildExpression(owningClass, function, fragment, cxxFoldExpr->getInit(), treeParser);
}

std::stringstream & buildCXXFoldExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::CXXFoldExpr * cxxFoldExpr,
  TreeParserVisitor * treeParser)
{
	if (cxxFoldExpr->getLHS())
		buildExpression(owningClass, sstream, cxxFoldExpr->getLHS(), treeParser);
	if (cxxFoldExpr->getRHS())
		buildExpression(owningClass, sstream, cxxFoldExpr->getRHS(), treeParser);
	if (cxxFoldExpr->getPattern())
		buildExpression(owningClass, sstream, cxxFoldExpr->getPattern(), treeParser);
	if (cxxFoldExpr->getInit())
		buildExpression(owningClass, sstream, cxxFoldExpr->getInit(), treeParser);

	return sstream;
}

void buildCoroutineSuspendExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::CoroutineSuspendExpr * coroutineSuspendExpr,
  TreeParserVisitor * treeParser)
{
	if (coroutineSuspendExpr->getCommonExpr())
		buildExpression(owningClass, function, fragment, coroutineSuspendExpr->getCommonExpr(), treeParser);
	if (coroutineSuspendExpr->getReadyExpr())
		buildExpression(owningClass, function, fragment, coroutineSuspendExpr->getReadyExpr(), treeParser);
	if (coroutineSuspendExpr->getSuspendExpr())
		buildExpression(owningClass, function, fragment, coroutineSuspendExpr->getSuspendExpr(), treeParser);
	if (coroutineSuspendExpr->getResumeExpr())
		buildExpression(owningClass, function, fragment, coroutineSuspendExpr->getResumeExpr(), treeParser);
	if (coroutineSuspendExpr->getOperand())
		buildExpression(owningClass, function, fragment, coroutineSuspendExpr->getOperand(), treeParser);
}

std::stringstream & buildCoroutineSuspendExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::CoroutineSuspendExpr * coroutineSuspendExpr,
  TreeParserVisitor * treeParser)
{
	if (coroutineSuspendExpr->getCommonExpr())
		buildExpression(owningClass, sstream, coroutineSuspendExpr->getCommonExpr(), treeParser);
	if (coroutineSuspendExpr->getReadyExpr())
		buildExpression(owningClass, sstream, coroutineSuspendExpr->getReadyExpr(), treeParser);
	if (coroutineSuspendExpr->getSuspendExpr())
		buildExpression(owningClass, sstream, coroutineSuspendExpr->getSuspendExpr(), treeParser);
	if (coroutineSuspendExpr->getResumeExpr())
		buildExpression(owningClass, sstream, coroutineSuspendExpr->getResumeExpr(), treeParser);
	if (coroutineSuspendExpr->getOperand())
		buildExpression(owningClass, sstream, coroutineSuspendExpr->getOperand(), treeParser);

	return sstream;
}

void buildDependentCoawaitExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::DependentCoawaitExpr * dependentCoawaitExpr,
  TreeParserVisitor * treeParser)
{
	if (dependentCoawaitExpr->getOperand())
		buildExpression(owningClass, function, fragment, dependentCoawaitExpr->getOperand(), treeParser);
}

std::stringstream & buildDependentCoawaitExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::DependentCoawaitExpr * dependentCoawaitExpr,
  TreeParserVisitor * treeParser)
{
	if (dependentCoawaitExpr->getOperand())
		buildExpression(owningClass, sstream, dependentCoawaitExpr->getOperand(), treeParser);

	return sstream;
}

void buildFullExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::FullExpr * fullExpr,
  TreeParserVisitor * treeParser)
{
	buildExpression(owningClass, function, fragment, fullExpr->getSubExpr(), treeParser);
}

std::stringstream & buildFullExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::FullExpr * fullExpr,
  TreeParserVisitor * treeParser)
{
	buildExpression(owningClass, sstream, fullExpr->getSubExpr(), treeParser);

	return sstream;
}

void buildOpaqueValueExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::OpaqueValueExpr * opaqueValueExpr,
  TreeParserVisitor * treeParser)
{
	buildExpression(owningClass, function, fragment, opaqueValueExpr->getSourceExpr(), treeParser);
}
 
std::stringstream & buildOpaqueValueExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::OpaqueValueExpr * opaqueValueExpr,
  TreeParserVisitor * treeParser)
{
	buildExpression(owningClass, sstream, opaqueValueExpr->getSourceExpr(), treeParser);

	return sstream;
}
 
void buildDeclRefExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::DeclRefExpr * declRefExpr,
  TreeParserVisitor * treeParser)
{
	// No-op
}

std::stringstream & buildDeclRefExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::DeclRefExpr * declRefExpr,
  TreeParserVisitor * treeParser)
{
	sstream << 
	  (declRefExpr->hasQualifier() ? extractNestedName(declRefExpr->getQualifier(), treeParser) : "") <<
	  declRefExpr->getNameInfo().getName().getAsString();

	return sstream;
}

void buildIntegerLiteral(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::IntegerLiteral * integerLiteral,
  TreeParserVisitor * treeParser)
{
	// No-op
}

///
/// Retrieve the original literal text from source code.
/// Works for IntegerLiteral, FloatingLiteral, CharacterLiteral, StringLiteral, etc.
/// This function is necessary because the "normal" getValue approaches do not work well.
///
std::string getLiteralText(const clang::Expr *literal, TreeParserVisitor * treeParser)
{
	if (!literal)
		return "";

	const clang::SourceManager &	sm(treeParser->getContext()->getSourceManager());
	const clang::LangOptions &	langOpts(treeParser->getContext()->getLangOpts());
	clang::SourceLocation		begin(literal->getBeginLoc());
	clang::SourceLocation		end(literal->getEndLoc());

	if (!begin.isValid() || !end.isValid())
		return "";

	// Normalize macro locations to spelling locations
	begin	= sm.getSpellingLoc(begin);
	end	= sm.getSpellingLoc(end);

	// Try to get text using Lexer
	clang::SourceLocation	endTokenLoc(clang::Lexer::getLocForEndOfToken(end, 0, sm, langOpts));

	// Dceompose locations into (FileID, OFfset)
	std::pair<clang::FileID, unsigned>	beginInfo(sm.getDecomposedLoc(begin));
	std::pair<clang::FileID, unsigned>	endInfo(sm.getDecomposedLoc(end));

	// Ensure both locations are from the same file and valid
	if (beginInfo.first == endInfo.first && beginInfo.first.isValid())
	{
		clang::StringRef	buffer(sm.getBufferData(beginInfo.first));

		unsigned	beginOffset(beginInfo.second);
		unsigned	endOffset(endInfo.second);

		if (beginOffset < buffer.size() && endOffset <= buffer.size() && beginOffset < endOffset)
		{
			return buffer.slice(beginOffset, endOffset).str();
		}
	}

	// Fallback:  Use raw lexer from begin location
	std::pair<clang::FileID, unsigned>	locInfo(sm.getDecomposedSpellingLoc(begin));

	if (locInfo.first.isInvalid())
		return "";

	clang::StringRef	buffer(sm.getBufferData(locInfo.first));
	const char *		tokenStart(buffer.data() + locInfo.second);
	clang::Lexer		lex(begin, langOpts, buffer.begin(), tokenStart, buffer.end());
	clang::Token		tok;

	lex.LexFromRawLexer(tok);

	if (tok.isLiteral())
	{
		return std::string(tok.getLiteralData(), tok.getLength());
	}

	return "";
}

std::stringstream & buildIntegerLiteral(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::IntegerLiteral * integerLiteral,
  TreeParserVisitor * treeParser)
{
	sstream << getLiteralText(integerLiteral, treeParser);

	return sstream;
}

void buildFixedPointLiteral(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::FixedPointLiteral * fixedPointLiteral,
  TreeParserVisitor * treeParser)
{
	// No-op
}

std::stringstream & buildFixedPointLiteral(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::FixedPointLiteral * fixedPointLiteral,
  TreeParserVisitor * treeParser)
{
	sstream << getLiteralText(fixedPointLiteral, treeParser);

	return sstream;
}

void buildCharacterLiteral(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::CharacterLiteral * characterLiteral,
  TreeParserVisitor * treeParser)
{
	// No-op
}

std::stringstream & buildCharacterLiteral(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::CharacterLiteral * characterLiteral,
  TreeParserVisitor * treeParser)
{
	sstream << getLiteralText(characterLiteral, treeParser);

	return sstream;
}

void buildFloatingLiteral(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::FloatingLiteral * floatingLiteral,
  TreeParserVisitor * treeParser)
{
	// No-op
}

std::stringstream & buildFloatingLiteral(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::FloatingLiteral * floatingLiteral,
  TreeParserVisitor * treeParser)
{
	sstream << getLiteralText(floatingLiteral, treeParser);

	return sstream;
}

void buildImaginaryLiteral(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::ImaginaryLiteral * imaginaryLiteral,
  TreeParserVisitor * treeParser)
{
	// No-op
}
 
std::stringstream & buildImaginaryLiteral(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::ImaginaryLiteral * imaginaryLiteral,
  TreeParserVisitor * treeParser)
{
	sstream << getLiteralText(imaginaryLiteral, treeParser);

	return sstream;
}
 
void buildStringLiteral(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::StringLiteral * stringLiteral,
  TreeParserVisitor * treeParser)
{
	// No-op
}
 
std::stringstream & buildStringLiteral(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::StringLiteral * stringLiteral,
  TreeParserVisitor * treeParser)
{
	sstream << getLiteralText(stringLiteral, treeParser);

	return sstream;
}
 
void buildPredefinedExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::PredefinedExpr * predefinedExpr,
  TreeParserVisitor * treeParser)
{
	// No-op
}

std::stringstream & buildPredefinedExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::PredefinedExpr * predefinedExpr,
  TreeParserVisitor * treeParser)
{
	std::stringstream				functionName;

	buildStringLiteral(owningClass, functionName, predefinedExpr->getFunctionName(), treeParser);

	sstream << " " << functionName.str() << " ";

	return sstream;
}

void buildParenExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::ParenExpr * parenExpr,
  TreeParserVisitor * treeParser)
{
	buildExpression(owningClass, function, fragment, parenExpr->getSubExpr(), treeParser);
}
 
std::stringstream & buildParenExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::ParenExpr * parenExpr,
  TreeParserVisitor * treeParser)
{
	sstream << "(";

	buildExpression(owningClass, sstream, parenExpr->getSubExpr(), treeParser);

	sstream << ")";

	return sstream;
}
 
void buildUnaryOperator(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::UnaryOperator * unaryOperator,
  TreeParserVisitor * treeParser)
{
	buildExpression(owningClass, function, fragment, unaryOperator->getSubExpr(), treeParser);
}
 
std::stringstream & buildUnaryOperator(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::UnaryOperator * unaryOperator,
  TreeParserVisitor * treeParser)
{
	sstream << getUnaryOperatorString(unaryOperator->getOpcode());

	buildExpression(owningClass, sstream, unaryOperator->getSubExpr(), treeParser);

	return sstream;
}
 
void buildOffsetOfExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::OffsetOfExpr * offsetOfExpr,
  TreeParserVisitor * treeParser)
{
	for (unsigned i = 0; i < offsetOfExpr->getNumExpressions(); i++)
		buildExpression(owningClass, function, fragment, offsetOfExpr->getIndexExpr(i), treeParser);
}

std::stringstream & buildOffsetOfExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::OffsetOfExpr * offsetOfExpr,
  TreeParserVisitor * treeParser)
{
	sstream << "offsetof(";

	for (unsigned i = 0; i < offsetOfExpr->getNumExpressions(); i++)
	{
		if (i > 0)
			sstream << ", ";

		buildExpression(owningClass, sstream, offsetOfExpr->getIndexExpr(i), treeParser);
	}

	sstream << ")";

	return sstream;
}

void buildUnaryExprOrTypeTraitExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::UnaryExprOrTypeTraitExpr * unaryExprOrTypeTraitExpr,
  TreeParserVisitor * treeParser)
{
	if (!unaryExprOrTypeTraitExpr->isArgumentType())
		buildExpression(owningClass, function, fragment, unaryExprOrTypeTraitExpr->getArgumentExpr(), treeParser);
}

std::stringstream & buildUnaryExprOrTypeTraitExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::UnaryExprOrTypeTraitExpr * unaryExprOrTypeTraitExpr,
  TreeParserVisitor * treeParser)
{
	sstream << "sizeof(";

	if (!unaryExprOrTypeTraitExpr->isArgumentType())
		buildExpression(owningClass, sstream, unaryExprOrTypeTraitExpr->getArgumentExpr(), treeParser);
	else
	{
		auto [argumentType, argumentTypeName, argumentCardinality]	=
		  buildType(unaryExprOrTypeTraitExpr->getArgumentType(), owningClass, treeParser);

		sstream << argumentTypeName;
	}

	sstream << ")";

	return sstream;
}

void buildArraySubscriptExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::ArraySubscriptExpr * arraySubscriptExpr,
  TreeParserVisitor * treeParser)
{
	buildExpression(owningClass, function, fragment, arraySubscriptExpr->getBase(), treeParser);
	buildExpression(owningClass, function, fragment, arraySubscriptExpr->getIdx(), treeParser);
}

std::stringstream & buildArraySubscriptExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::ArraySubscriptExpr * arraySubscriptExpr,
  TreeParserVisitor * treeParser)
{
	buildExpression(owningClass, sstream, arraySubscriptExpr->getBase(), treeParser);

	sstream << "[";

	buildExpression(owningClass, sstream, arraySubscriptExpr->getIdx(), treeParser);

	sstream << "]";

	return sstream;
}

void buildMatrixSubscriptExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::MatrixSubscriptExpr * matrixSubscriptExpr,
  TreeParserVisitor * treeParser)
{
	buildExpression(owningClass, function, fragment, matrixSubscriptExpr->getBase(), treeParser);
	buildExpression(owningClass, function, fragment, matrixSubscriptExpr->getRowIdx(), treeParser);
	buildExpression(owningClass, function, fragment, matrixSubscriptExpr->getColumnIdx(), treeParser);
}

std::stringstream & buildMatrixSubscriptExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::MatrixSubscriptExpr * matrixSubscriptExpr,
  TreeParserVisitor * treeParser)
{
	buildExpression(owningClass, sstream, matrixSubscriptExpr->getBase(), treeParser);

	sstream << "[";

	buildExpression(owningClass, sstream, matrixSubscriptExpr->getRowIdx(), treeParser);

	sstream << " /*row*/, ";

	buildExpression(owningClass, sstream, matrixSubscriptExpr->getColumnIdx(), treeParser);

	sstream << " /*column*/]";

	return sstream;
}

void buildCallExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::CallExpr * callExpr,
  TreeParserVisitor * treeParser)
{
	for (const clang::Expr * arg : callExpr->arguments())
		buildExpression(owningClass, function, fragment, arg, treeParser);

	std::shared_ptr<DummyEndpointRecord>		endpointRecord;

	if (const clang::CXXMemberCallExpr * memberExpr = clang::dyn_cast<clang::CXXMemberCallExpr>(callExpr))
		endpointRecord	= treeParser->findDummyClass(memberExpr->getRecordDecl(),
		  getPseudoQualifiedName(memberExpr->getRecordDecl()));
	else if (const clang::CXXOperatorCallExpr * operatorExpr = clang::dyn_cast<clang::CXXOperatorCallExpr>(callExpr))
	{
		if (operatorExpr->getDirectCallee())
		{
			if (const clang::CXXMethodDecl* methodDecl =
			  clang::dyn_cast<clang::CXXMethodDecl>(operatorExpr->getDirectCallee()))
				endpointRecord	= treeParser->findDummyClass(methodDecl->getParent(),
				  getPseudoQualifiedName(methodDecl->getParent()));
			else
				endpointRecord	= treeParser->findDummyClass(nullptr, OPERATOR_CLASS_LABEL);
		}
		else
			endpointRecord	= treeParser->findDummyClass(nullptr, OPERATOR_CLASS_LABEL);
	}
	else if (const clang::UserDefinedLiteral * udLiteral = clang::dyn_cast<clang::UserDefinedLiteral>(callExpr))
	{
		endpointRecord	= treeParser->findDummyClass(nullptr, UTILITY_CLASS_LABEL);

		if (udLiteral->getLiteralOperatorKind() == clang::UserDefinedLiteral::LOK_Raw ||
		  udLiteral->getLiteralOperatorKind() == clang::UserDefinedLiteral::LOK_Template)
		{
		}
		else
			buildExpression(owningClass, function, fragment, udLiteral->getCookedLiteral(), treeParser);
	}
	else // free function
		endpointRecord	= treeParser->findDummyClass(nullptr, UTILITY_CLASS_LABEL);

	std::shared_ptr<UML::Interactions::Interaction>	dummyClass(endpointRecord->interaction);
	std::shared_ptr<UML::Interactions::Lifeline>	otherLifeline(dummyClass->getLifeline()[0]);
	std::string					functionName;
	std::shared_ptr<OperationImpl>			op;

	if (const clang::FunctionDecl * functionDecl = callExpr->getDirectCallee())
	{
		auto [resultType, resultTypeName, resultCardinality] =
		  buildType(functionDecl->getReturnType(), dummyClass, treeParser);

		if (functionDecl->isCXXClassMember())
			functionName	= getConstructorName(functionDecl);
		else
			functionName	= getPseudoQualifiedFunctionName(functionDecl);

		op		= buildOperation(functionName, resultType, dummyClass, functionDecl, treeParser);
	}
	else if (const clang::CXXMemberCallExpr * memberExpr = clang::dyn_cast<clang::CXXMemberCallExpr>(callExpr))
	{
		auto [resultType, resultTypeName, resultCardinality]	=
		  buildType(memberExpr->getMethodDecl()->getReturnType(), dummyClass, treeParser);

		functionName	= memberExpr->getMethodDecl()->getNameInfo().getName().getAsString();
		op		= buildOperation(functionName, resultType, dummyClass, memberExpr->getMethodDecl(), treeParser);
	}
	else if (const clang::CXXOperatorCallExpr * operatorExpr = clang::dyn_cast<clang::CXXOperatorCallExpr>(callExpr))
	{
		if (operatorExpr->getDirectCallee())
		{
			auto [resultType, resultTypeName, resultCardinality]	=
			  buildType(operatorExpr->getDirectCallee()->getReturnType(), dummyClass, treeParser);

			if (clang::isa<clang::CXXMethodDecl>(operatorExpr->getDirectCallee()))
				functionName	=
				  std::string("operator") + std::string(getOverloadedOperatorString(operatorExpr->getOperator()));
			else
				functionName	= getPseudoQualifiedFunctionName(operatorExpr->getDirectCallee());

			op		= buildOperation(functionName, resultType, dummyClass, operatorExpr->getDirectCallee(),
			  treeParser);
		}
		else
		{
			functionName	=
			  std::string("operator") + std::string(getOverloadedOperatorString(operatorExpr->getOperator()));

			if (operatorExpr->getCallee())
				buildExpression(owningClass, function, fragment, operatorExpr->getCallee(), treeParser);

			op		= std::make_shared<OperationImpl>();
			op->setName(functionName);
			op->setClassKW(dummyClass);
			dummyClass->addOwnedOperation(op);
		}
	}
	else if (const clang::UserDefinedLiteral * udLiteral = clang::dyn_cast<clang::UserDefinedLiteral>(callExpr))
	{
		functionName	= udLiteral->getUDSuffix()->getName();

		if (udLiteral->getDirectCallee())
		{
			auto [resultType, resultTypeName, resultCardinality]	=
			  buildType(udLiteral->getDirectCallee()->getReturnType(), dummyClass, treeParser);

			functionName	= getPseudoQualifiedFunctionName(udLiteral->getDirectCallee());
			op		= buildOperation(functionName, resultType, dummyClass, udLiteral->getDirectCallee(),
			  treeParser);
		}
		else
		{
			if (udLiteral->getCallee())
				buildExpression(owningClass, function, fragment, udLiteral->getCallee(), treeParser);

			op		= std::make_shared<OperationImpl>();
			op->setName(functionName);
			op->setClassKW(dummyClass);
			dummyClass->addOwnedOperation(op);
		}
	}
	else
	{
		functionName	= "<unnamed function>";
		op		= std::make_shared<OperationImpl>();
		op->setName(functionName);
		op->setClassKW(dummyClass);
		dummyClass->addOwnedOperation(op);
	}

	std::shared_ptr<MessageImpl>	message(appendFunctionCall(fragment, op, otherLifeline,
	  treeParser->getContext()->getFullLoc(callExpr->getBeginLoc()), UML::Interactions::SYNCHCALL));

	if (isVirtualPointerCall(clang::dyn_cast<clang::CXXMemberCallExpr>(callExpr)))
	{
		std::shared_ptr<UML::CommonStructure::Comment>	virtualDispatchComment(std::make_shared<UML::CommonStructure::Comment>());

		virtualDispatchComment->setBody(VIRTUAL_POINTER_CALL_COMMENT_START);
		message->addOwnedComment(virtualDispatchComment);
		virtualDispatchComment->addAnnotatedElement(message);
	}
}
 
std::stringstream & buildCallExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::CallExpr * callExpr,
  TreeParserVisitor * treeParser)
{
	std::string	functionName;
	bool		isInfixBinaryOp(false);
	bool		isOperator(false);

	if (const clang::FunctionDecl * function = callExpr->getDirectCallee())
		functionName	= getConstructorName(function);
	else if (const clang::CXXMemberCallExpr * memberExpr = clang::dyn_cast<clang::CXXMemberCallExpr>(callExpr))
		functionName	= memberExpr->getMethodDecl()->getNameAsString();
	else if (const clang::CXXOperatorCallExpr * operatorExpr = clang::dyn_cast<clang::CXXOperatorCallExpr>(callExpr))
	{
		isOperator	= true;
		isInfixBinaryOp	= operatorExpr->isInfixBinaryOp();
		functionName	= getOverloadedOperatorString(operatorExpr->getOperator());
	}
	else if (const clang::UserDefinedLiteral * udLiteral = clang::dyn_cast<clang::UserDefinedLiteral>(callExpr))
		functionName	= udLiteral->getUDSuffix()->getName();
	else
		functionName	= "<unnamed function>";

	if (isInfixBinaryOp)
	{
		buildExpression(owningClass, sstream, callExpr->getArg(0), treeParser);

		sstream << " " << functionName << " ";

		buildExpression(owningClass, sstream, callExpr->getArg(1), treeParser);
	}
	else if (isOperator)
	{
		sstream << functionName << " ";

		buildExpression(owningClass, sstream, callExpr->getArg(0), treeParser);
	}
	else if (const clang::UserDefinedLiteral * udLiteral = clang::dyn_cast<clang::UserDefinedLiteral>(callExpr))
	{
		if (udLiteral->getLiteralOperatorKind() == clang::UserDefinedLiteral::LOK_Raw ||
		  udLiteral->getLiteralOperatorKind() == clang::UserDefinedLiteral::LOK_Template)
			sstream << functionName << " ";
		else
			buildExpression(owningClass, sstream, udLiteral->getCookedLiteral(), treeParser);
	}
	else
	{
		if (UMLConfig().isQualifyExprCallees())
			if (const clang::CXXMemberCallExpr * memberExpr = clang::dyn_cast<clang::CXXMemberCallExpr>(callExpr))
			{
				auto dummyClass(std::make_shared<ClassImpl>());
				auto [calleeType, calleeTypeName, calleeCardinality]	=
				  buildType(memberExpr->getObjectType(), dummyClass, treeParser);

				sstream << calleeTypeName << "::";
			}

		sstream << functionName << "(";

		bool	isFirstArg(true);

		for (const clang::Expr * arg : callExpr->arguments())
		{
			if (isFirstArg)
				isFirstArg	= false;
			else
				sstream << ", ";

			buildExpression(owningClass, sstream, arg, treeParser);
		}
	}

	sstream << ")";

	return sstream;
}
 
void buildMemberExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::MemberExpr * memberExpr,
  TreeParserVisitor * treeParser)
{
	buildExpression(owningClass, function, fragment, memberExpr->getBase(), treeParser);
}

std::stringstream & buildMemberExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::MemberExpr * memberExpr,
  TreeParserVisitor * treeParser)
{
	buildExpression(owningClass, sstream, memberExpr->getBase(), treeParser);

	std::string	memberQualifier(memberExpr->hasQualifier() ? extractNestedName(memberExpr->getQualifier(), treeParser) : "");
	std::string	deref;

	if (memberExpr->getBase()->getType()->isPointerType())
		deref	= "->";
	else if (memberExpr->getBase()->getType()->isReferenceType())
		deref	= ".";
	else if (memberExpr->getBase()->getType()->isMemberPointerType())
		deref	= "->";
	else
		deref	= ".";

	sstream << deref << memberQualifier << memberExpr->getMemberDecl()->getNameAsString();

	return sstream;
}

void buildCompoundLiteralExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::CompoundLiteralExpr * compoundLiteralExpr,
  TreeParserVisitor * treeParser)
{
	buildExpression(owningClass, function, fragment, compoundLiteralExpr->getInitializer(), treeParser);
}

std::stringstream & buildCompoundLiteralExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::CompoundLiteralExpr * compoundLiteralExpr,
  TreeParserVisitor * treeParser)
{
	sstream << "{ ";

	buildExpression(owningClass, sstream, compoundLiteralExpr->getInitializer(), treeParser);

	sstream << " }";

	return sstream;
}

void buildCastExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::CastExpr * castExpr,
  TreeParserVisitor * treeParser)
{
	buildExpression(owningClass, function, fragment, castExpr->getSubExpr(), treeParser);
}

std::stringstream & buildCastExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::CastExpr * castExpr,
  TreeParserVisitor * treeParser)
{
	if (clang::dyn_cast<clang::ImplicitCastExpr>(castExpr))
	{
		buildExpression(owningClass, sstream, castExpr->getSubExpr(), treeParser);
	}
	else
	{
		auto					dummyClass(std::make_shared<ClassImpl>());
		auto [castType, castTypeName, castCardinality]	= buildType(castExpr->getType(), dummyClass, treeParser);

		sstream << "(" << castTypeName << ")(";

		buildExpression(owningClass, sstream, castExpr->getSubExpr(), treeParser);

		sstream << ")";
	}

	return sstream;
}

void buildBinaryOperator(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::BinaryOperator * binaryOperator,
  TreeParserVisitor * treeParser)
{
	buildExpression(owningClass, function, fragment, binaryOperator->getLHS(), treeParser);
	buildExpression(owningClass, function, fragment, binaryOperator->getRHS(), treeParser);
}

std::stringstream & buildBinaryOperator(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::BinaryOperator * binaryOperator,
  TreeParserVisitor * treeParser)
{
	buildExpression(owningClass, sstream, binaryOperator->getLHS(), treeParser);

	sstream << " " << getBinaryOperatorString(binaryOperator->getOpcode()) << " ";

	buildExpression(owningClass, sstream, binaryOperator->getRHS(), treeParser);

	return sstream;
}

void buildConditionalOperator(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::ConditionalOperator * conditionalOperator,
  TreeParserVisitor * treeParser)
{
	buildExpression(owningClass, function, fragment, conditionalOperator->getCond(), treeParser);
	buildExpression(owningClass, function, fragment, conditionalOperator->getTrueExpr(), treeParser);
	buildExpression(owningClass, function, fragment, conditionalOperator->getFalseExpr(), treeParser);
}

std::stringstream & buildConditionalOperator(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::ConditionalOperator * conditionalOperator,
  TreeParserVisitor * treeParser)
{
	buildExpression(owningClass, sstream, conditionalOperator->getCond(), treeParser);

	sstream << " ? ";

	buildExpression(owningClass, sstream, conditionalOperator->getTrueExpr(), treeParser);

	sstream << " : ";

	buildExpression(owningClass, sstream, conditionalOperator->getFalseExpr(), treeParser);

	return sstream;
}

void buildBinaryConditionalOperator(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::BinaryConditionalOperator * binaryConditionalOperator,
  TreeParserVisitor * treeParser)
{
	buildExpression(owningClass, function, fragment, binaryConditionalOperator->getCond(), treeParser);
	if (binaryConditionalOperator->getTrueExpr())
		buildExpression(owningClass, function, fragment, binaryConditionalOperator->getTrueExpr(), treeParser);
	buildExpression(owningClass, function, fragment, binaryConditionalOperator->getFalseExpr(), treeParser);
}

std::stringstream & buildBinaryConditionalOperator
  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::BinaryConditionalOperator * binaryConditionalOperator,
  TreeParserVisitor * treeParser)
{
	buildExpression(owningClass, sstream, binaryConditionalOperator->getCond(), treeParser);

	sstream << " ? ";

	if (binaryConditionalOperator->getTrueExpr())
		buildExpression(owningClass, sstream, binaryConditionalOperator->getTrueExpr(), treeParser);

	sstream << " : ";

	buildExpression(owningClass, sstream, binaryConditionalOperator->getFalseExpr(), treeParser);

	return sstream;
}

void buildAddrLabelExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::AddrLabelExpr * addrLabelExpr,
  TreeParserVisitor * treeParser)
{
	buildLabelStmt(owningClass, function, fragment, addrLabelExpr->getLabel()->getStmt(), treeParser);
}

std::stringstream & buildAddrLabelExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::AddrLabelExpr * addrLabelExpr,
  TreeParserVisitor * treeParser)
{
	// Parse LabelStmt to get label string.

	return sstream;
}

void buildStmtExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::StmtExpr * stmtExpr,
  TreeParserVisitor * treeParser)
{
	buildStatement(owningClass, function, fragment, stmtExpr->getSubStmt(), treeParser);
}

std::stringstream & buildStmtExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::StmtExpr * stmtExpr,
  TreeParserVisitor * treeParser)
{
	// Parse CompoundStmt to get statement string.

	return sstream;
}

void buildShuffleVectorExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::ShuffleVectorExpr * shuffleVectorExpr,
  TreeParserVisitor * treeParser)
{
	for (unsigned i = 0; i < shuffleVectorExpr->getNumSubExprs(); i++)
		buildExpression(owningClass, function, fragment, shuffleVectorExpr->getExpr(i), treeParser);
}

std::stringstream & buildShuffleVectorExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::ShuffleVectorExpr * shuffleVectorExpr,
  TreeParserVisitor * treeParser)
{
	bool	isFirstExpression(true);

	sstream << "__builtin_shufflevector(";

	for (unsigned i = 0; i < shuffleVectorExpr->getNumSubExprs(); i++)
	{
		if (isFirstExpression)
			isFirstExpression	= false;
		else
			sstream << ", ";

		buildExpression(owningClass, sstream, shuffleVectorExpr->getExpr(i), treeParser);
	}

	sstream << ")";

	return sstream;
}

void buildConvertVectorExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::ConvertVectorExpr * convertVectorExpr,
  TreeParserVisitor * treeParser)
{
	buildExpression(owningClass, function, fragment, convertVectorExpr->getSrcExpr(), treeParser);
}

std::stringstream & buildConvertVectorExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::ConvertVectorExpr * convertVectorExpr,
  TreeParserVisitor * treeParser)
{
	sstream << "__builtin_convertvector(";

	buildExpression(owningClass, sstream, convertVectorExpr->getSrcExpr(), treeParser);

	sstream << ")";

	return sstream;
}

void buildChooseExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::ChooseExpr * chooseExpr,
  TreeParserVisitor * treeParser)
{
	buildExpression(owningClass, function, fragment, chooseExpr->getCond(), treeParser);
	buildExpression(owningClass, function, fragment, chooseExpr->getLHS(), treeParser);
	buildExpression(owningClass, function, fragment, chooseExpr->getRHS(), treeParser);
}

std::stringstream & buildChooseExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::ChooseExpr * chooseExpr,
  TreeParserVisitor * treeParser)
{
	sstream << "__builtin_choose_expr(";

	buildExpression(owningClass, sstream, chooseExpr->getCond(), treeParser);

	sstream << ", ";

	buildExpression(owningClass, sstream, chooseExpr->getLHS(), treeParser);

	sstream << ", ";

	buildExpression(owningClass, sstream, chooseExpr->getRHS(), treeParser);

	sstream << ")";

	return sstream;
}

void buildGNUNullExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::GNUNullExpr * gNUNullExpr,
  TreeParserVisitor * treeParser)
{
	// No-op
}

std::stringstream & buildGNUNullExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::GNUNullExpr * gNUNullExpr,
  TreeParserVisitor * treeParser)
{
	sstream << "__null";

	return sstream;
}

void buildVAArgExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::VAArgExpr * vAArgExpr,
  TreeParserVisitor * treeParser)
{
	buildExpression(owningClass, function, fragment, vAArgExpr->getSubExpr(), treeParser);
}

std::stringstream & buildVAArgExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::VAArgExpr * vAArgExpr,
  TreeParserVisitor * treeParser)
{
	sstream << "__builtin_va_arg(";

	buildExpression(owningClass, sstream, vAArgExpr->getSubExpr(), treeParser);

	sstream << ")";

	return sstream;
}

void buildSourceLocExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::SourceLocExpr * sourceLocExpr,
  TreeParserVisitor * treeParser)
{
	// No-op
}

std::stringstream & buildSourceLocExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::SourceLocExpr * sourceLocExpr,
  TreeParserVisitor * treeParser)
{
	sstream << sourceLocExpr->getBuiltinStr().str() << "()";

	return sstream;
}

void buildInitListExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::InitListExpr * initListExpr,
  TreeParserVisitor * treeParser)
{
	for (const clang::Expr * init : initListExpr->inits())
		buildExpression(owningClass, function, fragment, init, treeParser);

	if (initListExpr->getArrayFiller())
		buildExpression(owningClass, function, fragment, initListExpr->getArrayFiller(), treeParser);
}
 
std::stringstream & buildInitListExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::InitListExpr * initListExpr,
  TreeParserVisitor * treeParser)
{
	sstream << "{ ";

	bool	isFirstInit(true);

	for (const clang::Expr * init : initListExpr->inits())
	{
		if (isFirstInit)
			isFirstInit	= false;
		else
			sstream << ", ";

		buildExpression(owningClass, sstream, init, treeParser);
	}

	if (initListExpr->getArrayFiller())
	{
		if (!isFirstInit)
			sstream << ", ";

		buildExpression(owningClass, sstream, initListExpr->getArrayFiller(), treeParser);
	}

	return sstream;
}
 
void buildDesignatedInitExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::DesignatedInitExpr * designatedInitExpr,
  TreeParserVisitor * treeParser)
{
	// Future growth for this C-only expression.
}

std::stringstream & buildDesignatedInitExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::DesignatedInitExpr * designatedInitExpr,
  TreeParserVisitor * treeParser)
{
	// Future growth for this C-only expression.
	return sstream;
}

void buildNoInitExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::NoInitExpr * noInitExpr,
  TreeParserVisitor * treeParser)
{
	// No-op
}

std::stringstream & buildNoInitExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::NoInitExpr * noInitExpr,
  TreeParserVisitor * treeParser)
{
	// No-op

	return sstream;
}

void buildDesignatedInitUpdateExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::DesignatedInitUpdateExpr * designatedInitUpdateExpr,
  TreeParserVisitor * treeParser)
{
	// Future growth for this C-only expression.
}

std::stringstream & buildDesignatedInitUpdateExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::DesignatedInitUpdateExpr * designatedInitUpdateExpr,
  TreeParserVisitor * treeParser)
{
	// Future growth for this C-only expression.

	return sstream;
}

void buildArrayInitLoopExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::ArrayInitLoopExpr * arrayInitLoopExpr,
  TreeParserVisitor * treeParser)
{
	buildExpression(owningClass, function, fragment, arrayInitLoopExpr->getCommonExpr(), treeParser);

	std::shared_ptr<InteractionImpl>			interaction(new InteractionImpl);
	std::shared_ptr<UML::Interactions::CombinedFragment>	cf(new UML::Interactions::CombinedFragment);

	cf->setInteractionOperator(UML::Interactions::LOOP);

	appendFragment(fragment, interaction, cf);

	llvm::SmallVector<char>				llvmString(1 + arrayInitLoopExpr->getArraySize().getBitWidth() *3 / 10);

	arrayInitLoopExpr->getArraySize().toStringUnsigned(llvmString);

	std::string							cString(llvmString.begin(), llvmString.end());
	std::shared_ptr<UML::Interactions::InteractionConstraint>	caseConstraint(new UML::Interactions::InteractionConstraint);
	std::shared_ptr<StringValueSpecification>			caseValue(new StringValueSpecification(cString));

	caseConstraint->setSpecification(caseValue);

	std::shared_ptr<UML::Interactions::InteractionOperand>		operand(new UML::Interactions::InteractionOperand);
	std::shared_ptr<InteractionImpl>				interactionBody(new InteractionImpl);

	initializeOperand(cf, operand, interaction, interactionBody, fragment);
	initializeInteraction(interactionBody, interaction->getLifeline()[0]);

	caseConstraint->addConstrainedElement(operand);
	operand->setGuard(caseConstraint);

	buildExpression(owningClass, function, interactionBody, arrayInitLoopExpr->getSubExpr(), treeParser);
}

std::stringstream & buildArrayInitLoopExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::ArrayInitLoopExpr * arrayInitLoopExpr,
  TreeParserVisitor * treeParser)
{
	sstream << "while(";

	buildExpression(owningClass, sstream, arrayInitLoopExpr->getCommonExpr(), treeParser);

	sstream << ") { ";

	buildExpression(owningClass, sstream, arrayInitLoopExpr->getSubExpr(), treeParser);

	sstream << " } /* loop initializer */";

	return sstream;
}

void buildArrayInitIndexExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::ArrayInitIndexExpr * arrayInitIndexExpr,
  TreeParserVisitor * treeParser)
{
	// Future growth for this C-only expression.
}

std::stringstream & buildArrayInitIndexExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::ArrayInitIndexExpr * arrayInitIndexExpr,
  TreeParserVisitor * treeParser)
{
	// Future growth for this C-only expression.

	return sstream;
}

void buildImplicitValueInitExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::ImplicitValueInitExpr * implicitValueInitExpr,
  TreeParserVisitor * treeParser)
{
	// No-op
}
 
std::stringstream & buildImplicitValueInitExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::ImplicitValueInitExpr * implicitValueInitExpr,
  TreeParserVisitor * treeParser)
{
	// No-op

	return sstream;
}
 
void buildParenListExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::ParenListExpr * parenListExpr,
  TreeParserVisitor * treeParser)
{
	//
	// For some reason the exprs() method is not marked const, so we can't use the range-for loop.
	//
	for (unsigned i = 0; i < parenListExpr->getNumExprs(); i++)
		buildExpression(owningClass, function, fragment, parenListExpr->getExpr(i), treeParser);
}
 
std::stringstream & buildParenListExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::ParenListExpr * parenListExpr,
  TreeParserVisitor * treeParser)
{
	sstream << "(";

	bool	isFirstExpr(true);

	for (unsigned i = 0; i < parenListExpr->getNumExprs(); i++)
	{
		if (isFirstExpr)
			isFirstExpr	= false;
		else
			sstream << ", ";

		buildExpression(owningClass, sstream, parenListExpr->getExpr(i), treeParser);
	}

	sstream << ")";

	return sstream;
}
 
void buildGenericSelectionExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::GenericSelectionExpr * genericSelectionExpr,
  TreeParserVisitor * treeParser)
{
	// Future growth for this C-mostly expression.
}

std::stringstream & buildGenericSelectionExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::GenericSelectionExpr * genericSelectionExpr,
  TreeParserVisitor * treeParser)
{
	// Future growth for this C-mostly expression.

	return sstream;
}

void buildExtVectorElementExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::ExtVectorElementExpr * extVectorElementExpr,
  TreeParserVisitor * treeParser)
{
	// Future growth for this language extension expression.
}

std::stringstream & buildExtVectorElementExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::ExtVectorElementExpr * extVectorElementExpr,
  TreeParserVisitor * treeParser)
{
	// Future growth for this language extension expression.

	return sstream;
}

void buildBlockExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::BlockExpr * blockExpr,
  TreeParserVisitor * treeParser)
{
	// Future growth for this language extension expression.
}

std::stringstream & buildBlockExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::BlockExpr * blockExpr,
  TreeParserVisitor * treeParser)
{
	// Future growth for this language extension expression.

	return sstream;
}

void buildAsTypeExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::AsTypeExpr * asTypeExpr,
  TreeParserVisitor * treeParser)
{
	// Future growth for this OpenCL language extension expression.
}
 
std::stringstream & buildAsTypeExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::AsTypeExpr * asTypeExpr,
  TreeParserVisitor * treeParser)
{
	// Future growth for this OpenCL language extension expression.

	return sstream;
}
 
void buildPseudoObjectExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::PseudoObjectExpr * pseudoObjectExpr,
  TreeParserVisitor * treeParser)
{
	// Future growth for this intermediate evaluation expression.
}

std::stringstream & buildPseudoObjectExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::PseudoObjectExpr * pseudoObjectExpr,
  TreeParserVisitor * treeParser)
{
	// Future growth for this intermediate evaluation expression.

	return sstream;
}

void buildAtomicExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::AtomicExpr * atomicExpr,
  TreeParserVisitor * treeParser)
{
	// Future growth for these builtin atomic functions.
}

std::stringstream & buildAtomicExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::AtomicExpr * atomicExpr,
  TreeParserVisitor * treeParser)
{
	// Future growth for these builtin atomic functions.

	return sstream;
}

} // namespace TreeParserStatement
