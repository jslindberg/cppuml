// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 
// Program:  PlantUML-Generation Plugin
// File:     Functions for extracting statements and expressions
// Date:     07 October 2025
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
#ifndef TREEPARSERSTATEMENT_H
#define TREEPARSERSTATEMENT_H

#include <InteractionsEnumerations.h>

#include <memory>
#include <sstream>
#include <string>

namespace UML
{
	namespace Interactions
	{
		class Interaction;
		class InteractionFragment;
		class InteractionOperand;
		class Lifeline;
	}
	namespace StructuredClassifiers
	{
		class Class;
	}
}

namespace clang
{
	class Expr;
	class FullSourceLoc;
	class FunctionDecl;
	class Stmt;

	class AddrLabelExpr;
	class ArrayInitIndexExpr;
	class ArrayInitLoopExpr;
	class ArraySubscriptExpr;
	class ArrayTypeTraitExpr;
	class AsTypeExpr;
	class AtomicExpr;
	class AttributedStmt;
	class BinaryConditionalOperator;
	class BinaryOperator;
	class BlockExpr;
	class BreakStmt;
	class CallExpr;
	class CapturedStmt;
	class CastExpr;
	class CharacterLiteral;
	class ChooseExpr;
	class CompoundLiteralExpr;
	class CompoundStmt;
	class ConditionalOperator;
	class ContinueStmt;
	class ConvertVectorExpr;
	class CoreturnStmt;
	class CoroutineBodyStmt;
	class CoroutineSuspendExpr;
	class CXXBindTemporaryExpr;
	class CXXBoolLiteralExpr;
	class CXXCatchStmt;
	class CXXConstructExpr;
	class CXXDefaultArgExpr;
	class CXXDefaultInitExpr;
	class CXXDeleteExpr;
	class CXXDependentScopeMemberExpr;
	class CXXFoldExpr;
	class CXXForRangeStmt;
	class CXXInheritedCtorInitExpr;
	class CXXNewExpr;
	class CXXNoexceptExpr;
	class CXXNullPtrLiteralExpr;
	class CXXPseudoDestructorExpr;
	class CXXRewrittenBinaryOperator;
	class CXXScalarValueInitExpr;
	class CXXStdInitializerListExpr;
	class CXXThisExpr;
	class CXXThrowExpr;
	class CXXTryStmt;
	class CXXTypeidExpr;
	class CXXUnresolvedConstructExpr;
	class DeclRefExpr;
	class DeclStmt;
	class DependentCoawaitExpr;
	class DependentScopeDeclRefExpr;
	class DesignatedInitExpr;
	class DesignatedInitUpdateExpr;
	class DoStmt;
	class ExpressionTraitExpr;
	class ExtVectorElementExpr;
	class FixedPointLiteral;
	class FloatingLiteral;
	class ForStmt;
	class FullExpr;
	class FunctionParmPackExpr;
	class GenericSelectionExpr;
	class GNUNullExpr;
	class GotoStmt;
	class IfStmt;
	class ImaginaryLiteral;
	class ImplicitValueInitExpr;
	class IndirectGotoStmt;
	class InitListExpr;
	class IntegerLiteral;
	class LabelStmt;
	class LambdaExpr;
	class MaterializeTemporaryExpr;
	class MatrixSubscriptExpr;
	class MemberExpr;
	class NoInitExpr;
	class NullStmt;
	class OffsetOfExpr;
	class OpaqueValueExpr;
	class OverloadExpr;
	class PackExpansionExpr;
	class ParenExpr;
	class ParenListExpr;
	class PredefinedExpr;
	class PseudoObjectExpr;
	class ReturnStmt;
	class ShuffleVectorExpr;
	class SizeOfPackExpr;
	class SourceLocExpr;
	class StmtExpr;
	class StringLiteral;
	class SubstNonTypeTemplateParmExpr;
	class SubstNonTypeTemplateParmPackExpr;
	class SwitchCase;
	class SwitchStmt;
	class TypeTraitExpr;
	class UnaryExprOrTypeTraitExpr;
	class UnaryOperator;
	class VAArgExpr;
	class WhileStmt;
}

class OperationImpl;
class InteractionImpl;
class MessageImpl;
class TreeParserVisitor;
class UMLConfig;

//
// Statement Parsing
//

//
// Find where in the functionDecl this particular function's body is defined and use it to initialize
// the function's first statement, presumably some kind of block statement.
//
namespace TreeParserStatement
{
	void					buildFunctionBody(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
								  std::shared_ptr<OperationImpl> function,
								  const clang::FunctionDecl * functionDecl,
								  TreeParserVisitor * treeParser);

	//
	// Append a call and its endpoints to the current ordered statement scope.
	//
	std::shared_ptr<MessageImpl>		appendFunctionCall(const UMLConfig & config, std::shared_ptr<UML::Interactions::InteractionFragment> compoundStmt,
								  std::shared_ptr<OperationImpl> operation,
								  std::shared_ptr<UML::Interactions::Lifeline> otherLifeline,
								  const clang::FullSourceLoc & callLocation,
								  UML::Interactions::MessageSort callType);

	//
	// Initialize all of the UML boilerplate for adding a new compound statement.
	//
	std::shared_ptr<UML::Interactions::InteractionOperand>	buildBlockStatement(UML::Interactions::InteractionOperatorKind interactionOperator,
								  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
								  const std::string & constraintString);

	//
	// Get the text of the provided literal expression.  This will be some type of string or numeric representation.
	//
	std::string				getLiteralText(const clang::Expr * literal, TreeParserVisitor * treeParser);

	//
	// The remaining functions in this file fall into one of three categories:  extraction of Statements defining
	// additional operands and interactions in the UML diagram, extraction of expressions containing message calls
	// in the UML diagram, and extraction of expressions in string form where an initial value or condition must
	// be literally written into the UML diagram.  The first three functions the entry point for all of their subtypes.
	//
	void					buildStatement
								  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
								  std::shared_ptr<OperationImpl> function,
								  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
								  const clang::Stmt * compoundStatement,
								  TreeParserVisitor * treeParser);
	void					buildExpression
								  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
								  std::shared_ptr<OperationImpl> function,
								  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
								  const clang::Expr * expression,
								  TreeParserVisitor * treeParser);
	std::stringstream &			buildExpression
								  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
								  std::stringstream & sstream,
								  const clang::Expr * expression,
								  TreeParserVisitor * treeParser);

	void					buildDeclStmt
								  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
								  std::shared_ptr<OperationImpl> function,
								  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
								  const clang::DeclStmt * declStatement,
								  TreeParserVisitor * treeParser);
	void					buildNullStmt
								  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
								  std::shared_ptr<OperationImpl> function,
								  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
								  const clang::NullStmt * nullStatement,
								  TreeParserVisitor * treeParser);
	void					buildCompoundStmt
								  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::CompoundStmt * compoundStatement,
							  TreeParserVisitor * treeParser);
void					buildSwitchCase
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::SwitchCase * switchCaseStatement,
							  TreeParserVisitor * treeParser);
void					buildLabelStmt
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::LabelStmt * labelStatement,
							  TreeParserVisitor * treeParser);
void					buildAttributedStmt
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::AttributedStmt * attributedStatement,
							  TreeParserVisitor * treeParser);
void					buildIfStmt
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::IfStmt * ifStatement,
							  TreeParserVisitor * treeParser);
void					buildSwitchStmt
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::SwitchStmt * switchStatement,
							  TreeParserVisitor * treeParser);
void					buildWhileStmt
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::WhileStmt * whileStatement,
							  TreeParserVisitor * treeParser);
void					buildDoStmt
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::DoStmt * doStatement,
							  TreeParserVisitor * treeParser);
void					buildForStmt
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::ForStmt * forStatement,
							  TreeParserVisitor * treeParser);
void					buildCXXForRangeStmt
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::CXXForRangeStmt * cxxForRangeStatement,
							  TreeParserVisitor * treeParser);
void					buildGotoStmt
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::GotoStmt * gotoStatement,
							  TreeParserVisitor * treeParser);
void					buildIndirectGotoStmt
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::IndirectGotoStmt * indirectGotoStatement,
							  TreeParserVisitor * treeParser);
void					buildContinueStmt
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::ContinueStmt * continueStatement,
							  TreeParserVisitor * treeParser);
void					buildBreakStmt
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::BreakStmt * breakStatement,
							  TreeParserVisitor * treeParser);
void					buildReturnStmt
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::ReturnStmt * returnStatement,
							  TreeParserVisitor * treeParser);
void					buildCapturedStmt
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::CapturedStmt * capturedStatement,
							  TreeParserVisitor * treeParser);
void					buildCXXCatchStmt
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::CXXCatchStmt * cxxCatchStatement,
							  TreeParserVisitor * treeParser);
void					buildCXXTryStmt
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::CXXTryStmt * cxxTryStatement,
							  TreeParserVisitor * treeParser);
void					buildCoroutineBodyStmt
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::CoroutineBodyStmt * coroutineBodyStatement,
							  TreeParserVisitor * treeParser);
void					buildCoreturnStmt
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::CoreturnStmt * coreturnStatement,
							  TreeParserVisitor * treeParser);

void					buildCXXRewrittenBinaryOperator
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::CXXRewrittenBinaryOperator * cxxRewrittenBinaryOperator,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildCXXRewrittenBinaryOperator
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::CXXRewrittenBinaryOperator * cxxRewrittenBinaryOperator,
							  TreeParserVisitor * treeParser);
void					buildCXXBoolLiteralExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::CXXBoolLiteralExpr * cxxBoolLiteralExpr,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildCXXBoolLiteralExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::CXXBoolLiteralExpr * cxxBoolLiteralExpr,
							  TreeParserVisitor * treeParser);
void					buildCXXNullPtrLiteralExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::CXXNullPtrLiteralExpr * cxxNullPtrLiteralExpr,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildCXXNullPtrLiteralExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::CXXNullPtrLiteralExpr * cxxNullPtrLiteralExpr,
							  TreeParserVisitor * treeParser);
void					buildCXXStdInitializerListExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::CXXStdInitializerListExpr * cxxStdInitializerListExpr,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildCXXStdInitializerListExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::CXXStdInitializerListExpr * cxxStdInitializerListExpr,
							  TreeParserVisitor * treeParser);
void					buildCXXTypeidExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::CXXTypeidExpr * cxxTypeidExpr,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildCXXTypeidExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::CXXTypeidExpr * cxxTypeidExpr,
							  TreeParserVisitor * treeParser);
void					buildCXXThisExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::CXXThisExpr * cxxThisExpr,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildCXXThisExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::CXXThisExpr * cxxThisExpr,
							  TreeParserVisitor * treeParser);
void					buildCXXThrowExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::CXXThrowExpr * cxxThrowExpr,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildCXXThrowExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::CXXThrowExpr * cxxThrowExpr,
							  TreeParserVisitor * treeParser);
void					buildCXXDefaultArgExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::CXXDefaultArgExpr * cxxDefaultArgExpr,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildCXXDefaultArgExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::CXXDefaultArgExpr * cxxDefaultArgExpr,
							  TreeParserVisitor * treeParser);
void					buildCXXDefaultInitExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::CXXDefaultInitExpr * cxxDefaultInitExpr,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildCXXDefaultInitExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::CXXDefaultInitExpr * cxxDefaultInitExpr,
							  TreeParserVisitor * treeParser);
void					buildCXXBindTemporaryExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::CXXBindTemporaryExpr * cxxBindTemporaryExpr,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildCXXBindTemporaryExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::CXXBindTemporaryExpr * cxxBindTemporaryExpr,
							  TreeParserVisitor * treeParser);
void					buildCXXConstructExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::CXXConstructExpr * cxxConstructExpr,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildCXXConstructExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::CXXConstructExpr * cxxConstructExpr,
							  TreeParserVisitor * treeParser);
void					buildCXXInheritedCtorInitExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::CXXInheritedCtorInitExpr * cxxInheritedCtorInitExpr,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildCXXInheritedCtorInitExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::CXXInheritedCtorInitExpr * cxxInheritedCtorInitExpr,
							  TreeParserVisitor * treeParser);
void					buildLambdaExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::LambdaExpr * lambdaExpr,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildLambdaExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::LambdaExpr * lambdaExpr,
							  TreeParserVisitor * treeParser);
void					buildCXXScalarValueInitExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::CXXScalarValueInitExpr * cxxScalarValueInitExpr,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildCXXScalarValueInitExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::CXXScalarValueInitExpr * cxxScalarValueInitExpr,
							  TreeParserVisitor * treeParser);
void					buildCXXNewExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::CXXNewExpr * cxxNewExpr,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildCXXNewExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::CXXNewExpr * cxxNewExpr,
							  TreeParserVisitor * treeParser);
void					buildCXXDeleteExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::CXXDeleteExpr * cxxDeleteExpr,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildCXXDeleteExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::CXXDeleteExpr * cxxDeleteExpr,
							  TreeParserVisitor * treeParser);
void					buildCXXPseudoDestructorExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::CXXPseudoDestructorExpr * cxxPseudoDestructorExpr,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildCXXPseudoDestructorExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::CXXPseudoDestructorExpr * cxxPseudoDestructorExpr,
							  TreeParserVisitor * treeParser);
void					buildTypeTraitExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::TypeTraitExpr * typeTraitExpr,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildTypeTraitExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::TypeTraitExpr * typeTraitExpr,
							  TreeParserVisitor * treeParser);
void					buildArrayTypeTraitExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::ArrayTypeTraitExpr * arrayTypeTraitExpr,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildArrayTypeTraitExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::ArrayTypeTraitExpr * arrayTypeTraitExpr,
							  TreeParserVisitor * treeParser);
void					buildExpressionTraitExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::ExpressionTraitExpr * expressionTraitExpr,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildExpressionTraitExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::ExpressionTraitExpr * expressionTraitExpr,
							  TreeParserVisitor * treeParser);
void					buildOverloadExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::OverloadExpr * overloadExpr,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildOverloadExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::OverloadExpr * overloadExpr,
							  TreeParserVisitor * treeParser);
void					buildDependentScopeDeclRefExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::DependentScopeDeclRefExpr * dependentScopeDeclRefExpr,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildDependentScopeDeclRefExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::DependentScopeDeclRefExpr * dependentScopeDeclRefExpr,
							  TreeParserVisitor * treeParser);
void					buildCXXUnresolvedConstructExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::CXXUnresolvedConstructExpr * cxxUnresolvedConstructExpr,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildCXXUnresolvedConstructExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::CXXUnresolvedConstructExpr * cxxUnresolvedConstructExpr,
							  TreeParserVisitor * treeParser);
void					buildCXXDependentScopeMemberExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::CXXDependentScopeMemberExpr * cxxDependentScopeMemberExpr,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildCXXDependentScopeMemberExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::CXXDependentScopeMemberExpr * cxxDependentScopeMemberExpr,
							  TreeParserVisitor * treeParser);
void					buildCXXNoexceptExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::CXXNoexceptExpr * cxxNoexceptExpr,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildCXXNoexceptExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::CXXNoexceptExpr * cxxNoexceptExpr,
							  TreeParserVisitor * treeParser);
void					buildPackExpansionExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::PackExpansionExpr * packExpansionExpr,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildPackExpansionExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::PackExpansionExpr * packExpansionExpr,
							  TreeParserVisitor * treeParser);
void					buildSizeOfPackExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::SizeOfPackExpr * sizeOfPackExpr,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildSizeOfPackExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::SizeOfPackExpr * sizeOfPackExpr,
							  TreeParserVisitor * treeParser);
void					buildSubstNonTypeTemplateParmExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::SubstNonTypeTemplateParmExpr * substNonTypeTemplateParmExpr,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildSubstNonTypeTemplateParmExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::SubstNonTypeTemplateParmExpr * substNonTypeTemplateParmExpr,
							  TreeParserVisitor * treeParser);
void					buildSubstNonTypeTemplateParmPackExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::SubstNonTypeTemplateParmPackExpr *
							    substNonTypeTemplateParmPackExpr,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildSubstNonTypeTemplateParmPackExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::SubstNonTypeTemplateParmPackExpr *
							    substNonTypeTemplateParmPackExpr,
							    TreeParserVisitor * treeParser);
void					buildFunctionParmPackExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::FunctionParmPackExpr * functionParmPackExpr,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildFunctionParmPackExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::FunctionParmPackExpr * functionParmPackExpr,
							  TreeParserVisitor * treeParser);
void					buildMaterializeTemporaryExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::MaterializeTemporaryExpr * materializeTemporaryExpr,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildMaterializeTemporaryExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::MaterializeTemporaryExpr * materializeTemporaryExpr,
							  TreeParserVisitor * treeParser);
void					buildCXXFoldExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::CXXFoldExpr * cxxFoldExpr,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildCXXFoldExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::CXXFoldExpr * cxxFoldExpr,
							  TreeParserVisitor * treeParser);
void					buildCoroutineSuspendExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::CoroutineSuspendExpr * coroutineSuspendExpr,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildCoroutineSuspendExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::CoroutineSuspendExpr * coroutineSuspendExpr,
							  TreeParserVisitor * treeParser);
void					buildDependentCoawaitExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::DependentCoawaitExpr * dependentCoawaitExpr,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildDependentCoawaitExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::DependentCoawaitExpr * dependentCoawaitExpr,
							  TreeParserVisitor * treeParser);
void					buildFullExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::FullExpr * fullExpr,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildFullExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::FullExpr * fullExpr,
							  TreeParserVisitor * treeParser);
void					buildOpaqueValueExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::OpaqueValueExpr * opaqueValueExpr,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildOpaqueValueExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::OpaqueValueExpr * opaqueValueExpr,
							  TreeParserVisitor * treeParser);
void					buildDeclRefExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::DeclRefExpr * declRefExpr,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildDeclRefExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::DeclRefExpr * declRefExpr,
							  TreeParserVisitor * treeParser);
void					buildIntegerLiteral
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::IntegerLiteral * integerLiteral,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildIntegerLiteral
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::IntegerLiteral * integerLiteral,
							  TreeParserVisitor * treeParser);
void					buildFixedPointLiteral
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::FixedPointLiteral * fixedPointLiteral,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildFixedPointLiteral
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::FixedPointLiteral * fixedPointLiteral,
							  TreeParserVisitor * treeParser);
void					buildCharacterLiteral
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::CharacterLiteral * characterLiteral,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildCharacterLiteral
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::CharacterLiteral * characterLiteral,
							  TreeParserVisitor * treeParser);
void					buildFloatingLiteral
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::FloatingLiteral * floatingLiteral,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildFloatingLiteral
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::FloatingLiteral * floatingLiteral,
							  TreeParserVisitor * treeParser);
void					buildImaginaryLiteral
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::ImaginaryLiteral * imaginaryLiteral,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildImaginaryLiteral
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::ImaginaryLiteral * imaginaryLiteral,
							  TreeParserVisitor * treeParser);
void					buildStringLiteral
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::StringLiteral * stringLiteral,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildStringLiteral
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::StringLiteral * stringLiteral,
							  TreeParserVisitor * treeParser);
void					buildPredefinedExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::PredefinedExpr * predefinedExpr,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildPredefinedExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::PredefinedExpr * predefinedExpr,
							  TreeParserVisitor * treeParser);
void					buildParenExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::ParenExpr * parenExpr,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildParenExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::ParenExpr * parenExpr,
							  TreeParserVisitor * treeParser);
void					buildUnaryOperator
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::UnaryOperator * unaryOperator,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildUnaryOperator
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::UnaryOperator * unaryOperator,
							  TreeParserVisitor * treeParser);
void					buildOffsetOfExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::OffsetOfExpr * offsetOfExpr,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildOffsetOfExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::OffsetOfExpr * offsetOfExpr,
							  TreeParserVisitor * treeParser);
void					buildUnaryExprOrTypeTraitExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::UnaryExprOrTypeTraitExpr * unaryExprOrTypeTraitExpr,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildUnaryExprOrTypeTraitExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::UnaryExprOrTypeTraitExpr * unaryExprOrTypeTraitExpr,
							  TreeParserVisitor * treeParser);
void					buildArraySubscriptExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::ArraySubscriptExpr * arraySubscriptExpr,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildArraySubscriptExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::ArraySubscriptExpr * arraySubscriptExpr,
							  TreeParserVisitor * treeParser);
void					buildMatrixSubscriptExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::MatrixSubscriptExpr * matrixSubscriptExpr,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildMatrixSubscriptExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::MatrixSubscriptExpr * matrixSubscriptExpr,
							  TreeParserVisitor * treeParser);
void					buildCallExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::CallExpr * callExpr,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildCallExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::CallExpr * callExpr,
							  TreeParserVisitor * treeParser);
void					buildMemberExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::MemberExpr * memberExpr,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildMemberExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::MemberExpr * memberExpr,
							  TreeParserVisitor * treeParser);
void					buildCompoundLiteralExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::CompoundLiteralExpr * compoundLiteralExpr,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildCompoundLiteralExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::CompoundLiteralExpr * compoundLiteralExpr,
							  TreeParserVisitor * treeParser);
void					buildCastExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::CastExpr * castExpr,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildCastExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::CastExpr * castExpr,
							  TreeParserVisitor * treeParser);
void					buildBinaryOperator
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::BinaryOperator * binaryOperator,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildBinaryOperator
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::BinaryOperator * binaryOperator,
							  TreeParserVisitor * treeParser);
void					buildConditionalOperator
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::ConditionalOperator * conditionalOperator,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildConditionalOperator
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::ConditionalOperator * conditionalOperator,
							  TreeParserVisitor * treeParser);
void					buildBinaryConditionalOperator
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::BinaryConditionalOperator * binaryConditionalOperator,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildBinaryConditionalOperator
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::BinaryConditionalOperator * binaryConditionalOperator,
							  TreeParserVisitor * treeParser);
void					buildAddrLabelExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::AddrLabelExpr * addrLabelExpr,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildAddrLabelExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::AddrLabelExpr * addrLabelExpr,
							  TreeParserVisitor * treeParser);
void					buildStmtExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::StmtExpr * stmtExpr,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildStmtExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::StmtExpr * stmtExpr,
							  TreeParserVisitor * treeParser);
void					buildShuffleVectorExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::ShuffleVectorExpr * shuffleVectorExpr,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildShuffleVectorExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::ShuffleVectorExpr * shuffleVectorExpr,
							  TreeParserVisitor * treeParser);
void					buildConvertVectorExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::ConvertVectorExpr * convertVectorExpr,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildConvertVectorExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::ConvertVectorExpr * convertVectorExpr,
							  TreeParserVisitor * treeParser);
void					buildChooseExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::ChooseExpr * chooseExpr,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildChooseExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::ChooseExpr * chooseExpr,
							  TreeParserVisitor * treeParser);
void					buildGNUNullExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::GNUNullExpr * gNUNullExpr,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildGNUNullExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::GNUNullExpr * gNUNullExpr,
							  TreeParserVisitor * treeParser);
void					buildVAArgExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::VAArgExpr * vAArgExpr,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildVAArgExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::VAArgExpr * vAArgExpr,
							  TreeParserVisitor * treeParser);
void					buildSourceLocExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::SourceLocExpr * sourceLocExpr,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildSourceLocExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::SourceLocExpr * sourceLocExpr,
							  TreeParserVisitor * treeParser);
void					buildInitListExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::InitListExpr * initListExpr,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildInitListExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::InitListExpr * initListExpr,
							  TreeParserVisitor * treeParser);
void					buildDesignatedInitExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::DesignatedInitExpr * designatedInitExpr,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildDesignatedInitExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::DesignatedInitExpr * designatedInitExpr,
							  TreeParserVisitor * treeParser);
void					buildNoInitExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::NoInitExpr * noInitExpr,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildNoInitExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::NoInitExpr * noInitExpr,
							  TreeParserVisitor * treeParser);
void					buildDesignatedInitUpdateExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::DesignatedInitUpdateExpr * designatedInitUpdateExpr,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildDesignatedInitUpdateExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::DesignatedInitUpdateExpr * designatedInitUpdateExpr,
							  TreeParserVisitor * treeParser);
void					buildArrayInitLoopExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::ArrayInitLoopExpr * arrayInitLoopExpr,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildArrayInitLoopExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::ArrayInitLoopExpr * arrayInitLoopExpr,
							  TreeParserVisitor * treeParser);
void					buildArrayInitIndexExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::ArrayInitIndexExpr * arrayInitIndexExpr,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildArrayInitIndexExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::ArrayInitIndexExpr * arrayInitIndexExpr,
							  TreeParserVisitor * treeParser);
void					buildImplicitValueInitExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::ImplicitValueInitExpr * implicitValueInitExpr,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildImplicitValueInitExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::ImplicitValueInitExpr * implicitValueInitExpr,
							  TreeParserVisitor * treeParser);
void					buildParenListExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::ParenListExpr * parenListExpr,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildParenListExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::ParenListExpr * parenListExpr,
							  TreeParserVisitor * treeParser);
void					buildGenericSelectionExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::GenericSelectionExpr * genericSelectionExpr,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildGenericSelectionExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::GenericSelectionExpr * genericSelectionExpr,
							  TreeParserVisitor * treeParser);
void					buildExtVectorElementExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::ExtVectorElementExpr * extVectorElementExpr,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildExtVectorElementExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::ExtVectorElementExpr * extVectorElementExpr,
							  TreeParserVisitor * treeParser);
void					buildBlockExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::BlockExpr * blockExpr,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildBlockExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::BlockExpr * blockExpr,
							  TreeParserVisitor * treeParser);
void					buildAsTypeExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::AsTypeExpr * asTypeExpr,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildAsTypeExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::AsTypeExpr * asTypeExpr,
							  TreeParserVisitor * treeParser);
void					buildPseudoObjectExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::PseudoObjectExpr * pseudoObjectExpr,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildPseudoObjectExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::PseudoObjectExpr * pseudoObjectExpr,
							  TreeParserVisitor * treeParser);
void					buildAtomicExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::InteractionFragment> fragment,
							  const clang::AtomicExpr * atomicExpr,
							  TreeParserVisitor * treeParser);
std::stringstream &			buildAtomicExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::AtomicExpr * atomicExpr,
							  TreeParserVisitor * treeParser);
}

#endif // TREEPARSERSTATEMENT_H
