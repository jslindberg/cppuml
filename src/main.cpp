// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 
// Program:  PlantUML-Generation Plugin
// File:     Plugin entry point and argument processing
// Date:     08 July 2023
// Author:   J. S. Lindberg
// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 

#include <stdio.h>
#include <ctype.h>
#include <gmp.h>
#include <cstdlib>
#include <gcc-plugin.h>
#include <config.h>
#include <system.h>
#include <coretypes.h>
#include <tree.h>
#include <intl.h>
#include <cpplib.h>
#include <incpath.h>
#include <tm.h>
#include <cp/cp-tree.h>
#include <c-family/c-common.h>
#include <c-family/c-pragma.h>
#include <diagnostic.h>
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <set>

#include "UMLConfig.h"
#include "TreeParser.h"

#include <log4cxx/logger.h>
#include <log4cxx/helpers/pool.h>
#include <log4cxx/basicconfigurator.h>
#include <log4cxx/fileappender.h>
#include <log4cxx/simplelayout.h>
#include <log4cxx/consoleappender.h>

int		plugin_is_GPL_compatible(0);

const std::string	PLUGIN_NAME("cppuml");
const std::string	DIAGRAM_KEY("diagram");
const std::string	TARGET_CLASS_KEY("class");
const std::string	TARGET_FUNCTION_KEY("function");
const std::string	EXCLUDE_CLASS_KEY("xclass");
const std::string	EXCLUDE_FUNCTION_KEY("xfunction");
const std::string	IGNORE_DEFAULT_LOG("use-log-config");
const std::string	VERSION("1.0");
const std::string	HELP_STRING("Arguments:"
  "\n\t-fplugin-arg-" + PLUGIN_NAME + "-" + DIAGRAM_KEY + "=<type[,type]> # Comma- or space- separated list of diagram types to generate\n"
  "\n\t-fplugin-arg-" + PLUGIN_NAME + "-" + TARGET_CLASS_KEY + "=<class[,class]> # List of classes to focus diagram"
  "\n\t-fplugin-arg-" + PLUGIN_NAME + "-" + TARGET_FUNCTION_KEY + "=<function[,function]> # List of functions to begin sequences"
  "\n\t-fplugin-arg-" + PLUGIN_NAME + "-" + EXCLUDE_CLASS_KEY + "=<class[,class]> # List of classes to exclude from sequence diagram"
  "\n\t-fplugin-arg-" + PLUGIN_NAME + "-" + EXCLUDE_FUNCTION_KEY + "=<function[,function]> # List of functions to exclude from sequence diagram"
  "\n\t-fplugin-arg-" + PLUGIN_NAME + "-" + IGNORE_DEFAULT_LOG + " # Ignore the builtin logger configuration and use the log4cxx config file.");

#if (0)	// Possible future pragma stuff
const std::string	UML_PRAGMA("UML");

extern "C" void handle_uml_pragma(cpp_reader *dummy)
{
	if (cfun)
	{
		warning(OPT_Wpragmas, "Warning at %s:%d = %d.",
		  LOCATION_FILE(input_location), LOCATION_LINE(input_location), input_location);
		return;
	}

	tree		name(0);
	cpp_ttype	lexType(pragma_lex(&name));

	if (lexType == CPP_EOF)
	{
	}
	else if (lexType != CPP_NAME)
	{
	}
	else
	{
	}
}

extern "C" void register_pragma_uml(void *event_data, void *data)
{
	c_register_pragma_with_expansion(0, UML_PRAGMA.c_str(), handle_uml_pragma);
}
#endif

extern "C" void warn_plugin_argument(const char * base_name, const char * key, const char * value)
{
	warning(OPT_fplugin_arg_, "Ignoring malformed plugin argument: fplugin-argument-%s-%s%s%s",
	  base_name, key, (value ? "=" : ""), (value ? value : ""));
}

#if (0)
void process_config_argument(char * base_name, char * key, char * value)
{
}
#endif

//void iterateArgString(const std::string & s, void (*func)(const std::string &))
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
// Interprets arguments of the form -fplugin-arg-<base_name>-<key>=<value>
//
int process_argument(char * base_name, char * key, char * value)
{
	if (PLUGIN_NAME != base_name)
		return 0;

	UMLConfig	configuration;
	bool		useDefault(true);

	if (DIAGRAM_KEY == key)
	{
		int	r(0);

		iterateArgString(value, [& configuration, & r] (const std::string & v)
		{
			if (!configuration.addDiagram(v))
			{
				std::cerr << "Invalid UML Document type \"" << v << "\" specified." << std::endl;
				r = 1;
			}

			if (!r)
				std::cout << "Generating diagram type " << v << std::endl;
		} );

		return r;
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

	return 0;
}

extern "C" void gate_callback(void *, void *)
{
	if (errorcount || sorrycount)
		return;

	int r(0);	// Set r=1 if error encountered.

	TreeParser	parser;

//parser.collect(global_namespace);
	parser.collectClassesAndNS(global_namespace);
	parser.listNamespaces();
	parser.listClasses();
	parser.translateClasses();

	if (errorcount || sorrycount)
	{
		std::cerr << "Plugin encountered errors." << std::endl;
		return;
	}

	exit(r);
}

extern "C" int plugin_init(plugin_name_args * info, plugin_gcc_version * ver)
{
	int	r(0);

#if (0)
	std::cerr << "Starting " << info->base_name << " plugin." << std::endl;
	std::cerr << "GCC_VERSION = " << GCC_VERSION << std::endl;
#endif

	for (int i = 0; i < info->argc; i++)
	{
		if (info->argv[i].key)
		{
#if (0)
			if (strncmp(info->argv[i].key, "config", 6) == 0)
				process_config_argument(info->base_name, info->argv[i].key, info->argv[i].value);
			else
#endif
				r += process_argument(info->base_name, info->argv[i].key, info->argv[i].value);
		}
	}

//	register_callback(info->base_name, PLUGIN_PRAGMAS, &register_pragma_uml, 0);
	register_callback(info->base_name, PLUGIN_OVERRIDE_GATE, &gate_callback, 0);
	static plugin_info	infoStrings	= {VERSION.c_str(), HELP_STRING.c_str()};
	register_callback(info->base_name, PLUGIN_INFO, 0, &infoStrings);
	return r;
}
