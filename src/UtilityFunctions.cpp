// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 
// Program:  PlantUML-Generation Plugin
// File:     Standalone utility functions
// Date:     01 August 2024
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

#include "UtilityFunctions.h"

#include <NamedElement.h>
#include <Package.h>
#include <Class.h>
#include <Operation.h>
#include <TemplateParameterSubstitution.h>
#include <TemplateableElement.h>
#include <TemplateBinding.h>

#include <clang/AST/Decl.h>
#include <clang/AST/DeclCXX.h>

#include <sstream>
#include <cctype>
#include <map>
#include <algorithm>
#include <regex>

const std::string	COMMENT_START("-- Source Locations --");
const std::string	TYPEDEF_COMMENT_START("-- Typedefs --");
const std::string	VIRTUAL_POINTER_CALL_COMMENT_START("-- Virtual Pointer Call --");

struct QualifiedNameCacheEntry
{
	std::string					value;
	std::string					localName;
	const UML::CommonStructure::NamedElement *	owner;
	std::string					ownerQualifiedName;
};

void buildQualifiedName(std::stringstream & stream,
  const std::shared_ptr<const UML::CommonStructure::NamedElement> element,
  const std::string & separator)
{
	std::shared_ptr<UML::CommonStructure::NamedElement>
	  owner(std::dynamic_pointer_cast<UML::CommonStructure::NamedElement>(element->getOwner()));
	std::string						cleanName;

	cleanName.reserve(element->getName().size());
	std::for_each(element->getName().begin(), element->getName().end(),
	  [& cleanName]
	  (const std::string::value_type & c) { return std::isspace(c) ? cleanName.push_back('_') : cleanName.push_back(c); });

	if (owner && !owner->getName().empty())
	{
		buildQualifiedName(stream, owner, separator);
		stream << separator << cleanName;
	}
	else
		stream << cleanName;
}

std::string buildQualifiedName(const std::shared_ptr<const UML::CommonStructure::NamedElement> element)
{
	static const std::string							colons("::");
	static std::map<const UML::CommonStructure::NamedElement *, QualifiedNameCacheEntry>	cache;
	auto										cachedValue(cache.find(element.get()));
	std::shared_ptr<const UML::CommonStructure::NamedElement>			owner
	  (std::dynamic_pointer_cast<const UML::CommonStructure::NamedElement>(element->getOwner()));
	const std::string								ownerQualifiedName
	  (owner && !owner->getName().empty() ? buildQualifiedName(owner) : "");

	if (cachedValue != cache.end() &&
	  cachedValue->second.localName == element->getName() &&
	  cachedValue->second.owner == owner.get() &&
	  cachedValue->second.ownerQualifiedName == ownerQualifiedName)
		return cachedValue->second.value;

	std::stringstream	stream;

	buildQualifiedName(stream, element, colons);

	cache[element.get()]	=
	  {
		stream.str(),
		element->getName(),
		owner.get(),
		ownerQualifiedName
	  };

	return stream.str();
}

//
// This function is necessary to consistently develop reference qualified names for "normal" class definitions
// and also class definitions that appear inside of function definitions.  The latter are not referencible outside
// of those functions, but need to be consistently managed in this documentary context.
//
std::string getPseudoQualifiedName(const clang::NamedDecl * decl)
{
	std::vector<std::string> parts;

	const clang::DeclContext *	ctx = decl->getDeclContext();

	while (ctx)
	{
		if (const auto * named = dyn_cast<clang::NamedDecl>(ctx))
		{
			std::string name = named->getNameAsString();

			if (!name.empty())
			{
				if (const auto * function = dyn_cast<clang::FunctionDecl>(ctx))
					parts.push_back(name + "()");
				else
					parts.push_back(name);

			}
			else if (isa<clang::FunctionDecl>(named))
			{
				// Anonymous or unnamed function context
				parts.push_back("<anonymous func>");
			}
		}

		ctx = ctx->getParent();
	}

	std::reverse(parts.begin(), parts.end());

	std::string	fullName;

	for (const auto & p : parts)
	{
		fullName	+= p + "::";
	}

	fullName	+= decl->getNameAsString();

	return fullName;
}

std::string getPseudoQualifiedFunctionName(const clang::FunctionDecl * functionDecl)
{
	if (!functionDecl)
		return std::string();

	std::string	functionName(getPseudoQualifiedName(functionDecl));
	std::size_t	templateStart(functionName.find('<'));

	if (templateStart != std::string::npos)
		functionName	= functionName.substr(0, templateStart);

	return functionName;
}

std::string buildAlias(const std::shared_ptr<const UML::CommonStructure::NamedElement> element)
{
	static const std::string							underscore("_");
	static std::map<const UML::CommonStructure::NamedElement *, QualifiedNameCacheEntry>	cache;
	auto										cachedValue(cache.find(element.get()));
	std::shared_ptr<const UML::CommonStructure::NamedElement>			owner
	  (std::dynamic_pointer_cast<const UML::CommonStructure::NamedElement>(element->getOwner()));
	const std::string								ownerQualifiedName
	  (owner && !owner->getName().empty() ? buildQualifiedName(owner) : "");

	if (cachedValue != cache.end() &&
	  cachedValue->second.localName == element->getName() &&
	  cachedValue->second.owner == owner.get() &&
	  cachedValue->second.ownerQualifiedName == ownerQualifiedName)
		return cachedValue->second.value;

	std::stringstream	stream;

	buildQualifiedName(stream, element, underscore);

	std::shared_ptr<const UML::CommonStructure::TemplateableElement>
	  templateableElement(std::dynamic_pointer_cast<const UML::CommonStructure::TemplateableElement>(element));

	if (templateableElement)
	{
		for (const std::shared_ptr<UML::CommonStructure::TemplateBinding> tb : templateableElement->getTemplateBinding())
			for (const std::shared_ptr<UML::CommonStructure::TemplateParameterSubstitution> tps :
			  tb->getParameterSubstitution())
			{
				const std::shared_ptr<UML::CommonStructure::NamedElement>	ownedActual
				  (std::dynamic_pointer_cast<UML::CommonStructure::NamedElement>(tps->getOwnedActual()));

				if (ownedActual)
					stream << "_" << buildAlias(ownedActual);
			}
		}

	std::string	modString;

	modString.reserve(stream.str().size() + 1);

	for (std::string::value_type c : stream.str())
		modString += ((std::isalnum(c) || c == '_') ? c : '_');

	cache[element.get()]	=
	  {
		modString,
		element->getName(),
		owner.get(),
		ownerQualifiedName
	  };

	return modString;
}

std::vector<std::string> buildNameStringVector(const std::string & qualifiedName)
{
	std::vector<std::string>	parts;

	for (std::string::size_type startPos = 0, endPos = qualifiedName.find("::");
	  startPos != std::string::npos;
	  )
		if (endPos == std::string::npos)
		{
			parts.push_back(qualifiedName.substr(startPos, endPos));
			startPos	= endPos;
		}
		else
		{
			parts.push_back(qualifiedName.substr(startPos, endPos - startPos));
			startPos	= endPos + 2;
			endPos = qualifiedName.find("::", startPos);
		}

	return parts;
}

std::string sanitizePlantUMLNoteBody(const std::string & body)
{
	static const std::regex	endNotePattern("^\\s*end\\s+note\\s*$", std::regex_constants::icase);
	std::stringstream	sanitized;
	std::size_t		lineStart(0);

	while (lineStart < body.size())
	{
		const std::size_t	lineEnd(body.find('\n', lineStart));
		const bool		hasNewline(lineEnd != std::string::npos);
		const std::size_t	lineLength((hasNewline ? lineEnd : body.size()) - lineStart);
		const std::string	line(body.substr(lineStart, lineLength));

		if (std::regex_match(line, endNotePattern))
			sanitized << "end_note";
		else
			sanitized << line;

		if (hasNewline)
			sanitized << '\n';

		lineStart	= hasNewline ? lineEnd + 1 : body.size();
	}

	return sanitized.str();
}

std::string flattenPlantUMLLineText(const std::string & text)
{
	static const std::regex	newlinePattern("\\r\\n|[\\r\\n]+");

	return std::regex_replace(text, newlinePattern, " ");
}

std::string buildEnclosingPackagesRecursion(std::stringstream & stream,
  const std::shared_ptr<const UML::CommonStructure::NamedElement> element)
{
	static const std::string	opening("package ");

	std::shared_ptr<UML::CommonStructure::NamedElement>
	  owner(std::dynamic_pointer_cast<UML::CommonStructure::NamedElement>(element->getOwner()));

	if (owner && !owner->getName().empty())
	{
		std::string	indent(buildEnclosingPackagesRecursion(stream, owner));

		if (std::dynamic_pointer_cast<const UML::Packages::Package>(element))
		{
			stream << indent << opening << "\"" << element->getName() << "\" as " << buildAlias(element) << " {\n";
			return indent + "\t";
		}
		else
			return indent;
	}
	else
	{
		if (std::dynamic_pointer_cast<const UML::Packages::Package>(element))
		{
			stream << opening << "\"" << element->getName() << "\" as " << buildAlias(element) << " {\n";
			return "\t";
		}
		else
			return "";
	}
}

std::tuple<std::string, std::string> buildEnclosingPackages(const std::shared_ptr<const UML::CommonStructure::NamedElement> element)
{
	std::stringstream	stream;
	std::string		indent(buildEnclosingPackagesRecursion(stream, element));

	return std::make_tuple(stream.str(), indent);
}

void buildPackageClose(std::stringstream & stream,
  const std::shared_ptr<const UML::CommonStructure::NamedElement> element,
  std::string indent)
{
	std::shared_ptr<UML::CommonStructure::NamedElement>
	  owner(std::dynamic_pointer_cast<UML::CommonStructure::NamedElement>(element->getOwner()));

	if (std::dynamic_pointer_cast<const UML::Packages::Package>(element))
	{
		if (owner && !owner->getName().empty())
			buildPackageClose(stream, owner, indent + "\t");

		stream << indent << "}\n";
	}
	else if (owner && !owner->getName().empty())
		buildPackageClose(stream, owner, indent);
}

std::string buildPackageClose(const std::shared_ptr<const UML::CommonStructure::NamedElement> element)
{
	std::stringstream	stream;

	buildPackageClose(stream, element, "");

	return stream.str();
}

bool isPureVirtual(const std::shared_ptr<const UML::StructuredClassifiers::Class> c)
{
	std::string	constructorName(c->getName());
	std::string	destructorName("~" + constructorName);

	for (const std::shared_ptr<UML::Classification::Operation> op : c->getOwnedOperation())
		if (op->getName() == constructorName || op->getName() == destructorName || op->getName() == "operator=")
		{
		}
		else if (!op->getIsAbstract())
			return false;

	return true;
}

bool isAbstract(const std::shared_ptr<const UML::StructuredClassifiers::Class> c)
{
	std::string	constructorName(c->getName());
	std::string	destructorName("~" + constructorName);

	for (const std::shared_ptr<UML::Classification::Operation> op : c->getOwnedOperation())
		if (op->getName() == constructorName || op->getName() == destructorName || op->getName() == "operator=")
		{
		}
		else if (op->getIsAbstract())
			return true;

	return false;
}
