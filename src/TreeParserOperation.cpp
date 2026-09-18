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
#include <GeneralOrdering.h>
#include <Interaction.h>
#include <InteractionFragment.h>
#include <InteractionOperand.h>
#include <Lifeline.h>
#include <MessageOccurrenceSpecification.h>
#include <Type.h>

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

	std::shared_ptr<TemplateBindingImpl>	binding(new TemplateBindingImpl);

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

	std::shared_ptr<TemplateBindingImpl>	binding(new TemplateBindingImpl);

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

	std::shared_ptr<TemplateSignatureImpl>	templateSignature(std::make_shared<TemplateSignatureImpl>());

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
  TreeParserVisitor * treeParser)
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

	op->setOwner(parentClass);
	op->setClassKW(parentClass);
	parentClass->addOwnedOperation(op);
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
				std::stringstream	valueStream;

				buildExpression(parentClass, valueStream, defaultValue, treeParser);
				p->setDefaultKW(valueStream.str());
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

	initializeInteraction(interaction, lifeline);

	return interaction;
}

void ownInteractionOccurrence(std::shared_ptr<UML::Interactions::Interaction> interaction,
  std::shared_ptr<UML::Interactions::OccurrenceSpecification> occurrence,
  std::shared_ptr<UML::Interactions::Lifeline> lifeline)
{
	// The finish remains last in the ordered fragment collection. This does not
	// splice the occurrence into the separately maintained GeneralOrdering chain.
	auto finish = getBehaviorSpecification(interaction)->getFinish();
	interaction->removeFragment(finish);
	interaction->addFragment(occurrence);
	interaction->addFragment(finish);
	occurrence->setEnclosingInteraction(interaction);
	occurrence->setCoveredRedefined(lifeline);
	lifeline->addCoveredBy(occurrence);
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
	std::shared_ptr<GeneralOrderingImpl>	order(new GeneralOrderingImpl);

	beSpec->setBehavior(interaction);
	beSpec->setEnclosingInteraction(interaction);
	interaction->addFragment(beSpec);
	interaction->addFragment(start);
	interaction->addFragment(finish);
	start->setEnclosingInteraction(interaction);
	finish->setEnclosingInteraction(interaction);
	beSpec->addCovered(lifeline);

	interaction->addLifeline(lifeline);
	interaction->addCovered(lifeline);
	lifeline->setInteraction(interaction);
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
	interaction->addGeneralOrdering(order);
	order->setOwner(interaction);
	order->setBefore(start);
	order->setAfter(finish);
	start->addToBefore(order);
	finish->addToAfter(order);
}

void initializeOperand(std::shared_ptr<UML::Interactions::CombinedFragment> cf,
  std::shared_ptr<UML::Interactions::InteractionOperand> operand,
  std::shared_ptr<InteractionImpl> interaction,
  std::shared_ptr<InteractionImpl> interactionBody,
  std::shared_ptr<UML::Interactions::Interaction> fragment)
{
	cf->addOperand(operand);
	operand->setEnclosingInteraction(interaction);
	operand->addFragment(interactionBody);
	interactionBody->setEnclosingInteraction(interaction);
	operand->addCovered(fragment->getLifeline()[0]);	// So far there's always exactly 1.
	fragment->getLifeline()[0]->addCoveredBy(operand);	// So far there's always exactly 1.
}

void appendFragment(std::shared_ptr<UML::Interactions::Interaction> compoundStmt,
  std::shared_ptr<UML::Interactions::Interaction> newStmt,
  std::shared_ptr<UML::Interactions::CombinedFragment> cf)
{
	//
	// Insert newStmt into compoundStmt's order.
	//
	// compoundStmt-(A)->newStmt
	//             -(D)->existingOrder-(B)->messageOccurrenceSpecification/after-(C)->existingOrder/toAfter
	//             -(E)->newOrder-(F)->messageOccurrenceSpecification/before-(H)->message-(I)->newStmt-(J)->cf
	//                                                                      -(G)->newOrder/toBefore
	//                           -(K)->existingFinish/after-(L)->newOrder/toAfter
	// newStmt-(M)->compoundStmt's lifeline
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

	message->setMessageSort(UML::Interactions::SYNCHCALL);
	message->setMessageKind(UML::Interactions::COMPLETE);

	compoundStmt->addFragment(newStmt);				// (A)
	newStmt->setEnclosingInteraction(compoundStmt);
	ownInteractionOccurrence(compoundStmt, messageOccurrenceSpecification, compoundStmt->getLifeline()[0]);
	newOrder->setOwner(compoundStmt);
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
	message->setInteraction(newStmt);				// (I)
	newStmt->addMessage(message);
	newStmt->addFragment(cf);					// (J)
	cf->setEnclosingInteraction(newStmt);				// (J)

	std::shared_ptr<UML::Interactions::Lifeline>	newLifeline(new UML::Interactions::Lifeline);

	initializeInteraction(newStmt, newLifeline);

	for (std::shared_ptr<UML::Interactions::Lifeline> otherLifeline : compoundStmt->getLifeline())
	{
		newStmt->addLifeline(otherLifeline);			// (M)
		newStmt->addCovered(otherLifeline);			// (M)
		otherLifeline->addCoveredBy(newStmt);			// (M)
	}

#if (0)	// This part goes in the InteractionOperands' Interactions.
	//
	// Move this to the SwitchCase for inside of the InteractionOperand.
	//
	std::shared_ptr<UML::Interactions::BehaviorExecutionSpecification>
								beSpec(new UML::Interactions::BehaviorExecutionSpecification);
	std::shared_ptr<UML::Interactions::GeneralOrdering>	order(new UML::Interactions::GeneralOrdering);
	std::shared_ptr<UML::Interactions::ExecutionOccurrenceSpecification>
								start(new UML::Interactions::ExecutionOccurrenceSpecification);
	std::shared_ptr<UML::Interactions::ExecutionOccurrenceSpecification>
								finish(new UML::Interactions::ExecutionOccurrenceSpecification);

	//
	// newStmt->beSpec->(start, finish)
	//                ->order
	//                ->lifeline
	//        ->compoundStmt's lifeline
	// (start, finish)->compoundStms's lifeline->original function's interaction
	//
	newStmt->setLifeline(compoundStmt->getLifeline());
	newStmt->getLifeline()->addCoveredBy(beSpec);
	beSpec->setBehavior(newStmt);
	beSpec->setEnclosingInteraction(newStmt);
	newStmt->addFragment(beSpec);

	start->setExecution(beSpec);
	finish->setExecution(beSpec);
	start->setCoveredRedefined(compoundStmt->getLifeline());
	finish->setCoveredRedefined(compoundStmt->getLifeline());
	beSpec->setStart(start);
	beSpec->setFinish(finish);
	beSpec->addGeneralOrdering(order);
	order->setBefore(start);
	order->setAfter(finish);
	start->addToAfter(order);
	finish->addToBefore(order);
#endif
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
