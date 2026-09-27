// Copyright (C) 2026 Jon S. Lindberg
// SPDX-License-Identifier: LGPL-3.0-or-later

#include "TreeParser.h"
#include "TreeParserOperation.h"
#include "TreeParserStatement.h"
#include "UMLImplementations.h"

#include <BehaviorExecutionSpecification.h>
#include <CombinedFragment.h>
#include <DestructionOccurrenceSpecification.h>
#include <ExecutionOccurrenceSpecification.h>
#include <InteractionConstraint.h>
#include <Lifeline.h>
#include <MessageOccurrenceSpecification.h>
#include <clang/Tooling/Tooling.h>

#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <set>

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

void checkCoverage(std::shared_ptr<InteractionFragment> fragment, std::shared_ptr<Lifeline> lifeline)
{
	require(fragment->getCovered().size() == 1 && fragment->getCovered()[0] == lifeline,
	  "Wrong fragment coverage");
	require(contains(lifeline->getCoveredBy(), fragment), "Missing coverage inverse");
}

struct Counts
{
	std::set<const Message *> sends;
	std::set<const Message *> receives;
	unsigned executions = 0;
	unsigned boundaries = 0;
	unsigned combined = 0;
};

void checkScope(std::shared_ptr<InteractionFragment> scope, std::shared_ptr<Interaction> root, Counts &counts)
{
	auto interaction = std::dynamic_pointer_cast<Interaction>(scope);
	auto operand = std::dynamic_pointer_cast<InteractionOperand>(scope);
	require(bool(interaction) != bool(operand), "Invalid statement scope");
	require(!interaction || interaction == root, "Nested wrapper Interaction remains");
	require(getOwningInteraction(scope) == root, "Wrong owning operation");
	auto lifeline = getExecutionLifeline(scope);
	require(lifeline == root->getLifeline()[0], "Nested scope has a different execution lifeline");
	checkCoverage(scope, lifeline);
	require(scope->getGeneralOrdering().empty(), "GeneralOrdering remains");
	auto owner = std::dynamic_pointer_cast<UML::CommonStructure::Namespace>(scope);
	const auto &fragments = interaction ? interaction->getFragment() : operand->getFragment();
	for (auto fragment : fragments)
	{
		require(fragment->getOwner() == owner && fragment->getNamespaceKW() == owner,
		  "Fragment owner or namespace mismatch");
		require(contains(owner->getOwnedMember(), fragment) && contains(owner->getOwnedElement(), fragment),
		  "Missing owned fragment");
		require(fragment->getEnclosingInteraction() == interaction && fragment->getEnclosingOperand() == operand,
		  "Wrong enclosing scope");
		require(fragment->getGeneralOrdering().empty(), "Fragment has GeneralOrdering");
		require(!std::dynamic_pointer_cast<Interaction>(fragment), "Body Interaction remains");
		if (auto execution = std::dynamic_pointer_cast<BehaviorExecutionSpecification>(fragment))
		{
			++counts.executions;
			require(interaction == root && execution->getBehavior() == root, "Extra block execution");
			checkCoverage(execution, lifeline);
		}
		if (auto occurrence = std::dynamic_pointer_cast<OccurrenceSpecification>(fragment))
		{
			require(occurrence->getToBefore().empty() && occurrence->getToAfter().empty(), "Ordering links remain");
			checkCoverage(occurrence, occurrence->getCoveredRedefined());
			if (auto boundary = std::dynamic_pointer_cast<ExecutionOccurrenceSpecification>(occurrence))
			{
				++counts.boundaries;
				require(interaction == root && boundary->getExecution() == getBehaviorSpecification(root),
				  "Boundary lost execution association");
			}
			if (auto event = std::dynamic_pointer_cast<MessageOccurrenceSpecification>(occurrence))
			{
				auto message = event->getMessage();
				require(message && contains(root->getMessage(), message), "Missing owning Message membership");
				if (message->getSendEvent() == event)
				{
					require(counts.sends.insert(message.get()).second, "Duplicate send occurrence");
					checkCoverage(event, lifeline);
				}
				else
				{
					require(message->getReceiveEvent() == event, "Unexpected Message end");
					require(counts.receives.insert(message.get()).second, "Duplicate receive occurrence");
				}
			}
		}
		if (auto combined = std::dynamic_pointer_cast<CombinedFragment>(fragment))
		{
			++counts.combined;
			checkCoverage(combined, lifeline);
			for (auto child : combined->getOperand())
			{
				require(child->getOwner() == combined && contains(combined->getOwnedElement(), child),
				  "Wrong operand owner");
				require(!child->getNamespaceKW() && !child->getEnclosingInteraction() && !child->getEnclosingOperand(),
				  "Operand has spurious container references");
				checkScope(child, root, counts);
			}
		}
	}
}

Counts checkOperation(std::shared_ptr<Interaction> root)
{
	require(root->getLifeline().size() == 1, "Operation must own one execution lifeline");
	auto lifeline = root->getLifeline()[0];
	require(lifeline->getInteraction() == root && lifeline->getOwner() == root && lifeline->getNamespaceKW() == root,
	  "Execution lifeline was reparented");
	require(contains(root->getOwnedElement(), lifeline), "Missing owned lifeline");
	auto execution = getBehaviorSpecification(root);
	require(root->getFragment().front() == execution->getStart() && root->getFragment().back() == execution->getFinish(),
	  "Execution boundaries do not enclose the fragment list");
	Counts counts;
	checkScope(root, root, counts);
	require(counts.executions == 1 && counts.boundaries == 2, "Wrong number of execution specifications");
	require(counts.sends.size() == root->getMessage().size() && counts.sends == counts.receives,
	  "Missing Message endpoints or synthetic block Message");
	for (auto message : root->getMessage())
	{
		require(message->getInteraction() == root && message->getOwner() == root && message->getNamespaceKW() == root,
		  "Message is not owned by the operation");
		require(contains(root->getOwnedMember(), message) && contains(root->getOwnedElement(), message),
		  "Missing owned Message");
	}
	return counts;
}

class FindStatements : public clang::RecursiveASTVisitor<FindStatements>
{
public:
	clang::CXXDeleteExpr *deletion = nullptr;
	clang::FunctionDecl *function = nullptr;
	bool VisitCXXDeleteExpr(clang::CXXDeleteExpr *node) { deletion = node; return true; }
	bool VisitFunctionDecl(clang::FunctionDecl *node)
	{
		if (node->getNameAsString() == "exercise") function = node;
		return true;
	}
};

int main()
{
	const std::string source = R"cpp(
struct Target { void ping(); bool condition(); };
void exercise(Target *p) {
  p->ping();
  if (p->condition()) { p->ping(); while (false) { p->ping(); } } else {}
  for (int i = 0; i < 2; ++i) { p->ping(); }
  do { p->ping(); } while (false);
  int values[2] = {};
  for (auto value : values) { p->ping(); }
  switch (1) { case 1: p->ping(); break; default: break; }
  try { p->ping(); } catch (...) { p->ping(); }
  delete p;
}
)cpp";
	UMLConfig factoryConfig;
	TreeParserVisitor factoryParser(factoryConfig);
	TreeParserActionFactory factory(factoryParser);
	require(clang::tooling::runToolOnCode(factory.create(), source), "Factory analysis failed");
	require(factoryParser.getContext() == nullptr, "Factory retained AST context");
	auto ast = clang::tooling::buildASTFromCode(source);
	require(bool(ast), "Cannot build test AST");
	FindStatements find;
	find.TraverseDecl(ast->getASTContext().getTranslationUnitDecl());
	require(find.deletion && find.function, "Missing test AST nodes");
	auto location = ast->getASTContext().getFullLoc(find.deletion->getBeginLoc());
	UMLConfig configuration;
	TreeParserVisitor parser(configuration);
	parser.setContext(&ast->getASTContext());
	parser.setPreprocessor(&ast->getPreprocessor());
	parser.setDiagnosticsEngine(&ast->getDiagnostics());

	auto owningClass = std::make_shared<ClassImpl>();
	owningClass->setName("Test");
	auto function = std::make_shared<OperationImpl>();
	auto root = buildFunctionFoundation(owningClass, function);
	checkOperation(root); // Empty operation.
	auto endpoint = parser.findDummyClass(nullptr, "Target")->interaction;
	auto receiver = endpoint->getLifeline()[0];
	auto operation = std::make_shared<OperationImpl>();
	operation->setName("ping");
	auto call = TreeParserStatement::appendFunctionCall(configuration, root, operation, receiver, location, SYNCHCALL);
	auto combined = std::make_shared<CombinedFragment>();
	combined->setInteractionOperator(ALT);
	appendFragment(root, combined);
	auto first = std::make_shared<InteractionOperandImpl>();
	auto second = std::make_shared<InteractionOperandImpl>();
	initializeOperand(combined, first);
	initializeOperand(combined, second); // Empty alternative requires no synthetic events.
	auto nestedCall = TreeParserStatement::appendFunctionCall(configuration, first, operation, receiver, location, SYNCHCALL);
	auto loopBody = TreeParserStatement::buildBlockStatement(LOOP, first, "repeat");
	TreeParserStatement::buildCXXDeleteExpr(nullptr, nullptr, loopBody, find.deletion, &parser);
	auto generalBody = TreeParserStatement::buildBlockStatement(SEQ, root, "try");
	TreeParserStatement::buildBlockStatement(ALT, generalBody, "catch");
	auto finalCall = TreeParserStatement::appendFunctionCall(configuration, root, operation, receiver, location, REPLY);
	const auto &fragments = root->getFragment();
	require(fragments.size() == 9 && fragments[2] == std::dynamic_pointer_cast<MessageOccurrenceSpecification>(call->getSendEvent()) && fragments[3] == std::dynamic_pointer_cast<MessageOccurrenceSpecification>(call->getReceiveEvent()) &&
	  fragments[4] == combined && fragments[7] == std::dynamic_pointer_cast<MessageOccurrenceSpecification>(finalCall->getReceiveEvent()), "Wrong ordered operation fragments");
	require(first->getFragment().size() == 3 && first->getFragment()[0] == std::dynamic_pointer_cast<MessageOccurrenceSpecification>(nestedCall->getSendEvent()) &&
	  first->getFragment()[1] == std::dynamic_pointer_cast<MessageOccurrenceSpecification>(nestedCall->getReceiveEvent()) &&
	  std::dynamic_pointer_cast<CombinedFragment>(first->getFragment()[2]), "Wrong operand statement order");
	require(second->getFragment().empty(), "Empty operand gained artificial fragments");
	auto counts = checkOperation(root);
	require(counts.combined == 4 && counts.sends.size() == 4, "Unexpected synthetic nodes");

	auto otherFunction = std::make_shared<OperationImpl>();
	auto otherRoot = buildFunctionFoundation(owningClass, otherFunction);
	TreeParserStatement::appendFunctionCall(configuration, otherRoot, operation, receiver, location, CREATEMESSAGE);
	checkOperation(otherRoot);
	require(getExecutionLifeline(root) != getExecutionLifeline(otherRoot), "Operation lifelines merged");
	require(receiver->getInteraction() == endpoint && receiver->getOwner() == endpoint &&
	  receiver->getNamespaceKW() == endpoint, "Dummy receiver reparented");
	require(!contains(root->getOwnedElement(), receiver) && !contains(otherRoot->getOwnedElement(), receiver),
	  "Caller owns dummy receiver");

	// Exercise the actual AST builders, not just construction helpers.
	auto parsedFunction = std::make_shared<OperationImpl>();
	auto parsed = buildFunctionFoundation(owningClass, parsedFunction);
	TreeParserStatement::buildStatement(owningClass, parsedFunction, parsed, find.function->getBody(), &parser);
	auto parsedCounts = checkOperation(parsed);
	// The existing try builder visits its body only; catch expansion is separate work.
	require(parsedCounts.combined == 7, "AST control-flow builders lost or added blocks");
	for (auto message : parsed->getMessage())
		require(message->getSignature()->getName() != "condition", "Guard expansion changed existing behavior");
	std::cout << "Ordered fragments, ownership, and dummy endpoint checks passed\n";
}
