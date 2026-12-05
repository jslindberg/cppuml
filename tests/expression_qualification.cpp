// Copyright (C) 2026 Jon S. Lindberg
// SPDX-License-Identifier: LGPL-3.0-or-later
#include "ExpressionNotation.h"
#include "TreeParser.h"
#include "UMLImplementations.h"
#include "PlantUMLExporter.h"
#include "PlantUMLHelpers.h"
#include <CombinedFragment.h>
#include <InteractionConstraint.h>
#include <TemplateBinding.h>
#include <TemplateParameterSubstitution.h>
#include <clang/Tooling/Tooling.h>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <functional>
#include <cmath>
#include <map>
#include <set>
#include <cstdlib>

static void require(bool value, const char * message)
{
	if (!value) { std::cerr << message << '\n'; std::exit(EXIT_FAILURE); }
}

static std::string read(const std::filesystem::path & path)
{
	std::ifstream input(path);
	require(bool(input), "Unable to read test file");
	return {std::istreambuf_iterator<char>(input), {}};
}

static void checkNotation()
{
	ExpressionNotation expression("same", "same");
	require(expression.getBody() == std::vector<std::string>({"same", "same"}), "Identical forms deduplicated");
	require(expression.getLanguage().size() == 2, "Languages not paired");
	expression.setForm(ExpressionNotation::ReceiverQualified, "qualified");
	require(expression.getBody().size() == 2 && expression.stringValue() == "same", "Replacement/compatibility failed");
	require(expression.selectForm("unknown") == "same" && !expression.findForm("unknown"), "Unknown form policy failed");
	expression.setForm("future", "third");
	require(expression.selectForm("future") == "third", "Named extension failed");
	expression.removeForm(ExpressionNotation::ReceiverQualified);
	require(expression.selectForm(ExpressionNotation::ReceiverQualified) == "same", "Missing qualified fallback failed");
	expression.setForm(ExpressionNotation::ReceiverQualified, "");
	require(expression.selectForm(ExpressionNotation::ReceiverQualified).empty(), "Empty form treated as absent");
	UML::Values::OpaqueExpression & base = expression;
	std::vector<std::function<void()>> mutations = {
		[&] { base.addBody("bad"); }, [&] { base.removeBody("same"); }, [&] { base.clearBody(); },
		[&] { base.addLanguage("bad"); }, [&] { base.removeLanguage("future"); }, [&] { base.clearLanguage(); }
	};
	for (auto & mutation : mutations)
	{
		bool rejected = false;
		try { mutation(); } catch (const std::logic_error &) { rejected = true; }
		require(rejected && expression.getBody().size() == expression.getLanguage().size(), "Unpaired mutation accepted");
	}
	bool rejected = false;
	try { expression.setForm("", "bad"); } catch (const std::invalid_argument &) { rejected = true; }
	require(rejected, "Empty notation identifier accepted");
	expression.removeForm(ExpressionNotation::Unqualified);
	require(expression.selectForm("missing").empty() && expression.stringValue().empty(), "Absent unqualified fallback failed");
	expression.clearForms();
	require(expression.getBody().empty() && expression.getLanguage().empty(), "Paired clear failed");
	require(!expression.getBehavior() && !expression.getResult() && !expression.result(), "Evaluation associations present");
	std::shared_ptr<ExpressionNotation> owned;
	{
		ExpressionText child;
		child.appendReceiver("Receiver");
		child << "call()";
		ExpressionText parent;
		parent << "!(" << child << ")";
		owned = parent.retain();
	}
	require(owned->stringValue() == "!(call())" &&
	  owned->selectForm(ExpressionNotation::ReceiverQualified) == "!(Receiver::call())", "Composition/lifetime failed");
	UMLConfig config;
	auto ordinary = std::make_shared<LiteralStringImpl>("ordinary");
	require(PlantUMLHelpers::expressionText(config, ordinary) == "ordinary", "Ordinary value changed");
	config.setQualifyExprCallees(true);
	require(PlantUMLHelpers::expressionText(config, ordinary) == "ordinary", "Ordinary value qualification changed");
	std::shared_ptr<UML::Values::LiteralString> literal = ordinary;
	require(literal->getValue() == "ordinary", "Literal constructor did not initialize inherited storage");
	literal->setValue("12.5");
	require(literal->stringValue() == "12.5" && literal->integerValue() == 12 &&
	  literal->realValue() == 12.5 && literal->booleanValue(), "Literal mutation/conversion compatibility failed");
	literal->setValue("4 * N");
	require(literal->stringValue() == "4 * N" && literal->integerValue() == 4, "Symbolic multiplicity compatibility failed");
	literal->setValue("*");
	auto attribute = std::make_shared<AttributeImpl>();
	attribute->setUpperValue(literal);
	require(attribute->getUpper() == std::numeric_limits<unsigned long>::max(), "Unlimited multiplicity changed");
	literal->clearValue();
	require(literal->stringValue().empty() && literal->integerValue() == 0 && !literal->booleanValue() &&
	  std::isnan(literal->realValue()), "Cleared/invalid literal conversion compatibility failed");
	auto parameter = std::make_shared<ParameterImpl>();
	parameter->setDefaultValue(owned);
	require(parameter->getDefaultKW() == "!(call())", "Parameter compatibility getter lost notation");
	parameter->setDefaultKW("legacy");
	require(!parameter->getDefaultValue() && parameter->getDefaultKW() == "legacy", "Legacy setter retained stale notation");
	auto comment = std::make_shared<ExpressionComment>(owned);
	require(PlantUMLHelpers::commentText(config, comment) == "!(Receiver::call())" && comment->getBody() == "!(call())",
	  "Generated annotation selection mutated compatibility body");
}

// Snapshot the reachable semantic associations and all notation payloads, not
// merely output text. Extra edges cover associations not exposed as ownership.
using Snapshot = std::map<const UML::CommonStructure::Element *, std::string>;
static Snapshot snapshot(const std::vector<std::shared_ptr<UML::StructuredClassifiers::Class>> & classes)
{
	Snapshot result;
	std::function<void(std::shared_ptr<UML::CommonStructure::Element>)> visit;
	visit = [&](auto element)
	{
		if (!element || result.contains(element.get())) return;
		result[element.get()] = {};
		std::ostringstream text;
		text << element->getOwner().get() << ':';
		auto edge = [&](auto target) { text << target.get() << ','; visit(target); };
		for (auto owned : element->getOwnedElement()) edge(owned);
		if (auto named = std::dynamic_pointer_cast<UML::CommonStructure::NamedElement>(element)) text << named->getName();
		if (auto expression = std::dynamic_pointer_cast<ExpressionNotation>(element))
		{
			for (auto & body : expression->getBody()) text << body.size() << ':' << body;
			for (auto & language : expression->getLanguage()) text << language.size() << ':' << language;
			require(expression->getBody().size() == expression->getLanguage().size(), "Retained forms not paired");
			require(!expression->getBehavior() && !expression->getResult(), "Notation gained evaluation associations");
		}
		if (auto actual = std::dynamic_pointer_cast<ExpressionType>(element)) edge(actual->getExpression());
		if (auto comment = std::dynamic_pointer_cast<ExpressionComment>(element)) edge(comment->getExpression());
		if (auto c = std::dynamic_pointer_cast<UML::StructuredClassifiers::Class>(element))
		{
			for (auto attribute : c->getOwnedAttributeRedefined()) edge(attribute);
			for (auto operation : c->getOwnedOperation()) edge(operation);
		}
		if (auto attribute = std::dynamic_pointer_cast<UML::Classification::Property>(element))
		{
			edge(attribute->getType()); edge(attribute->getDefaultValue());
			if (auto application = std::dynamic_pointer_cast<AttributeImpl>(attribute)) edge(application->getBitWidth());
		}
		if (auto operation = std::dynamic_pointer_cast<UML::Classification::Operation>(element))
		{
			edge(operation->getType());
			for (auto parameter : operation->getOwnedParameter()) edge(parameter);
			for (auto method : operation->getMethod()) edge(method);
		}
		if (auto parameter = std::dynamic_pointer_cast<UML::Classification::Parameter>(element))
		{
			edge(parameter->getType()); edge(parameter->getDefaultValue()); text << parameter->getDefaultKW();
		}
		if (auto templated = std::dynamic_pointer_cast<UML::CommonStructure::TemplateableElement>(element))
			for (auto binding : templated->getTemplateBinding())
			{
				edge(binding);
				for (auto substitution : binding->getParameterSubstitution()) { edge(substitution); edge(substitution->getOwnedActual()); }
			}
		if (auto interaction = std::dynamic_pointer_cast<UML::Interactions::Interaction>(element))
		{
			for (auto fragment : interaction->getFragment()) edge(fragment);
			for (auto message : interaction->getMessage()) edge(message);
		}
		if (auto combined = std::dynamic_pointer_cast<UML::Interactions::CombinedFragment>(element))
			for (auto operand : combined->getOperand()) edge(operand);
		if (auto operand = std::dynamic_pointer_cast<UML::Interactions::InteractionOperand>(element))
		{
			edge(operand->getGuard());
			if (operand->getGuard()) edge(operand->getGuard()->getSpecification());
			for (auto fragment : operand->getFragment()) edge(fragment);
		}
		for (auto comment : element->getOwnedComment()) { text << comment->getBody(); edge(comment); }
		result[element.get()] = text.str();
	};
	for (auto c : classes) visit(c);
	return result;
}

static void checkRetainedAnalysis(bool initiallyQualified)
{
	UMLConfig analysis;
	analysis.setQualifyExprCallees(initiallyQualified);
	std::vector<std::shared_ptr<UML::CommonStructure::Namespace>> namespaces;
	std::vector<std::shared_ptr<UML::StructuredClassifiers::Class>> classes;
	std::string source = read(std::filesystem::path(CPPUML_SOURCE_DIR) / "tests/expression_features.cpp");
	{
		TreeParserVisitor visitor(analysis);
		TreeParserActionFactory factory(visitor);
		require(clang::tooling::runToolOnCodeWithArgs(factory.create(), source, {"-std=c++23"}, "removed-expression-input.cpp"),
		  "Expression analysis failed");
		require(!visitor.getContext(), "Clang context survived analysis");
		namespaces = visitor.getNamespaces(); classes = visitor.getClasses();
	}
	source.clear(); source.shrink_to_fit();
	const auto before = snapshot(classes);
	unsigned widths = 0, differingForms = 0;
	for (auto c : classes)
		for (auto attribute : c->getOwnedAttributeRedefined())
		{
			if (auto a = std::dynamic_pointer_cast<AttributeImpl>(attribute); a && a->getBitWidth())
			{
				++widths;
				require(a->getType()->getName().find(" : ") == std::string::npos, "Width flattened into retained type");
			}
		}
	for (auto & [element, description] : before)
		if (auto expression = dynamic_cast<const ExpressionNotation *>(element))
		{
			require(expression->findForm(ExpressionNotation::Unqualified) && expression->findForm(ExpressionNotation::ReceiverQualified),
			  "Analysis did not retain both required forms");
			if (expression->selectForm(ExpressionNotation::Unqualified) != expression->selectForm(ExpressionNotation::ReceiverQualified)) ++differingForms;
		}
	require(widths >= 2 && differingForms >= 6, "Insufficient retained expression coverage");
	const auto directory = std::filesystem::temp_directory_path() /
	  ("cppuml-expression-" + std::to_string(reinterpret_cast<std::uintptr_t>(&analysis)));
	std::filesystem::create_directories(directory);
	auto makeExporter = [&](bool qualified, const std::string & name)
	{
		UMLConfig settings(analysis, analysis.analysisContext());
		settings.setQualifyExprCallees(qualified);
		settings.setOperationParameters(true); settings.setOperationNames(true);
		settings.addClassDiagram((directory / (name + "-class.txt")).string(), {"expressions::Sample", "expressions::Dependent"});
		settings.addSequenceDiagram((directory / (name + "-sequence.txt")).string(), {"expressions::Sample::run"});
		auto exporter = std::make_unique<PlantUMLExporter>(settings, namespaces, classes);
		settings.setQualifyExprCallees(!qualified); // The exporter owns its settings snapshot.
		return exporter;
	};
	auto off = makeExporter(false, "off"), on = makeExporter(true, "on"), again = makeExporter(false, "again");
	off->writeUML(); on->writeUML(); again->writeUML();
	for (const std::string diagram : {"class", "sequence"})
	{
		const auto plain = read(directory / ("off-" + diagram + ".txt"));
		const auto qualified = read(directory / ("on-" + diagram + ".txt"));
		require(plain == read(directory / ("again-" + diagram + ".txt")), "Off/on/off was not repeatable");
		require(plain != qualified && qualified.find("expressions::Receiver::value(") != std::string::npos,
		  "Retained qualified form unavailable after visitor teardown");
		require(plain.find("expressions::Receiver::value(") == std::string::npos, "Off export used qualified expressions");
	}
	require(snapshot(classes) == before, "Export mutated retained model contents");
	require(analysis.isQualifyExprCallees() == initiallyQualified, "Export changed analysis settings");
	std::filesystem::remove_all(directory);
}

static void checkPartialAnalysis()
{
	UMLConfig analysis;
	TreeParserVisitor visitor(analysis);
	TreeParserActionFactory factory(visitor);
	const bool successful = clang::tooling::runToolOnCodeWithArgs(factory.create(),
	  "struct Partial { int valid = 1; int invalid = unknown(); void run() { if (unknown()) {} } };",
	  {"-std=c++23"}, "unavailable-partial-input.cpp");
	require(!successful && !visitor.getContext() && !visitor.getClasses().empty(), "Partial analysis lost model/diagnostic contract");
	const auto before = snapshot(visitor.getClasses());
	UMLConfig settings(analysis, analysis.analysisContext());
	settings.setQualifyExprCallees(true);
	PlantUMLExporter exporter(settings, visitor.getNamespaces(), visitor.getClasses());
	exporter.writeUML();
	require(snapshot(visitor.getClasses()) == before, "Partial export changed model");
}

int main()
{
	checkNotation();
	checkRetainedAnalysis(false);
	checkRetainedAnalysis(true);
	checkPartialAnalysis();
	std::cout << "Expression qualification checks passed\n";
}
