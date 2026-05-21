// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 
// Program:  PlantUML-Generation Plugin
// File:     Sequence diagram output letter definitions
// Date:     19 April 2026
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

#include "PlantUMLSequenceLetter.h"

#include "NameIdentity.h"
#include "OperationIdentity.h"
#include "PlantUMLHelpers.h"
#include "UMLConfig.h"
#include "UMLExporter.h"
#include "UtilityFunctions.h"

#include <Behavior.h>
#include <BehaviorExecutionSpecification.h>
#include <Class.h>
#include <CombinedFragment.h>
#include <Comment.h>
#include <CommonStructureEnumerations.h>
#include <ExecutionOccurrenceSpecification.h>
#include <Generalization.h>
#include <GeneralOrdering.h>
#include <Interaction.h>
#include <InteractionConstraint.h>
#include <InteractionOperand.h>
#include <Lifeline.h>
#include <Message.h>
#include <MessageOccurrenceSpecification.h>
#include <OccurrenceSpecification.h>
#include <Operation.h>
#include <Substitution.h>
#include <ValueSpecification.h>

#include <llvm/Support/Debug.h>			// for LLVM_DEBUG
#include <llvm/Support/raw_ostream.h>		// for raw_ostream, dbgs

#include <cassert>
#include <fstream>
#include <iostream>
#include <utility>

#define DEBUG_TYPE "UMLExporter"

namespace
{
static void writeOutput(const std::string & filename, const std::stringstream & umlString)
{
	if (filename == "-")
	{
		std::cout << umlString.str();
		return;
	}

	std::ofstream outFile(filename);

	if (outFile.is_open() && outFile.good())
	{
		outFile << umlString.str();

		if (outFile.bad())
			llvm::errs() << "Error encountered writing output to " << filename << ".\n";
	}
	else
		llvm::errs() << "Unable to open " << filename << " for writing.\n";
}

static bool isVirtualPointerDispatchMessage(const std::shared_ptr<UML::Interactions::Message> & message)
{
	for (const std::shared_ptr<UML::CommonStructure::Comment> & comment : message->getOwnedComment())
		if (comment->getBody().starts_with(VIRTUAL_POINTER_CALL_COMMENT_START))
			return true;

	return false;
}

static bool operationsMatch(const std::shared_ptr<const UML::Classification::Operation> & lhs,
  const std::shared_ptr<const UML::Classification::Operation> & rhs)
{
	return lhs && rhs && buildOperationSignatureKey(*lhs) == buildOperationSignatureKey(*rhs);
}

static bool classDerivesFrom(const std::shared_ptr<const UML::StructuredClassifiers::Class> & candidate,
  const std::shared_ptr<const UML::StructuredClassifiers::Class> & baseClass,
  std::set<const UML::StructuredClassifiers::Class *> & visited)
{
	if (!candidate || !baseClass || !visited.insert(candidate.get()).second)
		return false;

	for (const std::shared_ptr<const UML::Classification::Generalization> & generalization : candidate->getGeneralization())
		if (const std::shared_ptr<const UML::StructuredClassifiers::Class> parentClass =
		  std::dynamic_pointer_cast<const UML::StructuredClassifiers::Class>(generalization->getGeneral()))
			if (parentClass == baseClass || classDerivesFrom(parentClass, baseClass, visited))
				return true;

	return false;
}

static std::shared_ptr<const UML::Classification::Operation> resolveVirtualDispatchOperation(
  const std::shared_ptr<const UML::StructuredClassifiers::Class> & candidate,
  const std::shared_ptr<const UML::Classification::Operation> & prototype,
  std::set<const UML::StructuredClassifiers::Class *> & visited)
{
	if (!candidate || !prototype || !visited.insert(candidate.get()).second)
		return std::shared_ptr<const UML::Classification::Operation>();

	for (const std::shared_ptr<const UML::Classification::Operation> & candidateOp : candidate->getOwnedOperation())
		if (operationsMatch(candidateOp, prototype))
			return candidateOp;

	for (const std::shared_ptr<const UML::Classification::Generalization> & generalization : candidate->getGeneralization())
		if (const std::shared_ptr<const UML::StructuredClassifiers::Class> parentClass =
		  std::dynamic_pointer_cast<const UML::StructuredClassifiers::Class>(generalization->getGeneral()))
			if (const std::shared_ptr<const UML::Classification::Operation> resolvedOp =
			  resolveVirtualDispatchOperation(parentClass, prototype, visited))
				return resolvedOp;

	return std::shared_ptr<const UML::Classification::Operation>();
}

static std::vector<std::pair<std::shared_ptr<const UML::StructuredClassifiers::Class>,
  std::shared_ptr<const UML::Classification::Operation>>> collectVirtualDispatchTargets(
  const std::shared_ptr<const UML::StructuredClassifiers::Class> & baseClass,
  const std::shared_ptr<const UML::Classification::Operation> & prototype,
  const std::vector<std::shared_ptr<UML::StructuredClassifiers::Class>> & classes)
{
	std::vector<std::pair<std::shared_ptr<const UML::StructuredClassifiers::Class>,
	  std::shared_ptr<const UML::Classification::Operation>>> targets;
	std::set<const UML::Classification::Operation *> uniqueOperations;

	auto appendTarget =
	  [& targets, & uniqueOperations, & prototype]
	  (const std::shared_ptr<const UML::StructuredClassifiers::Class> & candidate)
	  {
		std::set<const UML::StructuredClassifiers::Class *> visited;
		std::shared_ptr<const UML::Classification::Operation> resolvedOp
		  (resolveVirtualDispatchOperation(candidate, prototype, visited));

		if (!resolvedOp || !uniqueOperations.insert(resolvedOp.get()).second)
			return;

		std::shared_ptr<const UML::StructuredClassifiers::Class> receiverClass
		  (std::dynamic_pointer_cast<const UML::StructuredClassifiers::Class>(resolvedOp->getClassKW()));

		targets.emplace_back(receiverClass ? receiverClass : candidate, resolvedOp);
	  };

	appendTarget(baseClass);

	for (const std::shared_ptr<UML::StructuredClassifiers::Class> & candidate : classes)
	{
		if (candidate == baseClass)
			continue;

		std::set<const UML::StructuredClassifiers::Class *> visited;

		if (classDerivesFrom(candidate, baseClass, visited))
			appendTarget(candidate);
	}

	return targets;
}
}

PlantUMLSequenceLetter::PlantUMLSequenceLetter(const UMLExportContext & context,
  const LetterSpec & spec) :
	m_context(context),
	m_spec(spec)
{
	for (const std::shared_ptr<UML::StructuredClassifiers::Class> & c : m_context.classes)
	{
		if (!c)
			continue;

		std::string qualifiedName(buildQualifiedName(c));
		m_qualifiedNamesByClass[c.get()] = qualifiedName;
		m_aliasesByClass[c.get()] = buildAlias(c);
		m_classesByQualifiedName[qualifiedName] = c;
	}
}

void PlantUMLSequenceLetter::writeUML(void) const
{
	std::stringstream umlString;

	umlString << PlantUMLHelpers::openDiagram();

	if (UMLConfig().isEnableAutonumber())
		umlString << "\nautonumber\n\n";

	std::set<std::shared_ptr<const UML::StructuredClassifiers::Class>> classesToDraw;
	SequenceDiagram diagram(m_context.config);

	for (const std::shared_ptr<const UML::StructuredClassifiers::Class> c : m_context.classes)
	{
		if (!c)
			continue;

		if (m_context.config.isDrawNamedElement(c, m_spec.selectedClasses, m_context.config.getLocalFlags(c)))
			classesToDraw.insert(c);
	}

	for (const std::shared_ptr<const UML::StructuredClassifiers::Class> c : m_context.classes)
	{
		if (!c || classesToDraw.contains(c))
			continue;

		if (c->getName() != UTILITY_CLASS_LABEL && c->getName() != OPERATOR_CLASS_LABEL)
			continue;

		const std::set<ConfigFlags> & localFlags(m_context.config.getLocalFlags(c));

		for (const std::shared_ptr<const UML::Classification::Operation> op : c->getOwnedOperation())
			if (m_context.config.isDrawFunction(op, m_spec.selectedFunctions, localFlags))
			{
				classesToDraw.insert(c);
				break;
			}
	}

	std::stringstream mainOutClasses;

	for (const std::shared_ptr<const UML::StructuredClassifiers::Class> c : classesToDraw)
	{
		std::string className(m_qualifiedNamesByClass.at(c.get()));
		std::string classAlias(m_aliasesByClass.at(c.get()));
		bool anyFunctionsDrawn(false);

		diagram.initialClass = c;
		fixReceiverName(className);

		for (const std::shared_ptr<const UML::Classification::Operation> op : c->getOwnedOperation())
		{
			const std::set<ConfigFlags> & localFlags(m_context.config.getLocalFlags(c));

			if (m_context.config.isDrawFunction(op, m_spec.selectedFunctions, localFlags))
			{
				if (!op->getMethod().empty())
				{
					anyFunctionsDrawn = true;
					diagram.trackClass(c, className, classAlias);
					drawFunction(diagram, m_context.classes, className, classAlias, "", op->getName(), op, true);
				}
			}
		}

		if (anyFunctionsDrawn)
		{
			diagram.trackClass(c, className, classAlias);

			std::stringstream nameStream;
			nameStream << (UMLConfig().isSimpleSequenceObjects() ? c->getName() : className);

			if (UMLConfig().isSequenceObjectTemplates())
			{
				std::string templateString(PlantUMLHelpers::getTemplateBindingString(c));

				if (templateString.empty())
					templateString = PlantUMLHelpers::getTemplateString(c);

				nameStream << templateString;
			}

			std::stringstream typedefs;
			std::string separator;

			if (!c->getSubstitution().empty())
				for (std::shared_ptr<UML::Classification::Substitution> substitution = c->getSubstitution()[0];
				  substitution;
				  substitution = substitution->getContract()->getSubstitution().empty() ?
				    std::shared_ptr<UML::Classification::Substitution>() :
				    substitution->getContract()->getSubstitution()[0])
				{
					typedefs << separator << substitution->getContract()->getName();
					separator = "\n";
				}

			drawSequenceClass(mainOutClasses, nameStream.str(), classAlias, typedefs.str());
		}
	}

	umlString <<
	  "\n" <<
	  mainOutClasses.str() <<
	  "\n" <<
	  diagram.outClasses.str() <<
	  "\n' ---- Messages ==================================\n" <<
	  diagram.outMessages.str() <<
	  "\n" <<
	  PlantUMLHelpers::closeDiagram();

	writeOutput(m_spec.filename, umlString);
}

void PlantUMLSequenceLetter::fixReceiverName(std::string & name) const
{
	if (name.empty() || name[0] != '<')
		return;

	if (name == UTILITY_CLASS_LABEL)
		name = UMLConfig().getUtilityPseudoclass();

	if (name == OPERATOR_CLASS_LABEL)
		name = UMLConfig().getOperatorPseudoclass();
}

void PlantUMLSequenceLetter::drawSequenceClass(std::stringstream & outClasses, const std::string & name,
  const std::string & alias, const std::string & typedefs) const
{
	outClasses << "participant \"" << name << "\" as " << alias << "\n";

	if (!typedefs.empty())
		outClasses << "note over " << alias << "\nTypedefs:\n" << typedefs << "\nend note\n";
}

bool PlantUMLSequenceLetter::isSequenceClassDrawn(const std::string & name,
  const SequenceDiagram & diagram) const
{
	return diagram.drawnClassAliases.contains(name);
}

std::tuple<std::shared_ptr<const UML::StructuredClassifiers::Class>, bool>
  PlantUMLSequenceLetter::findActualReceiver(const std::string & receiverName,
  const SequenceDiagram & diagram) const
{
	if (auto drawn = diagram.drawnClassesByQualifiedName.find(receiverName);
	  drawn != diagram.drawnClassesByQualifiedName.end())
		return std::make_tuple(drawn->second, false);

	if (auto found = m_classesByQualifiedName.find(receiverName); found != m_classesByQualifiedName.end())
		return std::make_tuple(found->second, true);

	return std::make_tuple(std::shared_ptr<const UML::StructuredClassifiers::Class>(), false);
}

const std::string PlantUMLSequenceLetter::buildAliasFromName(const std::string & name) const
{
	std::stringstream alias;
	bool firstColon(true);

	for (auto c : name)
		if (c == ':')
		{
			if (firstColon)
				alias << '_';

			firstColon = !firstColon;
		}
		else
			alias << c;

	return alias.str();
}

bool PlantUMLSequenceLetter::drawFunction(SequenceDiagram & diagram,
  const std::vector<std::shared_ptr<UML::StructuredClassifiers::Class>> & classes,
  const std::string & className,
  const std::string & classAlias,
  const std::string & returnAlias,
  const std::string & returnOp,
  const std::shared_ptr<const UML::Classification::Operation> op,
  bool isFirst) const
{
	bool explicitReturn(false);

	if (op->getMethod().empty())
		return explicitReturn;

	std::shared_ptr<UML::Interactions::Interaction> interaction
	  (std::dynamic_pointer_cast<UML::Interactions::Interaction>(op->getMethod()[0]));

	if (!interaction)
		return explicitReturn;

	std::shared_ptr<UML::Interactions::BehaviorExecutionSpecification> beSpec;

	for (std::shared_ptr<UML::Interactions::InteractionFragment> fragment : interaction->getFragment())
	{
		beSpec = std::dynamic_pointer_cast<UML::Interactions::BehaviorExecutionSpecification>(fragment);
		if (beSpec)
			break;
	}

	if (!beSpec)
		return explicitReturn;

	diagram.recursionStack.emplace_back(buildQualifiedFunctionIdentifier(className, op));

	std::shared_ptr<UML::Interactions::OccurrenceSpecification> start(beSpec->getStart());
	std::shared_ptr<UML::Interactions::OccurrenceSpecification> finish(beSpec->getFinish());

	if (isFirst && start->getToBefore()[0]->getAfter() != finish)
	{
		diagram.outMessages << "== " << buildQualifiedFunctionIdentifier(className, op) << " ==\n";
		diagram.outMessages << "[-> " << classAlias << " : " << op->getName() << "\n";
	}

	addGotoComments(interaction->getOwnedComment(), classAlias, diagram.outMessages);
	explicitReturn |= extractStatements(diagram, classAlias, returnAlias, returnOp, start, finish);

	if (isFirst && !explicitReturn && start->getToBefore()[0]->getAfter() != finish)
		diagram.outMessages << "[<-- " << classAlias << " : " << op->getName() << "\n";

	diagram.recursionStack.pop_back();
	return explicitReturn;
}

bool PlantUMLSequenceLetter::extractStatements(SequenceDiagram & diagram,
  const std::string & classAlias,
  const std::string & returnAlias,
  const std::string & returnOp,
  std::shared_ptr<UML::Interactions::OccurrenceSpecification> start,
  std::shared_ptr<UML::Interactions::OccurrenceSpecification> finish) const
{
	bool explicitReturn(false);

	for (std::shared_ptr<UML::Interactions::OccurrenceSpecification> occurrence = start->getToBefore()[0]->getAfter();
	  occurrence != finish;
	  occurrence = occurrence->getToBefore()[0]->getAfter())
	{
		std::shared_ptr<UML::Interactions::MessageOccurrenceSpecification> messageOccurrence
		  (std::dynamic_pointer_cast<UML::Interactions::MessageOccurrenceSpecification>(occurrence));

		if (messageOccurrence)
		{
			std::shared_ptr<UML::Interactions::Message> message(messageOccurrence->getMessage());
			std::shared_ptr<UML::Interactions::MessageOccurrenceSpecification> event
			  (std::dynamic_pointer_cast<UML::Interactions::MessageOccurrenceSpecification>(message->getReceiveEvent()));

			if (event)
			{
				if (message->getMessageSort() == UML::Interactions::REPLY)
				{
					if (returnAlias.empty())
						diagram.outMessages << " [<-- " << classAlias << " : " << returnOp << "\n";
					else
						diagram.outMessages << returnAlias << " <-- " << classAlias << " : " << returnOp << "\n";

					const std::set<ConfigFlags> & localFlags(diagram.config.getLocalFlags(diagram.initialClass));

					addSequenceComments(message->getOwnedComment(),
					  diagram.config.isDrawComments(diagram.initialClass, localFlags) &&
					    diagram.config.isDrawCallLocationComments(diagram.initialClass, localFlags),
					  "",
					  diagram.outMessages);

					explicitReturn = true;
				}
				else
					extractFunction(diagram, event, message, classAlias);
			}
			else
				explicitReturn |= extractBlock(diagram, message, classAlias, returnAlias, returnOp);
		}
	}

	return explicitReturn;
}

bool PlantUMLSequenceLetter::extractBlock(SequenceDiagram & diagram,
  std::shared_ptr<UML::Interactions::Message> message,
  const std::string & classAlias,
  const std::string & returnAlias,
  const std::string & returnOp) const
{
	bool explicitReturn(false);
	std::shared_ptr<UML::Interactions::Interaction> tmpStmt(message->getInteraction());

	for (std::shared_ptr<UML::Interactions::InteractionFragment> fragment : tmpStmt->getFragment())
		if (std::shared_ptr<UML::Interactions::CombinedFragment> cf =
		  std::dynamic_pointer_cast<UML::Interactions::CombinedFragment>(fragment))
		{
			std::string groupType;

			switch (cf->getInteractionOperator())
			{
			case UML::Interactions::ALT:
				groupType = "alt";
				break;
			case UML::Interactions::LOOP:
				groupType = "loop";
				break;
			case UML::Interactions::SEQ:
			default:
				groupType = "group";
				break;
			}

			for (std::shared_ptr<UML::Interactions::InteractionOperand> operand : cf->getOperand())
			{
				const std::set<ConfigFlags> & localFlags(diagram.config.getLocalFlags(diagram.initialClass));

				addSequenceComments(operand->getOwnedComment(),
				  diagram.config.isDrawComments(diagram.initialClass, localFlags) &&
				    diagram.config.isDrawBlockLocationComments(diagram.initialClass, localFlags),
				  classAlias,
				  diagram.outMessages);

				if (operand->getGuard() && operand->getGuard()->getSpecification())
					diagram.outMessages << groupType << " " <<
					  flattenPlantUMLLineText(operand->getGuard()->getSpecification()->stringValue()) << "\n";
				else
					diagram.outMessages << groupType << "\n";

				for (const std::shared_ptr<UML::Interactions::InteractionFragment> fragment : operand->getFragment())
					if (const std::shared_ptr<UML::Interactions::Interaction> block =
					  std::dynamic_pointer_cast<UML::Interactions::Interaction>(fragment))
					{
						std::shared_ptr<UML::Interactions::BehaviorExecutionSpecification> beSpec;

						for (std::shared_ptr<UML::Interactions::InteractionFragment> innerFragment : block->getFragment())
						{
							beSpec = std::dynamic_pointer_cast<UML::Interactions::BehaviorExecutionSpecification>(innerFragment);
							if (beSpec)
								break;
						}

						if (!beSpec)
							continue;

						std::shared_ptr<UML::Interactions::OccurrenceSpecification> start(beSpec->getStart());
						std::shared_ptr<UML::Interactions::OccurrenceSpecification> finish(beSpec->getFinish());

						addGotoComments(fragment->getOwnedComment(), classAlias, diagram.outMessages);
						explicitReturn |= extractStatements(diagram, classAlias, returnAlias, returnOp, start, finish);
					}

				if (cf->getInteractionOperator() == UML::Interactions::ALT)
					groupType = "else";
				else
					diagram.outMessages << "end\n";
			}

			if (cf->getInteractionOperator() == UML::Interactions::ALT)
				diagram.outMessages << "end\n";
		}

	return explicitReturn;
}

void PlantUMLSequenceLetter::extractFunction(SequenceDiagram & diagram,
  std::shared_ptr<UML::Interactions::MessageOccurrenceSpecification> event,
  std::shared_ptr<UML::Interactions::Message> message,
  const std::string & classAlias) const
{
	std::shared_ptr<UML::Interactions::Lifeline> lifeline(event->getCoveredRedefined());
	std::shared_ptr<UML::Interactions::Interaction> dummyReceiverClass(lifeline->getInteraction());
	std::string actualReceiverName(dummyReceiverClass->getName());
	std::shared_ptr<const UML::StructuredClassifiers::Class> actualReceiver;
	bool isNew(false);

	std::tie(actualReceiver, isNew) = findActualReceiver(dummyReceiverClass->getName(), diagram);
	fixReceiverName(actualReceiverName);

	if (diagram.config.isSkipSTDObjects() && actualReceiverName.starts_with("std::"))
		return;

	std::string actualReceiverAlias(actualReceiver ?
	  m_aliasesByClass.at(actualReceiver.get()) :
	  buildAliasFromName(actualReceiverName));
	std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>> allTypeNames;
	std::shared_ptr<const UML::Classification::Operation> op
	  (std::dynamic_pointer_cast<UML::Classification::Operation>(message->getSignature()));

	const std::set<ConfigFlags> & localFlags(diagram.config.getLocalFlags(diagram.initialClass));
	std::set<ConfigFlags> funcLocalFlags;
	std::set<ConfigFlags> classLocalFlags;

	assert(op && "Message found containing something other than an operation.");

	if (actualReceiver)
	{
		for (const std::shared_ptr<const UML::Classification::Operation> subOp : actualReceiver->getOwnedOperation())
			if (subOp->getName() == op->getName())
			{
				op = subOp;
				break;
			}

		funcLocalFlags = diagram.config.getLocalFlags(op);
		classLocalFlags = diagram.config.getLocalFlags(actualReceiver);
	}

	auto drawResolvedCall =
	  [&, this]
	  (const std::shared_ptr<const UML::StructuredClassifiers::Class> & resolvedReceiver,
	  const std::string & resolvedReceiverName,
	  const std::string & resolvedReceiverAlias,
	  const std::shared_ptr<const UML::Classification::Operation> & resolvedOp,
	  bool emitComments)
	  {
		std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>> allTypeNames;
		const std::set<ConfigFlags> & funcLocalFlags(diagram.config.getLocalFlags(resolvedOp));
		const std::set<ConfigFlags> & classLocalFlags(diagram.config.getLocalFlags(resolvedReceiver));

		if (diagram.config.isNoDrawFunction(resolvedOp, funcLocalFlags) ||
		  diagram.config.isNoDrawFunction(resolvedReceiver, classLocalFlags))
			return;

		if (!diagram.config.isNoDrawCreate() &&
		  message->getMessageSort() == UML::Interactions::CREATEMESSAGE &&
		  classAlias != resolvedReceiverAlias)
			diagram.outMessages << "create " << resolvedReceiverAlias << "\n";

		diagram.outMessages << classAlias << " -> " << resolvedReceiverAlias <<
		  " : " <<
		  PlantUMLHelpers::buildOperationSignature(resolvedOp, allTypeNames, false, false,
		  diagram.config.isOperationTemplates(diagram.initialClass, localFlags),
		  diagram.config.isOperationParameters(diagram.initialClass, localFlags),
		  diagram.config.isOperationNames(diagram.initialClass, localFlags),
		  diagram.config.isOperationQualifyParameters(diagram.initialClass, localFlags), false) << "\n";

		if (emitComments)
			addSequenceComments(message->getOwnedComment(),
			  diagram.config.isDrawComments(diagram.initialClass, localFlags) &&
			    diagram.config.isDrawCallLocationComments(diagram.initialClass, localFlags),
			  "",
			  diagram.outMessages);

		bool explicitReturn(false);

		if (diagram.descent <= diagram.config.getMaxDescent() &&
		  !diagram.config.isNoDescendFunction(resolvedOp, funcLocalFlags) &&
		  !diagram.config.isNoDescendFunction(resolvedReceiver, localFlags))
		{
			std::string fullName(buildQualifiedFunctionIdentifier(resolvedReceiverName, resolvedOp));

			if (!ifStackContains(diagram.recursionStack, fullName))
			{
				++diagram.descent;
				explicitReturn = drawFunction(diagram, m_context.classes, resolvedReceiverName, resolvedReceiverAlias,
				  classAlias, message->getSignature()->getName(), resolvedOp, false);
				--diagram.descent;
			}
		}

		if (!explicitReturn)
			diagram.outMessages << classAlias << " <-- " << resolvedReceiverAlias << " : " <<
			  message->getSignature()->getName() << "\n";

		if (!diagram.config.isNoDrawCreate() && message->getMessageSort() == UML::Interactions::DELETEMESSAGE)
			diagram.outMessages << "destroy " << resolvedReceiverAlias << "\n";

		std::string fixedReceiverAlias(resolvedReceiverAlias);
		fixReceiverName(fixedReceiverAlias);

		if (!isSequenceClassDrawn(fixedReceiverAlias, diagram))
		{
			diagram.trackClass(resolvedReceiver, resolvedReceiverName, fixedReceiverAlias);

			std::stringstream nameStream;
			nameStream << (UMLConfig().isSimpleSequenceObjects() ? resolvedReceiver->getName() : resolvedReceiverName);

			if (UMLConfig().isSequenceObjectTemplates())
			{
				std::string templateString(PlantUMLHelpers::getTemplateBindingString(resolvedReceiver));

				if (templateString.empty())
					templateString = PlantUMLHelpers::getTemplateString(resolvedReceiver);

				nameStream << templateString;
			}

			std::stringstream typedefs;
			std::string separator;

			if (!resolvedReceiver->getSubstitution().empty())
				for (std::shared_ptr<UML::Classification::Substitution> substitution = resolvedReceiver->getSubstitution()[0];
				  substitution;
				  substitution = substitution->getContract()->getSubstitution().empty() ?
				    std::shared_ptr<UML::Classification::Substitution>() :
				    substitution->getContract()->getSubstitution()[0])
				{
					typedefs << separator << substitution->getContract()->getName();
					separator = "\n";
				}

			drawSequenceClass(diagram.outClasses, nameStream.str(), fixedReceiverAlias, typedefs.str());
		}
	  };

	if (actualReceiver && isVirtualPointerDispatchMessage(message))
	{
		const auto dispatchTargets(collectVirtualDispatchTargets(actualReceiver, op, m_context.classes));
		bool firstTarget(true);
		std::string groupType("alt");

		for (const auto & [resolvedReceiver, resolvedOp] : dispatchTargets)
		{
			diagram.outMessages << groupType << " virtual call in " << m_qualifiedNamesByClass.at(resolvedReceiver.get()) << "\n";
			drawResolvedCall(resolvedReceiver, m_qualifiedNamesByClass.at(resolvedReceiver.get()),
			  m_aliasesByClass.at(resolvedReceiver.get()),
			  resolvedOp, std::exchange(firstTarget, false));
			groupType = "else";
		}

		if (!dispatchTargets.empty())
		{
			diagram.outMessages << "end\n";
			return;
		}
	}

	if (!diagram.config.isNoDrawFunction(op, funcLocalFlags) &&
	  ((actualReceiver && !diagram.config.isNoDrawFunction(actualReceiver, classLocalFlags)) ||
	    (!actualReceiver && !diagram.config.isNoDrawFunction(actualReceiverName))))
	{
		if (!diagram.config.isNoDrawCreate() &&
		  message->getMessageSort() == UML::Interactions::CREATEMESSAGE &&
		  classAlias != actualReceiverAlias)
			diagram.outMessages << "create " << actualReceiverAlias << "\n";

		diagram.outMessages << classAlias << " -> " << actualReceiverAlias <<
		  " : " <<
		  PlantUMLHelpers::buildOperationSignature(op, allTypeNames, false, false,
		  diagram.config.isOperationTemplates(diagram.initialClass, localFlags),
		  diagram.config.isOperationParameters(diagram.initialClass, localFlags),
		  diagram.config.isOperationNames(diagram.initialClass, localFlags),
		  diagram.config.isOperationQualifyParameters(diagram.initialClass, localFlags), false) << "\n";

		addSequenceComments(message->getOwnedComment(),
		  diagram.config.isDrawComments(diagram.initialClass, localFlags) &&
		    diagram.config.isDrawCallLocationComments(diagram.initialClass, localFlags),
		  "",
		  diagram.outMessages);

		bool explicitReturn(false);

		if (actualReceiver &&
		  diagram.descent <= diagram.config.getMaxDescent() &&
		  !diagram.config.isNoDescendFunction(op, funcLocalFlags) &&
		  !diagram.config.isNoDescendFunction(actualReceiver, localFlags))
			for (const std::shared_ptr<const UML::Classification::Operation> subOp : actualReceiver->getOwnedOperation())
			{
				std::string fullName(buildQualifiedFunctionIdentifier(actualReceiverName, subOp));

				if (subOp->getName() == message->getSignature()->getName() &&
				  !ifStackContains(diagram.recursionStack, fullName))
				{
					++diagram.descent;
					explicitReturn = drawFunction(diagram, m_context.classes, actualReceiverName, actualReceiverAlias,
					  classAlias, message->getSignature()->getName(), subOp, false);
					--diagram.descent;
					break;
				}
			}

		if (!explicitReturn)
			diagram.outMessages << classAlias << " <-- " << actualReceiverAlias << " : " <<
			  message->getSignature()->getName() << "\n";

		if (!diagram.config.isNoDrawCreate() && message->getMessageSort() == UML::Interactions::DELETEMESSAGE)
			diagram.outMessages << "destroy " << actualReceiverAlias << "\n";

		if (actualReceiver)
		{
			fixReceiverName(actualReceiverAlias);

			if (isNew && !isSequenceClassDrawn(actualReceiverAlias, diagram))
			{
				std::stringstream nameStream;
				nameStream << (UMLConfig().isSimpleSequenceObjects() ? actualReceiver->getName() : actualReceiverName);

				if (UMLConfig().isSequenceObjectTemplates())
				{
					std::string templateString(PlantUMLHelpers::getTemplateBindingString(actualReceiver));

					if (templateString.empty())
						templateString = PlantUMLHelpers::getTemplateString(actualReceiver);

					nameStream << templateString;
				}

				diagram.trackClass(actualReceiver, actualReceiverName, actualReceiverAlias);

				std::stringstream typedefs;
				std::string separator;

				if (!actualReceiver->getSubstitution().empty())
					for (std::shared_ptr<UML::Classification::Substitution> substitution = actualReceiver->getSubstitution()[0];
					  substitution;
					  substitution = substitution->getContract()->getSubstitution().empty() ?
					    std::shared_ptr<UML::Classification::Substitution>() :
					    substitution->getContract()->getSubstitution()[0])
					{
						typedefs << separator << substitution->getContract()->getName();
						separator = "\n";
					}

				drawSequenceClass(diagram.outClasses, nameStream.str(), actualReceiverAlias, typedefs.str());
			}
		}
		else
		{
			fixReceiverName(actualReceiverAlias);

			if (!isSequenceClassDrawn(actualReceiverAlias, diagram))
			{
				drawSequenceClass(diagram.outClasses, actualReceiverName, actualReceiverAlias, "");
				std::shared_ptr<UML::StructuredClassifiers::Class> dummyClass(new UML::StructuredClassifiers::Class);
				dummyClass->setName(actualReceiverName);
				diagram.trackClass(dummyClass, actualReceiverName, actualReceiverAlias);
			}
		}
	}
}

std::string PlantUMLSequenceLetter::buildQualifiedFunctionIdentifier(const std::string & className,
  const std::shared_ptr<const UML::Classification::Operation> op) const
{
	if (op->getName().contains("::"))
		return op->getName();

	return className + "::" + op->getName();
}

bool PlantUMLSequenceLetter::ifStackContains(const std::vector<std::string> & recursionStack,
  const std::string & name) const
{
	for (const std::string & candidate : recursionStack)
		if (candidate == name)
			return true;

	return false;
}

void PlantUMLSequenceLetter::addSequenceComments
  (const std::vector<std::shared_ptr<UML::CommonStructure::Comment>> & comments,
  bool drawLocationComments,
  const std::string classAlias,
  std::stringstream & outMessages) const
{
	for (const std::shared_ptr<const UML::CommonStructure::Comment> comment : comments)
		if (drawLocationComments && comment->getBody().starts_with(COMMENT_START))
		{
			if (classAlias.empty())
				outMessages << "note right\n" << sanitizePlantUMLNoteBody(comment->getBody()) << "\nend note\n";
			else
				outMessages << "note over " << classAlias << "\n" << sanitizePlantUMLNoteBody(comment->getBody()) <<
				  "\nend note\n";
		}
}

void PlantUMLSequenceLetter::addGotoComments
  (const std::vector<std::shared_ptr<UML::CommonStructure::Comment>> & comments,
  const std::string classAlias,
  std::stringstream & outMessages) const
{
	for (const std::shared_ptr<const UML::CommonStructure::Comment> comment : comments)
		if (!comment->getBody().starts_with("Goto:  "))
			outMessages << "note over " << classAlias << "\n" << sanitizePlantUMLNoteBody(comment->getBody()) <<
			  "\nend note\n";
}
