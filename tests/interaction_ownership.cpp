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

	auto interaction = std::make_shared<Interaction>();
	auto lifeline = std::make_shared<Lifeline>();
	initializeInteraction(interaction, lifeline);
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
	std::cout << "Interaction ownership and traversal checks passed\n";
}
