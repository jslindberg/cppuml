// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 
// Program:  PlantUML-Generation Plugin
// File:     Standalone utility functions
// Date:     28 July 2024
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
#ifndef UTILITYFUNCTIONS_H
#define UTILITYFUNCTIONS_H

#include <memory>
#include <ranges>
#include <string>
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
	class FunctionDecl;
}

const std::string	UTILITY_CLASS_LABEL("<utility_function>");
const std::string	OPERATOR_CLASS_LABEL("<operator_overload>");

//
// The argument parser accepts arguments that may be parameterized by a comma-separate list.
// This function extracts each of the parameters in the list.
//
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

//
// Reconstruct a '::'-separated fully qualified name for element by walking up its chain of
// owning namespaces.
//
extern std::string buildQualifiedName(const std::shared_ptr<const UML::CommonStructure::NamedElement> element);
//
// Reconstruct a '_'-separated fully qualified name for element by walking up its chain of
// owning namespaces.  This function is used for providing "machine readable" reference names
// in the PlantUML where a proper fully-qualified name would not be permitted.
//
extern std::string buildAlias(const std::shared_ptr<const UML::CommonStructure::NamedElement> element);
//
// Generate the PlantUML syntax to wrap element in PlantUML package references.  The return
// values of buildEnclosingPackages contain the package statements and the final indentation
// level that element's PlantUML definition should be written at.  The return value from
// buildPackageClose contains the closing braces for the package statements.
//
extern std::tuple<std::string, std::string>	// package opening, class indentation
  buildEnclosingPackages(const std::shared_ptr<const UML::CommonStructure::NamedElement> element);
extern std::string buildPackageClose(const std::shared_ptr<const UML::CommonStructure::NamedElement> element);

extern const std::string	COMMENT_START;
extern const std::string	TYPEDEF_COMMENT_START;
extern const std::string	VIRTUAL_POINTER_CALL_COMMENT_START;

	//
	// True if all operations on the class other than constructors and destructors have the IsAbstract property set.
	// Also true if there are no operations.
	//
extern bool isPureVirtual(const std::shared_ptr<const UML::StructuredClassifiers::Class> c);
	//
	// True if any operation on the class has the IsAbstract property set.
	//
extern bool isAbstract(const std::shared_ptr<const UML::StructuredClassifiers::Class> c);

//
// This function builds non-standard qualified names that may contain "namespaces" such as
// enclosing functions.
//
extern std::string		getPseudoQualifiedName(const clang::NamedDecl * decl);
extern std::string		getPseudoQualifiedFunctionName(const clang::FunctionDecl * functionDecl);
//
// Convert a '::'-separate name string into a vector of strings containing the parts of the name.
//
extern std::vector<std::string>	buildNameStringVector(const std::string & qualifiedName);
//
// Replace note terminator lines in user-controlled text so they remain inert when emitted inside
// PlantUML note blocks.
//
extern std::string sanitizePlantUMLNoteBody(const std::string & body);
//
// Collapse physical line breaks in user-controlled text so exported PlantUML labels stay on one line.
//
extern std::string flattenPlantUMLLineText(const std::string & text);

#endif // UTILITYFUNCTIONS_H
