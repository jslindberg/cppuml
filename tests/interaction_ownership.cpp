// Copyright (C) 2026 Jon S. Lindberg
// SPDX-License-Identifier: LGPL-3.0-or-later

#include "TreeParser.h"
#include "TreeParserOperation.h"
#include "TreeParserStatement.h"
#include "UMLImplementations.h"

#include <BehaviorExecutionSpecification.h>
#include <CombinedFragment.h>
#include <DestructionOccurrenceSpecification.h>
#include <Lifeline.h>
#include <MessageOccurrenceSpecification.h>
#include <clang/Tooling/Tooling.h>

#include <algorithm>
#include <cstdlib>
#include <iostream>

using namespace UML::Interactions;
using namespace TreeParserOperation;

void require(bool condition, const char *message)
{
	if (!condition)
	{
		std::cerr << message << '\n';
		std::exit(EXIT_FAILURE);
	}
}

template<class Collection, class Value>
bool contains(const Collection &collection, const Value &value)
{
	return std::find(collection.begin(), collection.end(), value) != collection.end();
}

void checkOccurrence(std::shared_ptr<Interaction> interaction,
  std::shared_ptr<OccurrenceSpecification> occurrence)
{
	require(contains(interaction->getFragment(), occurrence), "Missing occurrence fragment");
	require(contains(interaction->getOwnedMember(), occurrence), "Missing occurrence owned member");
	require(contains(interaction->getOwnedElement(), occurrence), "Missing occurrence owned element");
	require(occurrence->getEnclosingInteraction() == interaction, "Wrong enclosing Interaction");
	require(occurrence->getNamespaceKW() == interaction, "Wrong occurrence namespace");
	require(occurrence->getOwner() == interaction, "Wrong occurrence owner");
	auto lifeline = occurrence->getCoveredRedefined();
	require(lifeline && contains(lifeline->getCoveredBy(), occurrence), "Missing coverage inverse");
}

void checkInteraction(std::shared_ptr<Interaction> interaction)
{
	auto execution = getBehaviorSpecification(interaction);
	checkOccurrence(interaction, execution->getStart());
	checkOccurrence(interaction, execution->getFinish());
	require(interaction->getFragment().back() == execution->getFinish(), "Finish must remain last");
	for (auto fragment : interaction->getFragment())
		if (auto occurrence = std::dynamic_pointer_cast<OccurrenceSpecification>(fragment))
			checkOccurrence(interaction, occurrence);
	for (auto ordering : interaction->getGeneralOrdering())
	{
		require(ordering->getOwner() == interaction, "Missing ordering owner");
		require(contains(interaction->getOwnedElement(), ordering), "Missing owned ordering");
		require(contains(ordering->getBefore()->getToBefore(), ordering), "Broken before inverse");
		require(contains(ordering->getAfter()->getToAfter(), ordering), "Broken after inverse");
	}
	for (auto message : interaction->getMessage())
	{
		require(message->getInteraction() == interaction, "Wrong message Interaction");
		require(message->getOwner() == interaction, "Wrong message owner");
		require(contains(interaction->getOwnedMember(), message), "Missing owned message");
	}
}

class FindDelete : public clang::RecursiveASTVisitor<FindDelete>
{
public:
	clang::CXXDeleteExpr *expression = nullptr;
	bool VisitCXXDeleteExpr(clang::CXXDeleteExpr *node) { expression = node; return true; }
};

void checkExecutionTree(std::shared_ptr<Interaction> interaction,
  std::shared_ptr<Interaction> root, std::shared_ptr<Lifeline> lifeline)
{
	checkInteraction(interaction);
	require(getExecutionLifeline(interaction) == lifeline, "Nested execution uses a different lifeline");
	require(lifeline->getInteraction() == root && lifeline->getOwner() == root &&
	  lifeline->getNamespaceKW() == root, "Execution lifeline was reparented");
	if (interaction == root)
	{
		require(root->getLifeline().size() == 1 && root->getLifeline()[0] == lifeline,
		  "Operation must own exactly one execution lifeline");
		require(contains(root->getOwnedMember(), lifeline) && contains(root->getOwnedElement(), lifeline),
		  "Missing owned execution lifeline");
	}
	else
		require(interaction->getLifeline().empty() && !contains(interaction->getOwnedElement(), lifeline),
		  "Nested execution claims lifeline ownership");
	auto checkCoverage = [&](std::shared_ptr<InteractionFragment> fragment)
	{
		require(fragment->getCovered().size() == 1 && fragment->getCovered()[0] == lifeline,
		  "Wrong execution coverage");
		require(contains(lifeline->getCoveredBy(), fragment), "Missing execution coverage inverse");
	};
	checkCoverage(interaction);
	auto execution = getBehaviorSpecification(interaction);
	checkCoverage(execution);
	checkCoverage(execution->getStart());
	checkCoverage(execution->getFinish());
	for (auto order : interaction->getGeneralOrdering())
	{
		checkCoverage(order->getBefore());
		checkCoverage(order->getAfter());
	}
	for (auto fragment : interaction->getFragment())
	{
		if (auto nested = std::dynamic_pointer_cast<Interaction>(fragment))
			checkExecutionTree(nested, root, lifeline);
		if (auto combined = std::dynamic_pointer_cast<CombinedFragment>(fragment))
		{
			checkCoverage(combined);
			for (auto operand : combined->getOperand())
			{
				checkCoverage(operand);
				for (auto body : operand->getFragment())
					if (auto nested = std::dynamic_pointer_cast<Interaction>(body))
						checkExecutionTree(nested, root, lifeline);
			}
		}
	}
}

void checkOperand(std::shared_ptr<CombinedFragment> combined,
  std::shared_ptr<InteractionOperand> operand, std::shared_ptr<Interaction> body)
{
	require(contains(combined->getOperand(), operand), "Missing operand membership");
	require(contains(combined->getOwnedElement(), operand), "Missing owned operand");
	require(operand->getOwner() == combined, "Operand owner must be CombinedFragment");
	require(!operand->getEnclosingInteraction(), "Operand incorrectly enclosed by Interaction");
	require(!operand->getEnclosingOperand(), "Operand incorrectly enclosed by another operand");
	require(!operand->getNamespaceKW(), "Operand has incorrect namespace");
	require(contains(operand->getFragment(), body), "Missing operand body fragment");
	require(contains(operand->getOwnedMember(), body), "Missing owned body member");
	require(contains(operand->getOwnedElement(), body), "Missing owned body element");
	require(body->getOwner() == operand, "Body owner must be operand");
	require(body->getNamespaceKW() == operand, "Body namespace must be operand");
	require(body->getEnclosingOperand() == operand, "Missing enclosing operand");
	require(!body->getEnclosingInteraction(), "Body incorrectly enclosed directly by Interaction");
	auto outer = combined->getEnclosingInteraction();
	require(!contains(outer->getOwnedElement(), operand), "Outer Interaction directly owns operand");
	require(!contains(outer->getOwnedElement(), body), "Outer Interaction directly owns operand body");
	checkInteraction(body);
}

void checkOperandTree(std::shared_ptr<Interaction> outer)
{
	auto block = std::make_shared<InteractionImpl>();
	auto combined = std::make_shared<CombinedFragment>();
	appendFragment(outer, block, combined);
	auto first = std::make_shared<InteractionOperandImpl>();
	auto firstBody = std::make_shared<InteractionImpl>();
	initializeOperand(combined, first, firstBody, outer);
	initializeInteraction(firstBody, getExecutionLifeline(block));
	auto second = std::make_shared<InteractionOperandImpl>();
	auto secondBody = std::make_shared<InteractionImpl>();
	initializeOperand(combined, second, secondBody, outer);
	initializeInteraction(secondBody, getExecutionLifeline(block));

	auto nestedBlock = std::make_shared<InteractionImpl>();
	auto nestedCombined = std::make_shared<CombinedFragment>();
	appendFragment(firstBody, nestedBlock, nestedCombined);
	auto nestedOperand = std::make_shared<InteractionOperandImpl>();
	auto nestedBody = std::make_shared<InteractionImpl>();
	initializeOperand(nestedCombined, nestedOperand, nestedBody, firstBody);
	initializeInteraction(nestedBody, getExecutionLifeline(nestedBlock));

	// Check after constructing siblings and descendants: neither may reparent a body.
	checkOperand(combined, first, firstBody);
	checkOperand(combined, second, secondBody);
	checkOperand(nestedCombined, nestedOperand, nestedBody);
	require(combined->getOperand().size() == 2 && combined->getOperand()[0] == first &&
	  combined->getOperand()[1] == second, "Sibling operand order changed");
	require(nestedBlock->getEnclosingInteraction() == firstBody, "Nested block container changed");
	require(contains(firstBody->getFragment(), nestedBlock), "Nested block traversal link lost");
	require(contains(first->getCovered(), getExecutionLifeline(outer)), "Operand coverage changed");
	require(contains(getExecutionLifeline(outer)->getCoveredBy(), first), "Operand coverage inverse lost");
	checkInteraction(block);
	checkInteraction(nestedBlock);
}

int main()
{
	auto ast = clang::tooling::buildASTFromCode("struct Target {}; void test(Target *p) { delete p; }");
	require(bool(ast), "Cannot build test AST");
	FindDelete findDelete;
	findDelete.TraverseDecl(ast->getASTContext().getTranslationUnitDecl());
	require(findDelete.expression != nullptr, "Missing delete expression");
	auto location = ast->getASTContext().getFullLoc(findDelete.expression->getBeginLoc());
	TreeParserVisitor parser;
	parser.setContext(&ast->getASTContext());

	auto owningClass = std::make_shared<ClassImpl>();
	auto function = std::make_shared<OperationImpl>();
	auto interaction = buildFunctionFoundation(owningClass, function);
	auto lifeline = getExecutionLifeline(interaction);
	checkInteraction(interaction);
	auto execution = getBehaviorSpecification(interaction);
	auto initialOrder = interaction->getGeneralOrdering()[0];
	require(initialOrder->getAfter() == execution->getFinish(), "Invalid empty chain");

	auto endpoint = std::make_shared<Interaction>();
	auto receiverLifeline = std::make_shared<Lifeline>();
	endpoint->addLifeline(receiverLifeline);
	receiverLifeline->setInteraction(endpoint);
	auto operation = std::make_shared<OperationImpl>();
	auto call = TreeParserStatement::appendFunctionCall(interaction, operation, receiverLifeline, location, SYNCHCALL);
	auto send = std::dynamic_pointer_cast<OccurrenceSpecification>(call->getSendEvent());
	auto receive = std::dynamic_pointer_cast<OccurrenceSpecification>(call->getReceiveEvent());
	require(initialOrder->getAfter() == send, "Call not in original chain");
	require(receive->getCoveredRedefined() == receiverLifeline, "Receiver lifeline changed");
	require(receiverLifeline->getInteraction() == endpoint, "Endpoint lookup changed");
	require(receive->getToBefore().empty() && receive->getToAfter().empty(), "Receiver added to chain");

	auto nested = std::make_shared<Interaction>();
	auto combined = std::make_shared<CombinedFragment>();
	appendFragment(interaction, nested, combined);
	auto blockOccurrence = send->getToBefore()[0]->getAfter();
	auto blockMessage = std::dynamic_pointer_cast<MessageOccurrenceSpecification>(blockOccurrence)->getMessage();
	require(blockMessage->getInteraction() == nested, "Block dispatch link changed");
	require(!blockMessage->getReceiveEvent(), "Synthetic block gained receive event");
	require(contains(nested->getMessage(), blockMessage), "Missing nested Message membership");
	require(nested->getEnclosingInteraction() == interaction, "Missing nested container");
	require(contains(nested->getFragment(), combined), "CombinedFragment link changed");
	checkInteraction(nested);

	TreeParserStatement::buildCXXDeleteExpr(nullptr, nullptr, interaction, findDelete.expression, &parser);
	auto deletion = blockOccurrence->getToBefore()[0]->getAfter();
	require(bool(std::dynamic_pointer_cast<DestructionOccurrenceSpecification>(deletion)), "Missing deletion in chain");
	require(deletion->getToBefore()[0]->getAfter() == execution->getFinish(), "Broken final chain link");
	require(interaction->getGeneralOrdering().size() == 4, "Unexpected ordering count");
	require(interaction->getMessage().size() == 2, "Unexpected outer Message count");
	checkInteraction(interaction);

	for (auto sort : {CREATEMESSAGE, REPLY})
		TreeParserStatement::appendFunctionCall(interaction, operation, receiverLifeline, location, sort);
	checkInteraction(interaction);
	checkOperandTree(interaction);
	checkInteraction(interaction);
	// General blocks and empty nested bodies use the same participant as ordinary operands.
	auto generalBody = TreeParserStatement::buildBlockStatement(SEQ, interaction, "try");
	TreeParserStatement::buildBlockStatement(ALT, generalBody, "catch");
	TreeParserStatement::appendFunctionCall(generalBody, operation, receiverLifeline, location, SYNCHCALL);
	TreeParserStatement::buildCXXDeleteExpr(nullptr, nullptr, generalBody, findDelete.expression, &parser);
	checkExecutionTree(interaction, interaction, lifeline);

	auto otherFunction = std::make_shared<OperationImpl>();
	auto otherInteraction = buildFunctionFoundation(owningClass, otherFunction);
	auto otherExecutionLifeline = getExecutionLifeline(otherInteraction);
	require(otherExecutionLifeline != lifeline, "Separate operations share execution lifeline ownership");
	auto otherCall = TreeParserStatement::appendFunctionCall(otherInteraction, operation, receiverLifeline, location, SYNCHCALL);
	auto otherReceive = std::dynamic_pointer_cast<MessageOccurrenceSpecification>(otherCall->getReceiveEvent());
	require(otherReceive->getCoveredRedefined() == receive->getCoveredRedefined(), "Dummy endpoint sharing changed");
	require(receiverLifeline->getInteraction() == endpoint && receiverLifeline->getOwner() == endpoint &&
	  receiverLifeline->getNamespaceKW() == endpoint, "Dummy endpoint ownership changed");
	require(endpoint->getLifeline().size() == 1 && endpoint->getLifeline()[0] == receiverLifeline,
	  "Dummy endpoint lost its owned lifeline");
	require(!contains(interaction->getOwnedElement(), receiverLifeline) &&
	  !contains(otherInteraction->getOwnedElement(), receiverLifeline), "Caller owns dummy receiver lifeline");
	checkExecutionTree(otherInteraction, otherInteraction, otherExecutionLifeline);
	checkExecutionTree(interaction, interaction, lifeline);
	std::cout << "Interaction ownership and traversal checks passed\n";
}
