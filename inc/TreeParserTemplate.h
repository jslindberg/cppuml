// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / /
// Program:  PlantUML-Generation Plugin
// File:     Shared template parsing helpers
// Date:     25 April 2026
// Author:   J. S. Lindberg via Codex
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
#ifndef TREEPARSERTEMPLATE_H
#define TREEPARSERTEMPLATE_H

#include <memory>
#include <vector>

namespace clang
{
	class ClassTemplateDecl;
	class FunctionTemplateDecl;
	class NamedDecl;
	class TemplateParameterList;
}

class TemplateParameterImpl;
class TreeParserVisitor;

namespace UML
{
	namespace Classification
	{
		class Property;
	}
}

namespace TreeParserTemplate
{
	//
	// Collect the complete ordered template parameter lists visible to a class template.
	//
	void collectTemplateParameterLists(const clang::ClassTemplateDecl * decl,
	  std::vector<const clang::TemplateParameterList *> & out);

	//
	// Collect the complete ordered template parameter lists visible to a function template.
	//
	void collectTemplateParameterLists(const clang::FunctionTemplateDecl * decl,
	  std::vector<const clang::TemplateParameterList *> & out);

	//
	// Convert one clang template parameter declaration into the UML Property attached to a TemplateParameter.
	//
	std::shared_ptr<UML::Classification::Property> buildTemplateParameterElement(const clang::NamedDecl * parameter,
	  std::shared_ptr<TemplateParameterImpl> umlTemplateParameter,
	  TreeParserVisitor * treeParser);
}

#endif // TREEPARSERTEMPLATE_H
