// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 
// Program:  PlantUML-Generation Plugin
// File:     Functions for extracting operations
// Date:     18 September 2025
// Author:   J. S. Lindberg
// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 
#ifndef TREEPARSEROPERATION_H
#define TREEPARSEROPERATION_H

#include <TreeParserTypes.h>

#include <InteractionsEnumerations.h>

#include <clang/AST/DeclBase.h>
#include <clang/AST/Expr.h>
#include <clang/AST/TemplateBase.h>
#include <clang/AST/TemplateName.h>
#include <llvm/ADT/ArrayRef.h>

#include <memory>
#include <string>
#include <utility>

namespace UML
{
	namespace CommonStructure
	{
		class Type;
	}
	namespace Interactions
	{
		class BehaviorExecutionSpecification;
		class CombinedFragment;
		class ExecutionOccurrenceSpecification;
		class Interaction;
		class InteractionOperand;
		class Lifeline;
		class MessageOccurrenceSpecification;
	}
	namespace StructuredClassifiers
	{
		class Class;
	}
}

namespace clang
{
	class CXXRecordDecl;
	class FullSourceLoc;
	class FunctionDecl;
	class FunctionTemplateDecl;
	class TemplateArgumentList;
}

class TreeParserVisitor;
class OperationImpl;
class InteractionImpl;

//
// Operation Parsing
//
std::shared_ptr<OperationImpl>		buildOperation(const std::string & functionName,
							  std::shared_ptr<UML::CommonStructure::Type> resultType,
							  std::shared_ptr<UML::StructuredClassifiers::Class> parentClass,
							  const clang::FunctionDecl * functionDecl,
							  TreeParserVisitor * treeParser);
std::shared_ptr<UML::Interactions::Interaction>
					buildFunctionFoundation
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function);
void					initializeInteraction
							  (std::shared_ptr<UML::Interactions::Interaction> interaction,
							  std::shared_ptr<UML::Interactions::Lifeline> lifeline);
void					initializeOperand(std::shared_ptr<UML::Interactions::CombinedFragment> cf,
							  std::shared_ptr<UML::Interactions::InteractionOperand> operand,
							  std::shared_ptr<InteractionImpl> interaction,
							  std::shared_ptr<InteractionImpl> interactionBody,
							  std::shared_ptr<UML::Interactions::Interaction> fragment);
void					appendFragment(std::shared_ptr<UML::Interactions::Interaction> compoundStmt,
							  std::shared_ptr<UML::Interactions::Interaction> newStmt,
							  std::shared_ptr<UML::Interactions::CombinedFragment> cf);
std::shared_ptr<UML::Interactions::BehaviorExecutionSpecification>
					getBehaviorSpecification
							  (std::shared_ptr<UML::Interactions::Interaction> compoundStmt);

const clang::TemplateArgumentList *	getClassTemplateArguments(const clang::CXXRecordDecl * c);

void	addTemplateParameters(std::shared_ptr<OperationImpl> op, clang::FunctionTemplateDecl * declaration);

void	addTemplateArguments(std::shared_ptr<UML::Interactions::Interaction> op, const clang::TemplateArgumentList * arguments,
	  TreeParserVisitor * treeParser);

#endif // TREEPARSEROPERATION_H
