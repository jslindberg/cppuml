// Copyright (C) 2026 Jon S. Lindberg
// SPDX-License-Identifier: LGPL-3.0-or-later
#include "UMLConfig.h"
#include "TreeParser.h"
#include "UMLImplementations.h"
#include "PlantUMLExporter.h"
#include "PlantUMLHelpers.h"
#include <clang/Tooling/Tooling.h>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <cstdlib>

static void require(bool value, const char * message)
{
	if (!value) { std::cerr << message << '\n'; std::exit(EXIT_FAILURE); }
}

static void parse(TreeParserVisitor & visitor, const std::string & source, const std::string & filename)
{
	TreeParserActionFactory factory(visitor);
	require(clang::tooling::runToolOnCodeWithArgs(factory.create(), source,
	  {"-std=c++17", "-fparse-all-comments"}, filename), "Analysis failed");
	require(visitor.getContext() == nullptr, "AST context survived translation unit");
	require(visitor.recordOrdinals().assignedOrdinalByDecl.empty() &&
	  visitor.recordOrdinals().nextOrdinalByContext.empty(), "Ordinal cache survived translation unit");
}

static auto findClass(TreeParserVisitor & visitor, const std::string & name)
{
	std::shared_ptr<UML::StructuredClassifiers::Class> found;
	for (auto c : visitor.getClasses()) if (c->getName() == name) found = c;
	require(bool(found), "Class missing");
	return found;
}

int main()
{
	UMLConfig first, second;
	first.setScale("0.5");
	first.setUtilityPseudoclass("Helpers");
	first.addIgnoredMacro("IGNORE_ME");
	first.addTargetClass("Sample");
	first.setOperationNames(true);
	first.setQualifyExprCallees(true);
	require(second.getScale() == 1.0f && second.getUtilityPseudoclass() == "UtilityFunctions" &&
	  second.beginIgnoredMacros() == second.endIgnoredMacros() && !second.isQualifyExprCallees(), "Settings interfere");
	TreeParserVisitor a(first);
	parse(a, "// <>-> draw comments\nstruct Sample { void ping(); };\n", "same.cpp");
	auto original = findClass(a, "Sample");
	require(!first.getLocation(original).filename.empty(), "Location not recorded");
	require(first.getLocalFlags(original).contains(ConfigFlags::DRAW_COMMENTS), "Local directive missing");
	require(first.analysisContext()->comments.empty() && first.analysisContext()->rawComments.empty(),
	  "Comment caches outlived translation unit");

	UMLConfig copied(first);
	require(copied.getScale() == .5f && copied.getUtilityPseudoclass() == "Helpers" &&
	  *copied.beginIgnoredMacros() == "IGNORE_ME" && *copied.beginTargetClasses() == "Sample" &&
	  copied.isOperationNames(nullptr, {}) && copied.isQualifyExprCallees(), "Copy lost options");
	require(copied.analysisContext() != first.analysisContext() && copied.analysisContext()->locations.empty() &&
	  copied.analysisContext()->localFlags.empty(), "Copy retained metadata");
	second = first;
	require(second.getScale() == .5f && second.analysisContext()->locations.empty(), "Assignment retained metadata");
	second.setScale("0.75");
	TreeParserVisitor b(second);
	parse(b, "struct Sample { void pong(); };\n", "same.cpp");
	auto later = findClass(b, "Sample");
	require(second.getLocalFlags(later).empty() && second.getLocation(original).filename.empty() &&
	  first.getLocation(later).filename.empty(), "Sequential analyses share metadata");
	require(later->getOwnedComment().size() == 1, "Old header comment leaked into next analysis");

	// Reusing a visitor across separate ASTs preserves semantic identity, not declaration pointers or FileIDs.
	parse(a, "// <>-> draw comments\nstruct Sample { void ping(); };\n// <>-> public only\nstruct Other {};\n", "other.cpp");
	require(findClass(a, "Sample") == original && original->getOwnedOperation().size() == 1,
	  "Cross-translation-unit identity or operation deduplication failed");
	require(!first.getLocation(findClass(a, "Other")).filename.empty(), "Second translation unit not parsed");
	require(first.getLocalFlags(findClass(a, "Other")).contains(ConfigFlags::PUBLIC_ONLY),
	  "Reused Clang FileID suppressed second translation-unit directives");

	const auto directory = std::filesystem::temp_directory_path() /
	  ("cppuml-config-" + std::to_string(reinterpret_cast<std::uintptr_t>(&first)));
	std::filesystem::create_directory(directory);
	const auto output = directory / "diagram.puml";
	std::unique_ptr<PlantUMLExporter> exporter;
	{
		UMLConfig temporary(first, first.analysisContext());
		temporary.addClassDiagram(output.string(), {"Sample"});
		exporter = std::make_unique<PlantUMLExporter>(temporary, a.getNamespaces(), a.getClasses());
		temporary.setScale("0.9");
	}
	const auto locations = first.analysisContext()->locations.size();
	const auto flags = first.analysisContext()->localFlags.size();
	exporter->writeUML();
	std::ifstream stream(output);
	std::string text((std::istreambuf_iterator<char>(stream)), {});
	require(text.find("scale 0.500000") != std::string::npos, "Exporter did not retain settings snapshot");
	require(second.getScale() == .75f && first.analysisContext()->locations.size() == locations &&
	  first.analysisContext()->localFlags.size() == flags, "Export mutated configuration metadata");
	second.addClassDiagram(output.string(), {"Sample"});
	PlantUMLExporter laterExporter(second, b.getNamespaces(), b.getClasses());
	laterExporter.writeUML();
	std::ifstream laterStream(output);
	std::string laterText((std::istreambuf_iterator<char>(laterStream)), {});
	require(laterText.find("scale 0.750000") != std::string::npos &&
	  laterText.find("scale 0.500000") == std::string::npos, "Export contaminated later scale");
	std::filesystem::remove_all(directory);

	// Metadata owns references deliberately; replacing/destroying it releases those references.
	std::weak_ptr<ClassImpl> weakElement;
	std::weak_ptr<UMLAnalysisContext> weakContext;
	{
		UMLConfig settings;
		auto element = std::make_shared<ClassImpl>();
		weakElement = element;
		weakContext = settings.analysisContext();
		settings.analysisContext()->locations[element] = {"obsolete.cpp", 1, 1, 1, 2};
		element.reset();
		require(!weakElement.expired(), "Metadata reference not retained");
		settings = copied;
		require(weakContext.expired() && weakElement.expired(), "Obsolete metadata retained semantic object");
	}
	std::weak_ptr<UMLAnalysisContext> retainedContext;
	{
		UMLConfig transient;
		retainedContext = transient.analysisContext();
		exporter = std::make_unique<PlantUMLExporter>(transient,
		  std::vector<std::shared_ptr<UML::CommonStructure::Namespace>>{},
		  std::vector<std::shared_ptr<UML::StructuredClassifiers::Class>>{});
	}
	require(!retainedContext.expired(), "Exporter lost analysis context");
	exporter->writeUML();
	exporter.reset();
	require(retainedContext.expired(), "Exporter leaked analysis context");
	std::cout << "Configuration, analysis, translation-unit, and export ownership checks passed\n";
}
