// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / /
// Program:  PlantUML-Generation Plugin
// File:     Shared template parsing helper definitions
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

#include "TreeParserTemplate.h"

#include "TreeParser.h"
#include "TreeParserType.h"
#include "UMLImplementations.h"

#include <DataType.h>

#include <clang/AST/Decl.h>			// for NamedDecl, DeclContext, FunctionDecl, NonTypeTemplateParmDecl
#include <clang/AST/DeclCXX.h>			// for CXXRecordDecl, ClassTemplateDecl, FunctionTemplateDecl, TemplateTypeParmDecl
#include <clang/Lex/Lexer.h>			// for Lexer

using namespace TreeParserType;

namespace
{
void collectEnclosingTemplateParameterLists(const clang::DeclContext * dc,
  std::vector<const clang::TemplateParameterList *> & out)
{
	if (!dc)
		return;

	collectEnclosingTemplateParameterLists(dc->getParent(), out);

	if (const clang::CXXRecordDecl * record = clang::dyn_cast<clang::CXXRecordDecl>(dc))
	{
		if (const clang::ClassTemplateDecl * ctd = record->getDescribedClassTemplate())
			out.push_back(ctd->getTemplateParameters());
	}
	else if (const clang::FunctionDecl * func = clang::dyn_cast<clang::FunctionDecl>(dc))
	{
		if (const clang::FunctionTemplateDecl * ftd = func->getDescribedFunctionTemplate())
			out.push_back(ftd->getTemplateParameters());
	}
}
}

namespace TreeParserTemplate
{

void collectTemplateParameterLists(const clang::ClassTemplateDecl * decl,
  std::vector<const clang::TemplateParameterList *> & out)
{
	if (!decl)
		return;

	decl = decl->getCanonicalDecl();

	collectEnclosingTemplateParameterLists(decl->getDeclContext(), out);

	if (decl->getTemplateParameters())
		out.push_back(decl->getTemplateParameters());
}

void collectTemplateParameterLists(const clang::FunctionTemplateDecl * decl,
  std::vector<const clang::TemplateParameterList *> & out)
{
	if (!decl)
		return;

	decl = decl->getCanonicalDecl();

	collectEnclosingTemplateParameterLists(decl->getDeclContext(), out);

	if (decl->getTemplateParameters())
		out.push_back(decl->getTemplateParameters());
}

std::shared_ptr<UML::Classification::Property> buildTemplateParameterElement(const clang::NamedDecl * parameter,
  std::shared_ptr<TemplateParameterImpl> umlTemplateParameter,
  TreeParserVisitor * treeParser)
{
	std::shared_ptr<UML::Classification::Property>
	  parameteredElement(std::make_shared<UML::Classification::Property>());

	if (const clang::TemplateTypeParmDecl * typeParameter = clang::dyn_cast<clang::TemplateTypeParmDecl>(parameter))
	{
		std::string name(typeParameter->getNameAsString());
		std::shared_ptr<UML::CommonStructure::Type> defaultType;
		std::string defaultTypeName;

		if (typeParameter->hasDefaultArgument())
		{
			const clang::TemplateArgumentLoc defaultArgument(typeParameter->getDefaultArgument());

			if (defaultArgument.getArgument().getKind() == clang::TemplateArgument::Type)
			{
				auto [parsedDefaultType, parsedDefaultTypeName, defaultCardinality] =
				  buildType(defaultArgument.getArgument().getAsType(),
				    std::shared_ptr<UML::CommonStructure::Type>(), treeParser);

				(void )defaultCardinality;
				defaultType = parsedDefaultType;
				defaultTypeName = parsedDefaultTypeName;

				if (defaultType)
					umlTemplateParameter->setDefaultKW(defaultType);
			}
			else
			{
				std::string defaultName("<default>");

				if (treeParser && treeParser->getContext())
				{
					clang::CharSourceRange range(clang::Lexer::getAsCharRange(defaultArgument.getSourceRange(),
					  treeParser->getContext()->getSourceManager(),
					  clang::LangOptions()));
					std::string text(clang::Lexer::getSourceText(range,
					  treeParser->getContext()->getSourceManager(),
					  clang::LangOptions()).str());

					if (!text.empty())
						defaultName = text;
				}

				std::shared_ptr<UML::SimpleClassifiers::DataType>
				  defaultValue(std::make_shared<UML::SimpleClassifiers::DataType>());

				defaultValue->setName(defaultName);
				umlTemplateParameter->setDefaultKW(defaultValue);
			}
		}

		if (name.empty() && !defaultTypeName.empty())
			name = defaultTypeName;

		if (name.empty() && treeParser && treeParser->getContext())
		{
			clang::CharSourceRange range(clang::Lexer::getAsCharRange(typeParameter->getSourceRange(),
			  treeParser->getContext()->getSourceManager(),
			  clang::LangOptions()));
			std::string text(clang::Lexer::getSourceText(range,
			  treeParser->getContext()->getSourceManager(),
			  clang::LangOptions()).str());

			if (!text.empty())
				name = text;
		}

		if (name.empty())
			name = (typeParameter->wasDeclaredWithTypename() ? "typename" : "class");

		if (typeParameter->isParameterPack() && !name.ends_with("..."))
			name += "...";

		parameteredElement->setName(name);
		parameteredElement->setType(makeSimpleType("typename"));
	}
	else if (const clang::NonTypeTemplateParmDecl * nonTypeParameter =
	  clang::dyn_cast<clang::NonTypeTemplateParmDecl>(parameter))
	{
		std::string name(nonTypeParameter->getNameAsString());

		if (name.empty())
			name = "value";

		if (nonTypeParameter->isParameterPack())
			name += "...";

		parameteredElement->setName(name);

		if (!nonTypeParameter->getType().isNull())
		{
			auto [parameterType, parameterTypeName, parameterCardinality] =
			  buildType(nonTypeParameter->getType(), std::shared_ptr<UML::CommonStructure::Type>(), treeParser);

			(void )parameterTypeName;
			(void )parameterCardinality;

			if (parameterType)
				parameteredElement->setType(parameterType);
		}
	}
	else if (const clang::TemplateTemplateParmDecl * templateParameter =
	  clang::dyn_cast<clang::TemplateTemplateParmDecl>(parameter))
	{
		std::string name(templateParameter->getNameAsString());

		if (name.empty())
			name = "template";

		if (templateParameter->isParameterPack())
			name += "...";

		parameteredElement->setName(name);
		parameteredElement->setType(makeSimpleType("template"));
	}
	else
	{
		std::string name(parameter->getNameAsString());

		parameteredElement->setName(!name.empty() ? name : "_");
	}

	return parameteredElement;
}

} // namespace TreeParserTemplate
