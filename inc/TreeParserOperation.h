// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 
// Program:  PlantUML-Generation Plugin
// File:     Functions for extracting operations
// Date:     18 September 2025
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
#ifndef TREEPARSEROPERATION_H
#define TREEPARSEROPERATION_H

#include <OperationIdentity.h>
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
#include <vector>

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
	class TemplateParameerList;
}

class TreeParserVisitor;
class OperationImpl;
class InteractionImpl;

//
// Operation Parsing
//

//
// Extract all of the parts of an operation, arguments, types, template parameters, etc., and attach it to the
// parentClass.  parentClass must be provided.  Non-class functions will be attached to a utility class.
//
std::shared_ptr<OperationImpl>		buildOperation(const std::string & functionName,
					  std::shared_ptr<UML::CommonStructure::Type> resultType,
					  std::shared_ptr<UML::StructuredClassifiers::Class> parentClass,
					  const clang::FunctionDecl * functionDecl,
					  TreeParserVisitor * treeParser);

//
// Implement all of the UML boilerplate defining the implementation of the function in the owningClass.  This includes
// creating a  top-level Lifeline to hold all of the function's interactions.
//
std::shared_ptr<UML::Interactions::Interaction>
					buildFunctionFoundation
					  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
					  std::shared_ptr<OperationImpl> function);

//
// Implement all of the UML boilerplate defining an Interaction attached to a Lifeline.  This is used
// for the main body of any function, and for each distinct block within the function.
//
void					initializeInteraction
					  (std::shared_ptr<UML::Interactions::Interaction> interaction,
					  std::shared_ptr<UML::Interactions::Lifeline> lifeline);

//
// Implement all of the UML boilerplate defining an Operand, that is, a call out from the current function to
// another function.
//
void					initializeOperand(std::shared_ptr<UML::Interactions::CombinedFragment> cf,
					  std::shared_ptr<UML::Interactions::InteractionOperand> operand,
					  std::shared_ptr<InteractionImpl> interaction,
					  std::shared_ptr<InteractionImpl> interactionBody,
					  std::shared_ptr<UML::Interactions::Interaction> fragment);

//
// Implement all of the UML boilerplate attaching a statement to an Interaction.
//
void					appendFragment(std::shared_ptr<UML::Interactions::Interaction> compoundStmt,
					  std::shared_ptr<UML::Interactions::Interaction> newStmt,
					  std::shared_ptr<UML::Interactions::CombinedFragment> cf);

//
// Return the enclosing Behavior containing the Interaction.
//
std::shared_ptr<UML::Interactions::BehaviorExecutionSpecification>
					getBehaviorSpecification
					  (std::shared_ptr<UML::Interactions::Interaction> compoundStmt);

//
// Get the template arguments of the class 'c' for later use with a function on that class.
//
const clang::TemplateArgumentList *	getClassTemplateArguments(const clang::CXXRecordDecl * c);

//
// Extract the template parameters of op from declaration.
//
void					collectTemplateParameterLists(const clang::FunctionTemplateDecl * decl,
					  std::vector<const clang::TemplateParameterList *> &out);

//
// Extract the template arguments, i.e., the types associated with a particular instantiation of a function
// template, of op from arguments.
//
void	addTemplateArguments(std::shared_ptr<UML::Interactions::Interaction> op, const clang::TemplateArgumentList * arguments,
	  TreeParserVisitor * treeParser);

#endif // TREEPARSEROPERATION_H
