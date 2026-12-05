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

#include "CPPStereotypes.h"
#include "NameIdentity.h"
#include "OperationIdentity.h"
#include "TreeParser.h"
#include "TreeParserOperation.h"
#include "TreeParserStatement.h"
#include "TreeParserTemplate.h"
#include "TreeParserType.h"
#include "UMLImplementations.h"

#include <Class.h>
#include <ClassificationEnumerations.h>
#include <InteractionsEnumerations.h>
#include <BehaviorExecutionSpecification.h>
#include <CombinedFragment.h>
#include <ExecutionOccurrenceSpecification.h>
#include <Interaction.h>
#include <InteractionFragment.h>
#include <InteractionOperand.h>
#include <Lifeline.h>
#include <MessageOccurrenceSpecification.h>
#include <TemplateBinding.h>
#include <TemplateSignature.h>
#include <Type.h>

#include <cassert>

#include <llvm/Support/Debug.h>			// for LLVM_DEBUG

#include <clang/AST/Decl.h>			// for FunctionDecl, ParmVarDecl
#include <clang/AST/DeclCXX.h>			// for CXXMethodDecl, CXXRecordDecl

#define DEBUG_TYPE "TreeParserOperation"

using namespace TreeParserStatement;
using namespace TreeParserTemplate;
using namespace TreeParserType;

namespace TreeParserOperation
{

namespace
{
void addTemplateArguments(std::shared_ptr<OperationImpl> op, const clang::TemplateArgumentList * arguments,
  TreeParserVisitor * treeParser)
{
	if (!arguments || !op->getOwnedTemplateSignature())
		return;

	auto	binding(std::make_shared<UML::CommonStructure::TemplateBinding>());

	op->addTemplateBinding(binding);
	binding->setBoundElement(op);
	binding->setSignature(op->getOwnedTemplateSignature());

	unpackTemplateArguments(op, binding, arguments->asArray(), treeParser);
}
}

void addTemplateArguments(std::shared_ptr<UML::Interactions::Interaction> interaction,
  const clang::TemplateArgumentList * arguments, TreeParserVisitor * treeParser)
{
	if (!arguments || !interaction->getOwnedTemplateSignature())
		return;

	auto	binding(std::make_shared<UML::CommonStructure::TemplateBinding>());

	interaction->addTemplateBinding(binding);
	binding->setBoundElement(interaction);
	binding->setSignature(interaction->getOwnedTemplateSignature());

	unpackTemplateArguments(interaction, binding, arguments->asArray(), treeParser);
}

const clang::TemplateArgumentList * getClassTemplateArguments(const clang::CXXRecordDecl * c)
{
	switch(c->getTemplateSpecializationKind())
	{
	case clang::TSK_Undeclared:
		return nullptr;
	case clang::TSK_ImplicitInstantiation:
	case clang::TSK_ExplicitInstantiationDeclaration:
	case clang::TSK_ExplicitInstantiationDefinition:
		if (const clang::ClassTemplateSpecializationDecl * specialization =
		  clang::dyn_cast<clang::ClassTemplateSpecializationDecl>(c))
			return &specialization->getTemplateInstantiationArgs();
		else
			return nullptr;
	case clang::TSK_ExplicitSpecialization:
		if (const clang::ClassTemplateSpecializationDecl * specialization =
		  clang::dyn_cast<clang::ClassTemplateSpecializationDecl>(c))
			return &specialization->getTemplateArgs();
		else
			return nullptr;
	}
}

//
// Get the class template parameters for the method by querying its base class.
//
void addTemplateParameters(std::shared_ptr<OperationImpl> op,
  clang::FunctionTemplateDecl * declaration,
  TreeParserVisitor * treeParser)
{
	if (!declaration || !(declaration = declaration->getCanonicalDecl()))
		return;

	std::vector<const clang::TemplateParameterList *>	parameterLists;

	collectTemplateParameterLists(declaration, parameterLists);

	if (parameterLists.empty())
		return;

	auto	templateSignature(std::make_shared<UML::CommonStructure::TemplateSignature>());

	op->setOwnedTemplateSignature(templateSignature);
	templateSignature->setTemplateKW(op);

	for (const clang::TemplateParameterList * parameterList : parameterLists)
		for (const clang::NamedDecl * parameter : parameterList->asArray())
		{
			std::string				name(parameter->getNameAsString());

			LLVM_DEBUG({llvm::dbgs() << "\t\tTemplate Parameter:  " << name << " in " << op->getName();});

			std::shared_ptr<TemplateParameterImpl>	umlTemplateParameter(std::make_shared<TemplateParameterImpl>());
			std::shared_ptr<UML::Classification::Property>
			  parameteredElement(TreeParserTemplate::buildTemplateParameterElement(parameter, umlTemplateParameter, treeParser));

			umlTemplateParameter->setSignature(templateSignature);
			umlTemplateParameter->setOwnedParameteredElement(parameteredElement);
			templateSignature->addOwnedParameter(umlTemplateParameter);
		}
}

std::shared_ptr<OperationImpl> buildOperation(const std::string & functionName,
  std::shared_ptr<UML::CommonStructure::Type> resultType,
  std::shared_ptr<UML::StructuredClassifiers::Class> parentClass,
  const clang::FunctionDecl * functionDecl,
  TreeParserVisitor * treeParser, bool attachToClass)
{
	std::shared_ptr<OperationImpl>	op(std::make_shared<OperationImpl>());

	op->setName(functionName);

	if (resultType)
	{
		op->setType(resultType);
	}
	else
	{
		// Presumably a constructor
		op->setType(makeSimpleType("void"));
	}

	addTemplateParameters(op, functionDecl->getPrimaryTemplate(), treeParser);
	addTemplateArguments(op, functionDecl->getTemplateSpecializationArgs(), treeParser);
	if (functionDecl->getTemplateSpecializationInfo())
		addTemplateArguments(op, functionDecl->getTemplateSpecializationInfo()->TemplateArguments, treeParser);

	if (attachToClass)
	{
		op->setOwner(parentClass);
		op->setClassKW(parentClass);
		parentClass->addOwnedOperation(op);
	}

	op->setIsVariadic(functionDecl->isVariadic());

	if (const clang::CXXMethodDecl * methodDecl = clang::dyn_cast<clang::CXXMethodDecl>(functionDecl))
	{
		op->setIsConstMethod(methodDecl->isConst());
		op->setIsVolatileMethod(methodDecl->isVolatile());

		if (methodDecl->isConst())
			op->addStereotype(std::make_shared<StereotypeConst>());
		if (methodDecl->isVolatile())
			op->addStereotype(std::make_shared<StereotypeVolatile>());

		switch(methodDecl->getRefQualifier())
		{
		case clang::RQ_LValue:
			op->setRefQualifier(OperationRefQualifier::LValue);
			op->addStereotype(std::make_shared<StereotypeLValueRefQualified>());
			break;
		case clang::RQ_RValue:
			op->setRefQualifier(OperationRefQualifier::RValue);
			op->addStereotype(std::make_shared<StereotypeRValueRefQualified>());
			break;
		case clang::RQ_None:
			op->setRefQualifier(OperationRefQualifier::None);
			break;
		}
	}

	if (functionDecl->isVariadic())
		op->addStereotype(std::make_shared<StereotypeVariadic>());

	op->setConstraintIdentity(buildFunctionConstraintIdentity(*functionDecl));
	// Retain the selected template pattern so sequence expansion can match its modeled body.
	if (const clang::FunctionDecl * pattern = functionDecl->getTemplateInstantiationPattern();
	  pattern && pattern != functionDecl)
		op->setTemplatePatternSignatureKey(buildFunctionDeclSignatureKey(*pattern, treeParser));

	if (resultType)
	{
		std::shared_ptr<ParameterImpl>	returnParameter(std::make_shared<ParameterImpl>());

		returnParameter->setDirection(UML::Classification::RETURN);
		returnParameter->setName("_return");
		returnParameter->setType(resultType);
		returnParameter->setOperation(op);
		op->addOwnedParameterRedefined(returnParameter);
	}

	bool isFirstArg(true);

	for (clang::ParmVarDecl * parmDecl : functionDecl->parameters())
	{
		std::string	parmName(parmDecl->getNameAsString());
		auto [parmType, parmTypeName, parmCardinality]	= buildType(parmDecl->getType(), parentClass, treeParser);

		if (isFirstArg || parmTypeName != "void" || parmCardinality != "1")
		{
			std::shared_ptr<ParameterImpl>	p(std::make_shared<ParameterImpl>());

			if (parmTypeName.contains("const"))
				p->setDirection(UML::Classification::IN);
			else if (parmTypeName.contains("&"))
				p->setDirection(UML::Classification::INOUT);
			else
				p->setDirection(UML::Classification::IN);

			p->setName(parmName.empty() ? "_" : parmName);
			p->setType(parmType);
			p->setSignatureIdentity(buildSignatureTypeIdentity(parmDecl->getType(), treeParser));
			p->setMatchingIdentity(buildMatchingTypeIdentity(parmDecl->getType(), treeParser));

			clang::Expr *	defaultValue(parmDecl->getDefaultArg());

			if (defaultValue)
			{
				ExpressionText	valueStream;

				buildExpression(parentClass, valueStream, defaultValue, treeParser);
				p->setDefaultValue(valueStream.retain());
			}

			p->setOperation(op);
			op->addOwnedParameterRedefined(p);
		}
		else
		{
			clang::FullSourceLoc	fullLocation(treeParser->getContext()->getFullLoc(functionDecl->getBeginLoc()));

			treeParser->reportWarning(fullLocation,
			  "Potential Error:  firstArg ", isFirstArg, ", type ", parmTypeName, ", cardinality ", parmCardinality);
		}
	}

	return op;
}

std::shared_ptr<UML::Interactions::Interaction>
  buildFunctionFoundation(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function)
{
	std::shared_ptr<InteractionImpl>			interaction(new InteractionImpl); // Also Behavior
	std::shared_ptr<UML::Interactions::Lifeline>		lifeline(new UML::Interactions::Lifeline);

	//
	// owningClass->(interaction, function)
	// function->interaction->beSpec->(start, finish)
	//                              ->order
	//                              ->lifeline
	//                      ->lifeline
	// (start, finish)->lifeline->interaction
	//

	owningClass->addOwnedBehavior(interaction);
	interaction->setContext(owningClass);
	interaction->setOwner(owningClass);
	//
	// Artificial name for the non-structural behavior class containing the interactions for this function.
	// It will never appear in a diagram, and it is set to support debugging.
	//
	interaction->setName(owningClass->getName() + "_" + function->getName() + "_Behaviors");

	interaction->setSpecification(function);
	function->addMethod(interaction);

	interaction->addLifeline(lifeline);
	lifeline->setInteraction(interaction);
	initializeInteraction(interaction, lifeline);

	return interaction;
}

std::shared_ptr<UML::Interactions::Interaction>
  getOwningInteraction(std::shared_ptr<UML::Interactions::InteractionFragment> scope)
{
	for (std::shared_ptr<UML::CommonStructure::Element> owner = scope; owner; owner = owner->getOwner())
		if (auto interaction = std::dynamic_pointer_cast<UML::Interactions::Interaction>(owner))
			return interaction;
	assert(false && "Statement scope has no owning operation Interaction");
	return nullptr;
}

void appendInteractionFragment(std::shared_ptr<UML::Interactions::InteractionFragment> scope,
  std::shared_ptr<UML::Interactions::InteractionFragment> fragment)
{
	if (auto interaction = std::dynamic_pointer_cast<UML::Interactions::Interaction>(scope))
	{
		// Keep the operation's finish boundary after every appended statement.
		auto finish = getBehaviorSpecification(interaction)->getFinish();
		interaction->removeFragment(finish);
		interaction->addFragment(fragment);
		interaction->addFragment(finish);
		fragment->setEnclosingInteraction(interaction);
	}
	else if (auto operand = std::dynamic_pointer_cast<UML::Interactions::InteractionOperand>(scope))
	{
		operand->addFragment(fragment);
		fragment->setEnclosingOperand(operand);
	}
	else
		assert(false && "Statements require an Interaction or InteractionOperand scope");
}

void ownInteractionOccurrence(std::shared_ptr<UML::Interactions::InteractionFragment> scope,
  std::shared_ptr<UML::Interactions::OccurrenceSpecification> occurrence,
  std::shared_ptr<UML::Interactions::Lifeline> lifeline)
{
	appendInteractionFragment(scope, occurrence);
	occurrence->setCoveredRedefined(lifeline);
	lifeline->addCoveredBy(occurrence);
}

std::shared_ptr<UML::Interactions::Lifeline>
  getExecutionLifeline(std::shared_ptr<UML::Interactions::InteractionFragment> scope)
{
	return getBehaviorSpecification(getOwningInteraction(scope))->getStart()->getCoveredRedefined();
}

void initializeInteraction(std::shared_ptr<UML::Interactions::Interaction> interaction,
  std::shared_ptr<UML::Interactions::Lifeline> lifeline)
{
	std::shared_ptr<UML::Interactions::BehaviorExecutionSpecification>
								beSpec(new UML::Interactions::BehaviorExecutionSpecification);
	std::shared_ptr<UML::Interactions::ExecutionOccurrenceSpecification>
								start(new UML::Interactions::ExecutionOccurrenceSpecification);
	std::shared_ptr<UML::Interactions::ExecutionOccurrenceSpecification>
								finish(new UML::Interactions::ExecutionOccurrenceSpecification);

	beSpec->setBehavior(interaction);
	beSpec->setEnclosingInteraction(interaction);
	interaction->addFragment(start);
	interaction->addFragment(beSpec);
	interaction->addFragment(finish);
	start->setEnclosingInteraction(interaction);
	finish->setEnclosingInteraction(interaction);
	beSpec->addCovered(lifeline);

	interaction->addCovered(lifeline);
	lifeline->addCoveredBy(beSpec);
	lifeline->addCoveredBy(interaction);

	start->setExecution(beSpec);
	finish->setExecution(beSpec);
	start->setCoveredRedefined(lifeline);
	finish->setCoveredRedefined(lifeline);
	lifeline->addCoveredBy(start);
	lifeline->addCoveredBy(finish);
	beSpec->setStart(start);
	beSpec->setFinish(finish);

}

void initializeOperand(std::shared_ptr<UML::Interactions::CombinedFragment> cf,
  std::shared_ptr<InteractionOperandImpl> operand)
{
	cf->addOperand(operand);
	operand->setOwner(cf);
	auto lifeline = getExecutionLifeline(cf);
	operand->addCovered(lifeline);
	lifeline->addCoveredBy(operand);
}

void appendFragment(std::shared_ptr<UML::Interactions::InteractionFragment> scope,
  std::shared_ptr<UML::Interactions::CombinedFragment> cf)
{
	appendInteractionFragment(scope, cf);
	auto lifeline = getExecutionLifeline(scope);
	cf->addCovered(lifeline);
	lifeline->addCoveredBy(cf);
}

std::shared_ptr<UML::Interactions::BehaviorExecutionSpecification>
  getBehaviorSpecification(std::shared_ptr<UML::Interactions::Interaction> compoundStmt)
{
	for (std::shared_ptr<UML::Interactions::InteractionFragment> fragment : compoundStmt->getFragment())
	{
		std::shared_ptr<UML::Interactions::BehaviorExecutionSpecification> beSpec
		  (std::dynamic_pointer_cast<UML::Interactions::BehaviorExecutionSpecification>(fragment));

		if (beSpec)
			return beSpec;
	}

	assert(false && "Interaction found without a BehaviorExecutionSpecification.");
}

} // namespace TreeParserOperation
