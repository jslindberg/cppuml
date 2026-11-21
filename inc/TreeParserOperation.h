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

#include <InteractionsEnumerations.h>

#include <memory>
#include <string>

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
		class InteractionFragment;
		class InteractionOperand;
		class Lifeline;
		class MessageOccurrenceSpecification;
		class OccurrenceSpecification;
	}
	namespace StructuredClassifiers
	{
		class Class;
	}
}

namespace clang
{
	class CXXRecordDecl;
	class FunctionDecl;
	class TemplateArgumentList;
}

class TreeParserVisitor;
class OperationImpl;
class InteractionImpl;
class InteractionOperandImpl;

//
// Operation Parsing
//

//
// Extract all of the parts of an operation, arguments, types, template parameters, etc., and attach it to the
// parentClass.  parentClass must be provided.  Non-class functions will be attached to a utility class.
//
namespace TreeParserOperation
{
	// Resolve execution coverage independently of the owned Lifeline collection.
	std::shared_ptr<UML::Interactions::Lifeline>
	  getExecutionLifeline(std::shared_ptr<UML::Interactions::InteractionFragment> scope);

	// The scope identifies the current container; ownership resolves the operation context.
	std::shared_ptr<UML::Interactions::Interaction>
	  getOwningInteraction(std::shared_ptr<UML::Interactions::InteractionFragment> scope);
	void appendInteractionFragment(std::shared_ptr<UML::Interactions::InteractionFragment> scope,
	  std::shared_ptr<UML::Interactions::InteractionFragment> fragment);

	// Append an occurrence with its containment and coverage inverses.
	void ownInteractionOccurrence(std::shared_ptr<UML::Interactions::InteractionFragment> scope,
	  std::shared_ptr<UML::Interactions::OccurrenceSpecification> occurrence,
	  std::shared_ptr<UML::Interactions::Lifeline> lifeline);

	std::shared_ptr<OperationImpl>		buildOperation(const std::string & functionName,
						  std::shared_ptr<UML::CommonStructure::Type> resultType,
						  std::shared_ptr<UML::StructuredClassifiers::Class> parentClass,
						  const clang::FunctionDecl * functionDecl,
						  TreeParserVisitor * treeParser,
						  bool attachToClass = true);

	//
	// Implement all of the UML boilerplate defining the implementation of the function in the owningClass.  This includes
	// creating a  top-level Lifeline to hold all of the function's interactions.
	//
	std::shared_ptr<UML::Interactions::Interaction>
						buildFunctionFoundation
						  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
						  std::shared_ptr<OperationImpl> function);

	//
	// Initialize an execution covering an existing Lifeline without changing its ownership.
	// The operation foundation owns the Lifeline; nested blocks only cover it.
	//
	void					initializeInteraction
						  (std::shared_ptr<UML::Interactions::Interaction> interaction,
						  std::shared_ptr<UML::Interactions::Lifeline> lifeline);

	//
	// Initialize an operand whose ordered fragments directly contain its body.
	//
	void					initializeOperand(std::shared_ptr<UML::Interactions::CombinedFragment> cf,
						  std::shared_ptr<InteractionOperandImpl> operand);

	//
	// Implement all of the UML boilerplate attaching a statement to an Interaction.
	//
	void					appendFragment(std::shared_ptr<UML::Interactions::InteractionFragment> scope,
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
	// Extract the template arguments, i.e., the types associated with a particular instantiation of a function
	// template, of op from arguments.
	//
	void	addTemplateArguments(std::shared_ptr<UML::Interactions::Interaction> op,
		  const clang::TemplateArgumentList * arguments,
		  TreeParserVisitor * treeParser);
}

#endif // TREEPARSEROPERATION_H
