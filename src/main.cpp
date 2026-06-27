// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 
// Program:  PlantUML-Generation Plugin
// File:     Plugin entry point and argument processing
// Date:     08 July 2023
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

#define DEBUG_TYPE "main"

#include "UMLConfig.h"
#include "TreeParser.h"
#include "ToolingInvocation.h"
#include "PlantUMLExporter.h"
#include "UtilityFunctions.h"

#include <clang/Tooling/CommonOptionsParser.h>	// for CommonOptionsParser
#include <clang/Tooling/Tooling.h>		// for ClangTool
#include <llvm/Support/CommandLine.h>		// for OptionCategory, opt, etc.
#include <clang/Frontend/FrontendActions.h>	// for SyntaxOnlyAction
#include <llvm/Support/Debug.h>			// for LLVM_DEBUG
#include <llvm/Support/InitLLVM.h>		// for InitLLVM

#include <iostream>
#include <cstring>

static llvm::cl::opt<std::string>	VERSION("1.0");

static llvm::cl::OptionCategory		cppumlCategory("cppuml options");

static llvm::cl::list<DiagramTypes>	diagramKey("diagram",
					  llvm::cl::desc("Type of diagram to draw using classes specified by --classes"),
					  llvm::cl::ZeroOrMore,
					  llvm::cl::values(
					    clEnumValN(DiagramTypes::CLASS, "class",
						"Class diagram containing all --classes classes"),
					    clEnumValN(DiagramTypes::SEQUENCE, "sequence",
						"Sequence diagram containing all --functions functions in --classes classes"),
					    clEnumValN(DiagramTypes::ANCESTOR, "ancestor",
						"Class diagram showing all super classes of --classes classes"),
					    clEnumValN(DiagramTypes::DESCENDANT, "descendant",
						"Class diagram showing all subclasses of --classes classes"),
					    clEnumValN(DiagramTypes::PARENTCHILD, "parentchild",
						"Class diagram showing all inheritance relationships of --classes classes")
					    ),
					  llvm::cl::cat(cppumlCategory));
static llvm::cl::list<std::string>	classDiagramKey("class",
					  llvm::cl::desc("Draw a class diagram in the file using the attached classes."),
					  llvm::cl::value_desc("filename>=<class list"),
					  llvm::cl::ZeroOrMore,
					  llvm::cl::cat(cppumlCategory));
static llvm::cl::list<std::string>	sequenceDiagramKey("sequence",
					  llvm::cl::desc("Draw a sequence diagram in the file using "
							 "the attached fully-qualified functions."),
					  llvm::cl::value_desc("filename>=<function list"),
					  llvm::cl::ZeroOrMore,
					  llvm::cl::cat(cppumlCategory));
static llvm::cl::list<std::string>	ancestorDiagramKey("ancestor",
					  llvm::cl::desc("Draw an inheritance diagram with the ancestors of the attached classes."),
					  llvm::cl::value_desc("filename>=<class list"),
					  llvm::cl::ZeroOrMore,
					  llvm::cl::cat(cppumlCategory));
static llvm::cl::list<std::string>	descendantDiagramKey("descendant",
					  llvm::cl::desc("Draw an inheritance diagram with the descendants of the attached classes."),
					  llvm::cl::value_desc("filename>=<class list"),
					  llvm::cl::ZeroOrMore,
					  llvm::cl::cat(cppumlCategory));
static llvm::cl::list<std::string>	parentChildDiagramKey("parentchild",
					  llvm::cl::desc("Draw an inheritance diagram with the attached classes."),
					  llvm::cl::value_desc("filename>=<class list"),
					  llvm::cl::ZeroOrMore,
					  llvm::cl::cat(cppumlCategory));
static llvm::cl::list<std::string>	targetClassKey("classes",
					  llvm::cl::desc("List of classes that should appear in every diagram"),
					  llvm::cl::value_desc("class list"),
					  llvm::cl::ZeroOrMore,
					  llvm::cl::cat(cppumlCategory));
static llvm::cl::list<std::string>	targetFunctionKey("functions",
					  llvm::cl::desc("List of functions that should appear in every sequence diagram"),
					  llvm::cl::value_desc("function list"),
					  llvm::cl::ZeroOrMore,
					  llvm::cl::cat(cppumlCategory));
static llvm::cl::list<std::string>	excludeClassKey("xclass",
					  llvm::cl::desc("List of classes to exclude from every sequence diagram"),
					  llvm::cl::value_desc("class list"),
					  llvm::cl::ZeroOrMore,
					  llvm::cl::cat(cppumlCategory));
static llvm::cl::opt<std::string>	commentFlag("comment-flag",
					  llvm::cl::desc("Marker flag for configuration embedded in header comments"),
					  llvm::cl::value_desc("string"),
					  llvm::cl::init(""),
					  llvm::cl::Optional,
					  llvm::cl::cat(cppumlCategory));
static llvm::cl::opt<bool>		elideInstructions("elide-instructions",
					  llvm::cl::desc("Remove cppuml instructions from comments in diagrams."),
					  llvm::cl::init(false),
					  llvm::cl::Optional,
					  llvm::cl::cat(cppumlCategory));
static llvm::cl::opt<bool>		simpleTypes("simple-types",
					  llvm::cl::desc("Only draw simple names for attribute types."),
					  llvm::cl::init(false),
					  llvm::cl::Optional,
					  llvm::cl::cat(cppumlCategory));
static llvm::cl::opt<bool>		complexTypes("complex-types",
					  llvm::cl::desc("Draw all details of attribute types."),
					  llvm::cl::init(true),
					  llvm::cl::Optional,
					  llvm::cl::cat(cppumlCategory));
static llvm::cl::opt<bool>		drawPackages("draw-packages",
					  llvm::cl::desc("Draw classes with simple names inside of packages."),
					  llvm::cl::init(false),
					  llvm::cl::Optional,
					  llvm::cl::cat(cppumlCategory));
static llvm::cl::opt<bool>		drawFullyQualifiedNames("draw-fully-qualified-names",
					  llvm::cl::desc("Draw classes with fully-qualified names."),
					  llvm::cl::init(false),
					  llvm::cl::Optional,
					  llvm::cl::cat(cppumlCategory));
static llvm::cl::opt<bool>		drawComments("draw-comments",
					  llvm::cl::desc("Draw comments on diagrams."),
					  llvm::cl::init(false),
					  llvm::cl::Optional,
					  llvm::cl::cat(cppumlCategory));
static llvm::cl::opt<bool>		includeLocationComments("include-location-comments",
					  llvm::cl::desc("When comments are enabled, draw auto-generated class location comments."),
					  llvm::cl::init(false),
					  llvm::cl::Optional,
					  llvm::cl::cat(cppumlCategory));
static llvm::cl::opt<bool>		includeCallLocationComments("include-call-location-comments",
					  llvm::cl::desc("When comments are enabled, draw auto-generated call location comments."),
					  llvm::cl::value_desc(""),
					  llvm::cl::init(""),
					  llvm::cl::Optional,
					  llvm::cl::cat(cppumlCategory));
static llvm::cl::opt<bool>		includeBlockLocationComments("include-block-location-comments",
					  llvm::cl::desc("When comments are enabled, draw auto-generated "
							 "sequence diagram block location comments."),
					  llvm::cl::init(false),
					  llvm::cl::Optional,
					  llvm::cl::cat(cppumlCategory));
static llvm::cl::opt<bool>		includeTypedefComments("include-typedef-comments",
					  llvm::cl::desc("When comments are enabled, draw comments listing typedefs."),
					  llvm::cl::init(false),
					  llvm::cl::Optional,
					  llvm::cl::cat(cppumlCategory));
static llvm::cl::opt<std::string>	outputFilename("output",
					  llvm::cl::desc("File to which diagrams specified by --diagram will be written."),
					  llvm::cl::value_desc("filename"),
					  llvm::cl::init("-"),
					  llvm::cl::Optional,
					  llvm::cl::cat(cppumlCategory));
static llvm::cl::opt<bool>		drawSTD("draw_std",
					  llvm::cl::desc("Draw std namespace classes on class diagrams."),
					  llvm::cl::init(false),
					  llvm::cl::Optional,
					  llvm::cl::cat(cppumlCategory));
static llvm::cl::opt<bool>		drawGNUCXX("draw-gnu-cxx",
					  llvm::cl::desc("Draw __gnu_cxx namespace classes on class diagrams."),
					  llvm::cl::init(false),
					  llvm::cl::Optional,
					  llvm::cl::cat(cppumlCategory));
static llvm::cl::opt<bool>		canonicalLocation("canonicalize-locations",
					  llvm::cl::desc("Canonicalize the full path names of files in location comments."),
					  llvm::cl::init(false),
					  llvm::cl::Optional,
					  llvm::cl::cat(cppumlCategory));
static llvm::cl::opt<bool>		fileLocation("file-only-locations",
					  llvm::cl::desc("Draw only the file name of files in location comments."),
					  llvm::cl::init(false),
					  llvm::cl::Optional,
					  llvm::cl::cat(cppumlCategory));
static llvm::cl::opt<GenVisFlags>	generalizationVisibility("generalization-visibility",
					  llvm::cl::desc("Draw stereotypes for the visibility of generalization relationships."),
					  llvm::cl::init(GenVisFlags::NONE),
					  llvm::cl::Optional,
					  llvm::cl::values(
					    clEnumValN(GenVisFlags::NONE, "none",
						"Do not draw visibilitu stereotypes. [default]"),
					    clEnumValN(GenVisFlags::NONPUBLIC, "nonpublic",
						"Only draw visibility stereotypes for non-public visibility."),
					    clEnumValN(GenVisFlags::ALL, "all",
						"Draw all visibility stereotypes.")
					    ),
					  llvm::cl::cat(cppumlCategory));
static llvm::cl::opt<bool>		onlyFullDefinitionLoc("only-full-def-loc", // Not yet implemented, see addLocationComments.
					  llvm::cl::desc(""),
					  llvm::cl::init(false),
					  llvm::cl::Optional,
					  llvm::cl::cat(cppumlCategory));
static llvm::cl::opt<bool>		omitLocationLine("omit-location-line",
					  llvm::cl::desc("Omit line and column numbers from location comments."),
					  llvm::cl::init(false),
					  llvm::cl::Optional,
					  llvm::cl::cat(cppumlCategory));
static llvm::cl::opt<bool>		qualifyExprCallees("qualify-expr-callees",
					  llvm::cl::desc("Draw the fully-qualified name and all function "
						  	 "details in sequence diagram messages."),
					  llvm::cl::init(false),
					  llvm::cl::Optional,
					  llvm::cl::cat(cppumlCategory));
static llvm::cl::opt<bool>		simpleSequenceObjects("simple-sequence-objects",
					  llvm::cl::desc("Draw only the simple name of objects at the top of a lifeline."),
					  llvm::cl::init(false),
					  llvm::cl::Optional,
					  llvm::cl::cat(cppumlCategory));
static llvm::cl::opt<bool>		sequenceObjectTemplates("sequence-object-templates",
					  llvm::cl::desc("Draw template parameters on sequence diagram objects."),
					  llvm::cl::init(false),
					  llvm::cl::Optional,
					  llvm::cl::cat(cppumlCategory));
static llvm::cl::opt<std::string>	utilityPseudoclass("utility-pseudoclass",
					  llvm::cl::desc("Name to use for the utility class in place of \"UtilityFunctions\"."),
					  llvm::cl::value_desc("class name"),
					  llvm::cl::init("UtilityFunctions"),
					  llvm::cl::Optional,
					  llvm::cl::cat(cppumlCategory));
static llvm::cl::opt<std::string>	operatorPseudoclass("operator-pseudoclass",
					  llvm::cl::desc("Name to use for the operator function class "
							 "in place of \"OperatorFunctions\"."),
					  llvm::cl::value_desc("class name"),
					  llvm::cl::init("OperatorFunctions"),
					  llvm::cl::Optional,
					  llvm::cl::cat(cppumlCategory));
static llvm::cl::opt<bool>		enableAutonumber("enable-autonumber",
					  llvm::cl::desc("Enable the PlantUML autonumber feature for sequence diagrams."),
					  llvm::cl::init(false),
					  llvm::cl::Optional,
					  llvm::cl::cat(cppumlCategory));
static llvm::cl::opt<std::string>	scaleDiagram("scale-diagram",
					  llvm::cl::desc("Provide a scale factor for the diagram."),
					  llvm::cl::value_desc("(0..1]"),
					  llvm::cl::init("1.0"),
					  llvm::cl::Optional,
					  llvm::cl::cat(cppumlCategory));
static llvm::cl::opt<bool>		hideDependencies("hide-dependencies",
					  llvm::cl::desc("Do not draw simple dependencies on class diagrams."),
					  llvm::cl::init(false),
					  llvm::cl::Optional,
					  llvm::cl::cat(cppumlCategory));
static llvm::cl::opt<bool>		operationTemplates("operation-templates",
					  llvm::cl::desc("Draw method template parameters."),
					  llvm::cl::init(false),
					  llvm::cl::Optional,
					  llvm::cl::cat(cppumlCategory));
static llvm::cl::opt<bool>		operationParameters("operation-parameters",
					  llvm::cl::desc("Draw method function parameters."),
					  llvm::cl::init(false),
					  llvm::cl::Optional,
					  llvm::cl::cat(cppumlCategory));
static llvm::cl::opt<bool>		operationNames("operation-names",
					  llvm::cl::desc("Draw method function parameter names when parameters are drawn."),
					  llvm::cl::init(false),
					  llvm::cl::Optional,
					  llvm::cl::cat(cppumlCategory));
static llvm::cl::opt<bool>		operationQualifyParameters("operation-qualify-parameters",
					  llvm::cl::desc("Draw method parameter types with fully-qualified names."),
					  llvm::cl::init(false),
					  llvm::cl::Optional,
					  llvm::cl::cat(cppumlCategory));
static llvm::cl::opt<bool>		skipSTDObjects("skip-std-objects",
					  llvm::cl::desc("Do not draw messages to standard library functions on sequence diagrams"),
					  llvm::cl::init(false),
					  llvm::cl::Optional,
					  llvm::cl::cat(cppumlCategory));
static llvm::cl::opt<bool>		noDrawCreate("no-draw-create",
					  llvm::cl::desc("Do not emit create or destroy directives in sequence diagrams."),
					  llvm::cl::init(false),
					  llvm::cl::Optional,
					  llvm::cl::cat(cppumlCategory));
static llvm::cl::list<std::string>	noDrawFunction("no-draw-function",
					  llvm::cl::desc("Do not draw calls to the named functions on sequence diagrams."),
					  llvm::cl::value_desc("fully-qualified function name"),
					  llvm::cl::ZeroOrMore,
					  llvm::cl::cat(cppumlCategory));
static llvm::cl::list<std::string>	noDescendFunction("no-descend-function",
					  llvm::cl::desc("Do not draw any messages inside of the named functions."),
					  llvm::cl::value_desc("fully-qualified function name"),
					  llvm::cl::ZeroOrMore,
					  llvm::cl::cat(cppumlCategory));
static llvm::cl::opt<std::string>	maxDescent("max-descent",
					  llvm::cl::desc("Descend only the given number of levels in sequence diagrams."),
					  llvm::cl::value_desc("#"),
					  llvm::cl::init(""),
					  llvm::cl::Optional,
					  llvm::cl::cat(cppumlCategory));
static llvm::cl::list<std::string>	ignoreMacro("ignore-macro",
					  llvm::cl::desc("Ignore function calls made in the context of the given macro names."),
					  llvm::cl::value_desc("macro name"),
					  llvm::cl::ZeroOrMore,
					  llvm::cl::cat(cppumlCategory));
static llvm::cl::opt<bool>		publicOnly("public-only",
					  llvm::cl::desc("Only draw public functions."),
					  llvm::cl::value_desc("class name"),
					  llvm::cl::init(false),
					  llvm::cl::Optional,
					  llvm::cl::cat(cppumlCategory));
static llvm::cl::opt<bool>		publicOnlyAbstractness("public-only-abstractness",
					  llvm::cl::desc("Only count public concrete methods when distinguishing "
					    "abstract classes from interfaces."),
					  llvm::cl::init(false),
					  llvm::cl::Optional,
					  llvm::cl::cat(cppumlCategory));
static llvm::cl::list<std::string>	noOperationBlock("no-operation-block",
					  llvm::cl::desc("Do not draw operation blocks in the named classes."),
					  llvm::cl::value_desc("class name"),
					  llvm::cl::ZeroOrMore,
					  llvm::cl::cat(cppumlCategory));
static llvm::cl::list<std::string>	noAttributeBlock("no-attribute-block",
					  llvm::cl::desc("Do not draw attribute blocks in the named classes."),
					  llvm::cl::value_desc("class name"),
					  llvm::cl::ZeroOrMore,
					  llvm::cl::cat(cppumlCategory));

//
// Interprets arguments of the form -<key>=<value>
//
static bool processCPPUMLArguments(void)
{
	UMLConfig		configuration;
	const std::string	delim(", ");

	auto splitOnEqual([] (const std::string & inString, std::string & leftString, std::string & rightString)
	{
		std::string::size_type	equalSign(inString.find_first_of("="));
		
		leftString	= inString.substr(0, equalSign);

		if (equalSign != std::string::npos)
			equalSign++;
		else
			equalSign	= inString.size();

		rightString	= inString.substr(equalSign);
	} );

	for (const DiagramTypes & diagram : diagramKey)
		configuration.addDiagram(diagram);

	for (const std::string & diagram : classDiagramKey)
	{
		std::string		filename;
		std::string		classString;
		std::set<std::string>	classes;

		splitOnEqual(diagram, filename, classString);
		iterateArgString(classString, delim, [& classes] (const std::string & v) { classes.insert(v); } );
		configuration.addClassDiagram(filename, classes);
	}

	for (const std::string & diagram : sequenceDiagramKey)
	{
		std::string		filename;
		std::string		functionString;
		std::set<std::string>	functions;

		splitOnEqual(diagram, filename, functionString);
		iterateArgString(functionString, delim, [& functions] (const std::string & v) { functions.insert(v); } );
		configuration.addSequenceDiagram(filename, functions);
	}

	for (const std::string & diagram : ancestorDiagramKey)
	{
		std::string		filename;
		std::string		classString;
		std::set<std::string>	classes;

		splitOnEqual(diagram, filename, classString);
		iterateArgString(classString, delim, [& classes] (const std::string & v) { classes.insert(v); } );
		configuration.addAncestorDiagram(filename, classes);
	}

	for (const std::string & diagram : descendantDiagramKey)
	{
		std::string		filename;
		std::string		classString;
		std::set<std::string>	classes;

		splitOnEqual(diagram, filename, classString);
		iterateArgString(classString, delim, [& classes] (const std::string & v) { classes.insert(v); } );
		configuration.addDescendantDiagram(filename, classes);
	}

	for (const std::string & diagram : parentChildDiagramKey)
	{
		std::string		filename;
		std::string		classString;
		std::set<std::string>	classes;

		splitOnEqual(diagram, filename, classString);
		iterateArgString(classString, delim, [& classes] (const std::string & v) { classes.insert(v); } );
		configuration.addParentChildDiagram(filename, classes);
	}

	for (const std::string & classList : targetClassKey)
		iterateArgString(classList, delim, [& configuration] (const std::string & v)
		{
			configuration.addTargetClass(v);

			std::cout << "Focusing diagrams on class \"" << v << "\"." << std::endl;
		} );

	for (const std::string & functionList : targetFunctionKey)
		iterateArgString(functionList, delim, [& configuration] (const std::string & v)
		{
			configuration.addTargetFunction(v);

			std::cout << "Focusing sequence diagrams on function \"" << v << "\"." << std::endl;
		} );

	for (const std::string & classList : excludeClassKey)
		iterateArgString(classList, delim, [& configuration] (const std::string & v)
		{
			configuration.addExcludeClass(v);

			std::cout << "Excluding class \"" << v << "\" from sequence diagrams." << std::endl;
		} );

	for (const std::string & functionList : noDrawFunction)
		iterateArgString(functionList, delim, [& configuration] (const std::string & v)
		{
			configuration.addNoDrawFunction(v);
		} );

	for (const std::string & functionList : noDescendFunction)
		iterateArgString(functionList, delim, [& configuration] (const std::string & v)
		{
			configuration.addNoDescendFunction(v);
		} );

	for (const std::string & macroList : ignoreMacro)
		iterateArgString(macroList, delim, [& configuration] (const std::string & v)
		{
			configuration.addIgnoredMacro(v);
		} );

	for (const std::string & classList : noOperationBlock)
		iterateArgString(classList, delim, [& configuration] (const std::string & v)
		{
			configuration.addNoOperationBlock(v);
		} );

	for (const std::string & classList : noAttributeBlock)
		iterateArgString(classList, delim, [& configuration] (const std::string & v)
		{
			configuration.addNoAttributeBlock(v);
		} );

	configuration.setOutputFilename(outputFilename);
	configuration.setGeneralizationVisibility(generalizationVisibility);
	configuration.setUtilityPseudoclass(utilityPseudoclass);
	configuration.setOperatorPseudoclass(operatorPseudoclass);
	configuration.setScale(scaleDiagram);
	configuration.setElisionFlag(elideInstructions);
	configuration.setWriteComplexTypes(complexTypes && !simpleTypes);
	configuration.setDrawPackages(drawPackages && !drawFullyQualifiedNames);
	configuration.setDrawComments(drawComments);
	configuration.setDrawLocationComments(includeLocationComments);
	configuration.setDrawCallLocationComments(includeCallLocationComments);
	configuration.setDrawBlockLocationComments(includeBlockLocationComments);
	configuration.setDrawTypedefComments(includeTypedefComments);
	configuration.setDrawSTD(drawSTD);
	configuration.setDrawGNUCXX(drawGNUCXX);
	configuration.setCanonicalLocations(canonicalLocation);
	configuration.setFileOnlyLocations(fileLocation);
	configuration.setFullDefinitionLocation(onlyFullDefinitionLoc);
	configuration.setOmitLocationLine(omitLocationLine);
	configuration.setQualifyExprCallees(qualifyExprCallees);
	configuration.setSimpleSequenceObjects(simpleSequenceObjects);
	configuration.setSequenceObjectTemplates(sequenceObjectTemplates);
	configuration.setEnableAutonumber(enableAutonumber);
	configuration.setHideDependencies(hideDependencies);
	configuration.setOperationTemplates(operationTemplates);
	configuration.setOperationParameters(operationParameters);
	configuration.setOperationNames(operationNames);
	configuration.setOperationQualifyParameters(operationQualifyParameters);
	configuration.setSkipSTDObjects(skipSTDObjects);
	configuration.setNoDrawCreate(noDrawCreate);
	configuration.setPublicOnly(publicOnly);
	configuration.setPublicOnlyAbstractness(publicOnlyAbstractness);

	if (!commentFlag.empty())
		configuration.setCommentFlag(commentFlag);

	if (!maxDescent.empty())
		configuration.setMaxDescent(maxDescent);

	return true;
}

//
// It's truly maddening that there is no way to pass data to the ASTVisitor or to retrieve data from the ASTVIsitor, either
// while it is running or after it is completed, than to misuse a global variable or Singleton.
//
static TreeParserVisitor *	m_visitor(nullptr);

namespace TreeParser
{
	void setGlobalVisitor(TreeParserVisitor * visitor)
	{
		m_visitor	= visitor;
	}

	TreeParserVisitor * getGlobalVisitor(void)
	{
		return m_visitor;
	}
}

int main(int argc, const char **argv)
{
	int		i(0);
	UMLConfig	configuration;

	llvm::InitLLVM				myLLVM(argc, argv);

	llvm::cl::HideUnrelatedOptions(cppumlCategory);

	llvm::Expected<clang::tooling::CommonOptionsParser>
						clangOptions(clang::tooling::CommonOptionsParser::create(argc,argv,cppumlCategory));

	if (!clangOptions)
	{
		llvm::errs() << llvm::toString(clangOptions.takeError()) << "\n";

		return 1;
	}

	processCPPUMLArguments();

	clang::tooling::ClangTool		tool(clangOptions->getCompilations(), clangOptions->getSourcePathList());
	std::unique_ptr<clang::tooling::FrontendActionFactory>
						factory(clang::tooling::newFrontendActionFactory<TreeParserAction>());
	TreeParserVisitor			visitor;
	TreeParser::setGlobalVisitor(&visitor);
	configureToolInvocationForPlatform(tool);

	int					result(tool.run(factory.get()));

	TreeParser::setGlobalVisitor(nullptr);
	visitor.resolveGeneralizations();
	PlantUMLExporter	exporter(configuration, visitor.getNamespaces(), visitor.getClasses());
	exporter.writeUML();
}
