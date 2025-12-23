// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 
// Program:  PlantUML-Generation Plugin
// File:     Standalone utility functions
// Date:     28 July 2024
// Author:   J. S. Lindberg
// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 
#ifndef UTILITYFUNCTIONS_H
#define UTILITYFUNCTIONS_H

#include <string>
#include <memory>
#include <tuple>
#include <vector>

namespace UML
{
	namespace CommonStructure
	{
		class NamedElement;
	}
	namespace StructuredClassifiers
	{
		class Class;
	}
}

namespace clang
{
	class NamedDecl;
}

const std::string	UTILITY_CLASS_LABEL("<utility_function>");
const std::string	OPERATOR_CLASS_LABEL("<operator_overload>");

template <class ArgFunc>
void iterateArgString(const std::string & s, const std::string & delim, ArgFunc func)
{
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

extern std::string buildQualifiedName(const std::shared_ptr<const UML::CommonStructure::NamedElement> element);
extern std::string buildAlias(const std::shared_ptr<const UML::CommonStructure::NamedElement> element);
extern std::tuple<std::string, std::string>	// package opening, class indentation
  buildEnclosingPackages(const std::shared_ptr<const UML::CommonStructure::NamedElement> element);
extern std::string buildPackageClose(const std::shared_ptr<const UML::CommonStructure::NamedElement> element);

extern const std::string	COMMENT_START;
extern const std::string	TYPEDEF_COMMENT_START;

	//
	// True if all operations on the class other than constructors and destructors have the IsAbstract property set.
	// Also true if there are no operations.
	//
extern bool isPureVirtual(const std::shared_ptr<const UML::StructuredClassifiers::Class> c);
	//
	// True if any operation on the class has the IsAbstract property set.
	//
extern bool isAbstract(const std::shared_ptr<const UML::StructuredClassifiers::Class> c);

extern std::string		getPseudoQualifiedName(const clang::NamedDecl * decl);
extern std::vector<std::string>	buildNameStringVector(const std::string & qualifiedName);

#endif // UTILITYFUNCTIONS_H
