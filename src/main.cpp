// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 
// Program:  PlantUML-Generation Plugin
// File:     Plugin entry point and argument processing
// Date:     08 July 2023
// Author:   J. S. Lindberg
// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 

#include "UMLConfig.h"
#include "TreeParser.h"
#include "UMLExporter.h"
#include "UtilityFunctions.h"

#include <log4cxx/logger.h>
#include <log4cxx/helpers/pool.h>
#include <log4cxx/basicconfigurator.h>
#include <log4cxx/fileappender.h>
#include <log4cxx/simplelayout.h>
#include <log4cxx/consoleappender.h>

#include <clang/Tooling/CommonOptionsParser.h>	// for CommonOptionsParser
#include <clang/Tooling/Tooling.h>		// for ClangTool
#include <llvm/Support/CommandLine.h>		// for OptionCategory
#include <clang/Frontend/FrontendActions.h>	// for SyntaxOnlyAction
#include <llvm/Support/InitLLVM.h>		// for InitLLVM

#include <iostream>
#include <cstring>

const std::string	DIAGRAM_KEY("--diagram");
const std::string	CLASS_DIAGRAM_KEY("--class");
const std::string	SEQUENCE_DIAGRAM_KEY("--sequence");
const std::string	ANCESTOR_DIAGRAM_KEY("--ancestor");
const std::string	DESCENDANT_DIAGRAM_KEY("--descendant");
const std::string	PARENTCHILD_DIAGRAM_KEY("--parentchild");
const std::string	TARGET_CLASS_KEY("--classes");
const std::string	TARGET_FUNCTION_KEY("--functions");
const std::string	EXCLUDE_CLASS_KEY("--xclass");
const std::string	EXCLUDE_FUNCTION_KEY("--xfunction");
const std::string	IGNORE_DEFAULT_LOG("--use-log-config");
const std::string	COMMENT_FLAG("--comment-flag");
const std::string	ELIDE_INSTRUCTIONS("--elide-instructions");
const std::string	SIMPLE_TYPES("--simple-types");
const std::string	COMPLEX_TYPES("--complex-types");
const std::string	DRAW_PACKAGES("--draw-packages");
const std::string	DRAW_FULLY_QUALIFIED_NAMES("--draw-fully-qualified-names");
const std::string	DRAW_COMMENTS("--draw-comments");
const std::string	INCLUDE_LOCATION_COMMENTS("--include-location-comments");
const std::string	INCLUDE_CALL_LOCATION_COMMENTS("--include-call-location-comments");
const std::string	INCLUDE_BLOCK_LOCATION_COMMENTS("--include-block-location-comments");
const std::string	INCLUDE_TYPEDEF_COMMENTS("--include-typedef-comments");
const std::string	SUPPRESS_COMMENT_FLAGS("--suppress-flags-in-comments");
const std::string	OUTPUT_FILENAME("-o");
const std::string	DRAW_STD("--draw_std");
const std::string	DRAW_GNU_CXX("--draw-gnu-cxx");
const std::string	VERSION("1.0");
const std::string	CANONICAL_LOCATION("--canonicalize-locations");
const std::string	FILE_LOCATION("--file-only-locations");
const std::string	GENERALIZATION_VISIBILITY("--generalization-visibility");
const std::string	ONLY_FULL_DEFINITION_LOC("--only-full-def-loc");	// Not yet implemented, see addLocationComments.
const std::string	OMIT_LOCATION_LINE("--omit-location-line");
const std::string	QUALIFY_EXPR_CALLEES("--qualify-expr-callees");
const std::string	SIMPLE_SEQUENCE_OBJECTS("--simple-sequence-objects");
const std::string	SEQUENCE_OBJECT_TEMPLATES("--sequence-object-templates");
const std::string	UTILITY_PSEUDOCLASS("--utility-pseudoclass");
const std::string	OPERATOR_PSEUDOCLASS("--operator-pseudoclass");
const std::string	ENABLE_AUTONUMBER("--enable-autonumber");
const std::string	SCALE_DIAGRAM("--scale-diagram");
const std::string	HIDE_DEPENDENCIES("--hide-dependencies");
const std::string	OPERATION_TEMPLATES("--operation-templates");
const std::string	OPERATION_PARAMETERS("--operation-parameters");
const std::string	OPERATION_NAMES("--operation-names");
const std::string	OPERATION_QUALIFY_PARAMETERS("--operation-qualify-parameters");
const std::string	SKIP_STD_OBJECTS("--skip-std-objects");
const std::string	NO_DRAW_FUNCTION("--no-draw-function");
const std::string	NO_DESCEND_FUNCTION("--no-descend-function");
const std::string	MAX_DESCENT("--max-descent");
const std::string	IGNORE_MACRO("--ignore-macro");
const std::string	PUBLIC_ONLY("--public-only");
const std::string	NO_OPERATION_BLOCK("--no-operation-block");
const std::string	NO_ATTRIBUTE_BLOCK("--no-attribute-block");

//
// Interprets arguments of the form -<key>=<value>
//
bool process_argument(const std::string & arg)
{
	UMLConfig		configuration;
	bool			useDefault(true);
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

	std::string	key;
	std::string	value;

	splitOnEqual(arg, key, value);

	if (DIAGRAM_KEY == key)
	{
		iterateArgString(value, delim, [& configuration] (const std::string & v)
		{
			if (!configuration.addDiagram(v))
			{
				std::cerr << "Invalid UML Document type \"" << v << "\" specified." << std::endl;
			}
			else
				std::cout << "Generating diagram type " << v << std::endl;
		} );
	}
	else if (CLASS_DIAGRAM_KEY == key)
	{
		std::string		filename;
		std::set<std::string>	classes;

		splitOnEqual(value, filename, value);
		iterateArgString(value, delim, [& classes] (const std::string & v) { classes.insert(v); } );
		configuration.addClassDiagram(filename, classes);
	}
	else if (SEQUENCE_DIAGRAM_KEY == key)
	{
		std::string		filename;
		std::set<std::string>	functions;

		splitOnEqual(value, filename, value);
		iterateArgString(value, delim, [& functions] (const std::string & v) { functions.insert(v); } );
		configuration.addSequenceDiagram(filename, functions);
	}
	else if (ANCESTOR_DIAGRAM_KEY == key)
	{
		std::string		filename;
		std::set<std::string>	classes;

		splitOnEqual(value, filename, value);
		iterateArgString(value, delim, [& classes] (const std::string & v) { classes.insert(v); } );
		configuration.addAncestorDiagram(filename, classes);
	}
	else if (DESCENDANT_DIAGRAM_KEY == key)
	{
		std::string		filename;
		std::set<std::string>	classes;

		splitOnEqual(value, filename, value);
		iterateArgString(value, delim, [& classes] (const std::string & v) { classes.insert(v); } );
		configuration.addDescendantDiagram(filename, classes);
	}
	else if (PARENTCHILD_DIAGRAM_KEY == key)
	{
		std::string		filename;
		std::set<std::string>	classes;

		splitOnEqual(value, filename, value);
		iterateArgString(value, delim, [& classes] (const std::string & v) { classes.insert(v); } );
		configuration.addParentChildDiagram(filename, classes);
	}
	else if (TARGET_CLASS_KEY == key)
		iterateArgString(value, delim, [& configuration] (const std::string & v)
		{
			configuration.addTargetClass(v);

			std::cout << "Focusing diagrams on class \"" << v << "\"." << std::endl;
		} );
	else if (TARGET_FUNCTION_KEY == key)
		iterateArgString(value, delim, [& configuration] (const std::string & v)
		{
			configuration.addTargetFunction(v);

			std::cout << "Focusing sequence diagrams on function \"" << v << "\"." << std::endl;
		} );
	else if (EXCLUDE_CLASS_KEY == key)
		iterateArgString(value, delim, [& configuration] (const std::string & v)
		{
			configuration.addExcludeClass(v);

			std::cout << "Excluding class \"" << v << "\" from sequence diagrams." << std::endl;
		} );
	else if (EXCLUDE_FUNCTION_KEY == key)
		iterateArgString(value, delim, [& configuration] (const std::string & v)
		{
			configuration.addExcludeFunction(v);

			std::cout << "Excluding function \"" << v << "\" from sequence diagrams." << std::endl;
		} );
	else if (GENERALIZATION_VISIBILITY == key)
		iterateArgString(value, delim, [& configuration] (const std::string & v)
		{
			configuration.setGeneralizationVisibility(v);
		} );
	else if (UTILITY_PSEUDOCLASS == key)
		iterateArgString(value, delim, [& configuration] (const std::string & v)
		{
			configuration.setUtilityPseudoclass(v);
		} );
	else if (OPERATOR_PSEUDOCLASS == key)
		iterateArgString(value, delim, [& configuration] (const std::string & v)
		{
			configuration.setOperatorPseudoclass(v);
		} );
	else if (SCALE_DIAGRAM == key)
		iterateArgString(value, delim, [& configuration] (const std::string & v)
		{
			configuration.setScale(v);
		} );
	else if (NO_DRAW_FUNCTION == key)
		iterateArgString(value, delim, [& configuration] (const std::string & v)
		{
			configuration.addNoDrawFunction(v);
		} );
	else if (NO_DESCEND_FUNCTION == key)
		iterateArgString(value, delim, [& configuration] (const std::string & v)
		{
			configuration.addNoDescendFunction(v);
		} );
	else if (MAX_DESCENT == key)
		iterateArgString(value, delim, [& configuration] (const std::string & v)
		{
			configuration.setMaxDescent(v);
		} );
	else if (IGNORE_MACRO == key)
		iterateArgString(value, delim, [& configuration] (const std::string & v)
		{
			configuration.addIgnoredMacro(v);
		} );
	else if (NO_OPERATION_BLOCK == key)
		iterateArgString(value, delim, [& configuration] (const std::string & v)
		{
			configuration.addNoOperationBlock(v);
		} );
	else if (NO_ATTRIBUTE_BLOCK == key)
		iterateArgString(value, delim, [& configuration] (const std::string & v)
		{
			configuration.addNoAttributeBlock(v);
		} );
	else if (OUTPUT_FILENAME == key)
		configuration.setOutputFilename(value);
	else if (IGNORE_DEFAULT_LOG == key)
		useDefault	= false;
	else if (COMMENT_FLAG == key && !value.empty())
		configuration.setCommentFlag(value);
	else if (ELIDE_INSTRUCTIONS == key)
		configuration.setElisionFlag();
	else if (SIMPLE_TYPES == key)
		configuration.clearWriteComplexTypes();
	else if (COMPLEX_TYPES == key)
		configuration.setWriteComplexTypes();
	else if (DRAW_PACKAGES == key)
		configuration.setDrawPackages();
	else if (DRAW_FULLY_QUALIFIED_NAMES == key)
		configuration.clearDrawPackages();
	else if (DRAW_COMMENTS == key)
		configuration.setDrawComments();
	else if (INCLUDE_LOCATION_COMMENTS == key)
		configuration.setDrawLocationComments();
	else if (INCLUDE_CALL_LOCATION_COMMENTS == key)
		configuration.setDrawCallLocationComments();
	else if (INCLUDE_BLOCK_LOCATION_COMMENTS == key)
		configuration.setDrawBlockLocationComments();
	else if (INCLUDE_TYPEDEF_COMMENTS == key)
		configuration.setDrawTypedefComments();
	else if (DRAW_STD == key)
		configuration.setDrawSTD();
	else if (DRAW_GNU_CXX == key)
		configuration.setDrawGNUCXX();
	else if (SUPPRESS_COMMENT_FLAGS == key)
		configuration.setCommentFlagSuppression();
	else if (CANONICAL_LOCATION == key)
		configuration.setCanonicalLocations();
	else if (FILE_LOCATION == key)
		configuration.setFileOnlyLocations();
	else if (ONLY_FULL_DEFINITION_LOC == key)
		configuration.setFullDefinitionLocation();
	else if (OMIT_LOCATION_LINE == key)
		configuration.setOmitLocationLine();
	else if (QUALIFY_EXPR_CALLEES == key)
		configuration.setQualifyExprCallees();
	else if (SIMPLE_SEQUENCE_OBJECTS == key)
		configuration.setSimpleSequenceObjects();
	else if (SEQUENCE_OBJECT_TEMPLATES == key)
		configuration.setSequenceObjectTemplates();
	else if (ENABLE_AUTONUMBER == key)
		configuration.setEnableAutonumber();
	else if (HIDE_DEPENDENCIES == key)
		configuration.setHideDependencies();
	else if (OPERATION_TEMPLATES == key)
		configuration.setOperationTemplates();
	else if (OPERATION_PARAMETERS == key)
		configuration.setOperationParameters();
	else if (OPERATION_NAMES == key)
		configuration.setOperationNames();
	else if (OPERATION_QUALIFY_PARAMETERS == key)
		configuration.setOperationQualifyParameters();
	else if (SKIP_STD_OBJECTS == key)
		configuration.setSkipSTDObjects();
	else if (PUBLIC_ONLY == key)
		configuration.setPublicOnly();
	else
		return false;

#if (0)
	if (useDefault)
	{
		log4cxx::AppenderPtr consoleAppender(new log4cxx::ConsoleAppender(log4cxx::LayoutPtr(new log4cxx::SimpleLayout())));
		log4cxx::helpers::Pool	p;
		consoleAppender->activateOptions(p);
		log4cxx::BasicConfigurator::configure(consoleAppender);
		log4cxx::DefaultConfigurator::configure();
		log4cxx::Logger::getRootLogger()->setLevel(log4cxx::Level::getTrace());
//		log4cxx::Logger::getRootLogger()->addAppender(consoleAppender);
	}
#endif

	return true;
}

//
// It's truly maddening that there is no way to pass data to the ASTVisitor or to retrieve data from the ASTVIsitor, either
// while it is running or after it is completed, than to misuse a global variable or Singleton.
//
static TreeParserVisitor *	m_visitor(nullptr);

void setGlobalVisitor(TreeParserVisitor * visitor)
{
	m_visitor	= visitor;
}

TreeParserVisitor * getGlobalVisitor(void)
{
	return m_visitor;
}

int main(int argc, const char **argv)
{
	int		i(0);
	UMLConfig	configuration;

	//
	// Test for cppuml arguments at beginning of command line.
	//
	for (i = 1; i < argc && process_argument(std::string(argv[i])); i++)
		;

	//
	// Remove processed cppuml arguments from argv.
	//
	for (int j = 1, k = i; k < argc; j++, k++)
		argv[j]	= argv[k];

	//
	// Reduce argument count by number of removed arguments.
	//
	argc	-= i - 1;

	llvm::InitLLVM				myLLVM(argc, argv);
	llvm::cl::OptionCategory		category("cppuml options");
	llvm::Expected<clang::tooling::CommonOptionsParser>
	  clangOptions(clang::tooling::CommonOptionsParser::create(argc, argv, category));
	clang::tooling::ClangTool		tool(clangOptions->getCompilations(), clangOptions->getSourcePathList());
	std::unique_ptr<clang::tooling::FrontendActionFactory>
	  factory(clang::tooling::newFrontendActionFactory<TreeParserAction>());
	TreeParserVisitor			visitor;
	UMLExporter				exporter;

	setGlobalVisitor(&visitor);

	int					result(tool.run(factory.get()));

	setGlobalVisitor(nullptr);
	visitor.resolveGeneralizations();
	exporter.writeUML(configuration, visitor.getNamespaces(), visitor.getClasses());
}
