// Copyright (C) 2026 Jon S. Lindberg
// SPDX-License-Identifier: LGPL-3.0-or-later

#include "PlantUMLSequenceLetter.h"
#include "TreeParserOperation.h"
#include "TreeParserStatement.h"
#include "UMLExporter.h"
#include "UMLImplementations.h"

#include <CombinedFragment.h>
#include <InteractionConstraint.h>
#include <Lifeline.h>
#include <clang/Basic/SourceLocation.h>
#include <clang/Tooling/Tooling.h>

#include <cstdlib>
#include <iostream>
#include <sstream>

static void require(bool condition, const char *message)
{
	if (!condition)
	{
		std::cerr << message << '\n';
		std::exit(EXIT_FAILURE);
	}
}

static size_t count(const std::string &text, const std::string &needle)
{
	size_t result = 0;
	for (size_t pos = 0; (pos = text.find(needle, pos)) != std::string::npos; pos += needle.size())
		++result;
	return result;
}

int main()
{
	auto ast = clang::tooling::buildASTFromCode("void run();");
	require(bool(ast), "Cannot build location fixture");
	auto &sourceManager = ast->getSourceManager();
	const auto location = ast->getASTContext().getFullLoc(
	  sourceManager.getLocForStartOfFile(sourceManager.getMainFileID()));
	for (bool skipSTD : {false, true})
	{
		UMLConfig config;
		config.setSkipSTDObjects(skipSTD);
		auto caller = std::make_shared<ClassImpl>();
		caller->setName("Caller");
		auto run = std::make_shared<OperationImpl>();
		run->setName("run");
		caller->addOwnedOperation(run);
		run->setClassKW(caller);
		auto body = TreeParserOperation::buildFunctionFoundation(caller, run);

		// Endpoints exist in the interaction, but have no modeled Class in the export context.
		for (const std::string name : {"external::Receiver", "std::Receiver", "factory()::Receiver"})
		{
			auto endpoint = std::make_shared<UML::Interactions::Interaction>();
			endpoint->setName(name);
			auto lifeline = std::make_shared<UML::Interactions::Lifeline>();
			endpoint->addLifeline(lifeline);
			lifeline->setInteraction(endpoint);
			for (const std::string operation : {"first", "second"})
			{
				auto op = std::make_shared<OperationImpl>();
				op->setName(operation);
				TreeParserStatement::appendFunctionCall(config, body, op, lifeline,
				  location, UML::Interactions::SYNCHCALL);
			}
		}

		UMLExportContext context{config, {}, {caller}};
		LetterSpec spec{LetterKind::Sequence, "-", {"Caller"}, {"Caller::run"}};
		PlantUMLSequenceLetter letter(context, spec);
		std::ostringstream output;
		auto previous = std::cout.rdbuf(output.rdbuf());
		letter.writeUML();
		std::cout.rdbuf(previous);
		const auto text = output.str();
		require(count(text, "participant \"external::Receiver\" as external_Receiver") == 1,
		  "Unresolved receiver must have one participant declaration");
		require(count(text, "Caller -> external_Receiver : ") == 2,
		  "Repeated unresolved calls must reuse the participant alias");
		require(count(text, "Caller <-- external_Receiver : ") == 2,
		  "Unresolved returns must reuse the participant alias");
		require(count(text, "participant \"std::Receiver\" as std_Receiver") == (skipSTD ? 0 : 1),
		  "Standard receiver filtering changed");
		require(count(text, "Caller -> std_Receiver : ") == (skipSTD ? 0 : 2),
		  "Standard receiver message filtering changed");
		require(count(text, "participant \"factory()::Receiver\" as factory___Receiver\n") == 1 &&
		  count(text, "Caller -> factory___Receiver : ") == 2,
		  "Unresolved receiver aliases must sanitize punctuation in declarations and messages");
	}

	// A modeled message can name an operation owner absent from context.classes.
	UMLConfig config;
	auto caller = std::make_shared<ClassImpl>();
	caller->setName("Caller");
	auto run = std::make_shared<OperationImpl>();
	run->setName("run");
	caller->addOwnedOperation(run);
	run->setClassKW(caller);
	auto body = TreeParserOperation::buildFunctionFoundation(caller, run);
	auto hidden = std::make_shared<ClassImpl>();
	hidden->setName("Hidden");
	auto work = std::make_shared<OperationImpl>();
	work->setName("work");
	hidden->addOwnedOperation(work);
	work->setClassKW(hidden);
	auto endpoint = std::make_shared<UML::Interactions::Interaction>();
	endpoint->setName("Hidden");
	auto lifeline = std::make_shared<UML::Interactions::Lifeline>();
	endpoint->addLifeline(lifeline);
	lifeline->setInteraction(endpoint);

	auto alternatives = std::make_shared<UML::Interactions::CombinedFragment>();
	alternatives->setInteractionOperator(UML::Interactions::ALT);
	TreeParserOperation::appendFragment(body, alternatives);

	auto operand = std::make_shared<InteractionOperandImpl>();
	TreeParserOperation::initializeOperand(alternatives, operand);
	auto guard = std::make_shared<UML::Interactions::InteractionConstraint>();
	guard->setSpecification(std::make_shared<LiteralStringImpl>("virtual call in Hidden"));
	guard->addConstrainedElement(operand);
	operand->setGuard(guard);

	TreeParserStatement::appendFunctionCall(config, operand, work, lifeline, location, UML::Interactions::SYNCHCALL);
	TreeParserStatement::appendFunctionCall(config, body, work, lifeline, location, UML::Interactions::SYNCHCALL);

	UMLExportContext context{config, {}, {caller}};
	LetterSpec spec{LetterKind::Sequence, "-", {"Caller"}, {"Caller::run"}};
	std::ostringstream output;
	auto previous = std::cout.rdbuf(output.rdbuf());
	PlantUMLSequenceLetter(context, spec).writeUML();
	std::cout.rdbuf(previous);
	const auto text = output.str();
	require(text.contains("alt virtual call in Hidden\n"), "The modeled operand was not rendered");
	require(count(text, "participant \"Hidden\" as Hidden\n") == 1 &&
	  count(text, "Caller -> Hidden : work\n") == 2,
	  "Virtual owners outside the context must have stable names and aliases on subsequent calls");
}
