// Copyright (C) 2026 Jon S. Lindberg
// SPDX-License-Identifier: LGPL-3.0-or-later

#include "PlantUMLSequenceLetter.h"
#include "TreeParserOperation.h"
#include "TreeParserStatement.h"
#include "UMLExporter.h"
#include "UMLImplementations.h"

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
		for (const std::string name : {"external::Receiver", "std::Receiver"})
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
	}
}
