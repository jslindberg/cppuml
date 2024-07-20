// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 
// Program:  PlantUML-Generation Plugin
// File:     Plugin entry point and argument processing
// Date:     08 July 2023
// Author:   J. S. Lindberg
// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 

#include "UMLConfig.h"
#include "TreeParser.h"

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

#include <iostream>
#include <cstring>

const std::string	DIAGRAM_KEY("--diagram");
const std::string	TARGET_CLASS_KEY("--class");
const std::string	TARGET_FUNCTION_KEY("--function");
const std::string	EXCLUDE_CLASS_KEY("--xclass");
const std::string	EXCLUDE_FUNCTION_KEY("--xfunction");
const std::string	IGNORE_DEFAULT_LOG("--use-log-config");
const std::string	VERSION("1.0");
#if (0)
const std::string	HELP_STRING("Arguments:"
-  "\n\t-fplugin-arg-" + PLUGIN_NAME + "-" + DIAGRAM_KEY + "=<type[,type]> # Comma- or space- separated list of diagram types to generate\n"
  "\n\t-fplugin-arg-" + PLUGIN_NAME + "-" + TARGET_CLASS_KEY + "=<class[,class]> # List of classes to focus diagram"
  "\n\t-fplugin-arg-" + PLUGIN_NAME + "-" + TARGET_FUNCTION_KEY + "=<function[,function]> # List of functions to begin sequences"
  "\n\t-fplugin-arg-" + PLUGIN_NAME + "-" + EXCLUDE_CLASS_KEY + "=<class[,class]> # List of classes to exclude from sequence diagram"
  "\n\t-fplugin-arg-" + PLUGIN_NAME + "-" + EXCLUDE_FUNCTION_KEY + "=<function[,function]> # List of functions to exclude from sequence diagram"
  "\n\t-fplugin-arg-" + PLUGIN_NAME + "-" + IGNORE_DEFAULT_LOG + " # Ignore the builtin logger configuration and use the log4cxx config file.");
#endif


template <class ArgFunc>
void iterateArgString(const std::string & s, ArgFunc func)
{
	static const std::string	delim(", ");

	for (auto begin = s.begin(), end = s.begin(); begin != s.end(); end++)
		if (end == s.end() || delim.find_first_of(*end) != std::string::npos)
		{
			std::string	substring(begin, end);

			if (!substring.empty())
				func(substring);

			begin	= end;

			if (begin != s.end())
				begin++;
		}
}

//
// Interprets arguments of the form -<key>=<value>
//
bool process_argument(const std::string & arg)
{
	UMLConfig		configuration;
	bool			useDefault(true);
	std::string::size_type	equalSign(arg.find_first_of("="));

	if (equalSign == std::string::npos)
		return false;

	std::string	key(arg.substr(0, equalSign));
	std::string	value(arg.substr(equalSign + 1));

	if (DIAGRAM_KEY == key)
	{
		iterateArgString(value, [& configuration] (const std::string & v)
		{
			if (!configuration.addDiagram(v))
			{
				std::cerr << "Invalid UML Document type \"" << v << "\" specified." << std::endl;
			}
			else
				std::cout << "Generating diagram type " << v << std::endl;
		} );
	}
	else if (TARGET_CLASS_KEY == key)
		iterateArgString(value, [& configuration] (const std::string & v)
		{
			configuration.addTargetClass(v);

			std::cout << "Focusing diagrams on class \"" << v << "\"." << std::endl;
		} );
	else if (TARGET_FUNCTION_KEY == key)
		iterateArgString(value, [& configuration] (const std::string & v)
		{
			configuration.addTargetFunction(v);

			std::cout << "Focusing sequence diagrams on function \"" << v << "\"." << std::endl;
		} );
	else if (EXCLUDE_CLASS_KEY == key)
		iterateArgString(value, [& configuration] (const std::string & v)
		{
			configuration.addExcludeClass(v);

			std::cout << "Excluding class \"" << v << "\" from sequence diagrams." << std::endl;
		} );
	else if (EXCLUDE_FUNCTION_KEY == key)
		iterateArgString(value, [& configuration] (const std::string & v)
		{
			configuration.addExcludeFunction(v);

			std::cout << "Excluding function \"" << v << "\" from sequence diagrams." << std::endl;
		} );
	else if (IGNORE_DEFAULT_LOG == key)
		useDefault	= false;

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

	llvm::cl::OptionCategory		category("");
	llvm::Expected<clang::tooling::CommonOptionsParser>
	  clangOptions(clang::tooling::CommonOptionsParser::create(argc, argv, category));
	clang::tooling::ClangTool		tool(clangOptions->getCompilations(), clangOptions->getSourcePathList());
	std::unique_ptr<clang::tooling::FrontendActionFactory>
	  factory(clang::tooling::newFrontendActionFactory<TreeParserAction>());
	TreeParserVisitor			visitor;

	setGlobalVisitor(&visitor);

	int					result(tool.run(factory.get()));

	setGlobalVisitor(nullptr);
}
