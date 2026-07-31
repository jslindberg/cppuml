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
#include "NameIdentity.h"

#include <NamedElement.h>
#include <Package.h>
#include <Class.h>
#include <Generalization.h>
#include <Operation.h>

#include <regex>
#include <sstream>
#include <unordered_map>
#include <unordered_set>

const std::string	COMMENT_START("-- Source Locations --");
const std::string	TYPEDEF_COMMENT_START("-- Typedefs --");
const std::string	VIRTUAL_POINTER_CALL_COMMENT_START("-- Virtual Pointer Call --");

namespace
{
struct ClassKindCacheKey
{
	const UML::StructuredClassifiers::Class *	type;
	bool						publicMethodsOnlyForAbstractness;

	bool operator==(const ClassKindCacheKey & other) const = default;
};

struct ClassKindCacheKeyHash
{
	std::size_t operator()(const ClassKindCacheKey & key) const
	{
		return std::hash<const void *>()(key.type) ^ (static_cast<std::size_t>(key.publicMethodsOnlyForAbstractness) << 1U);
	}
};

struct ClassClassificationData
{
	ClassKind		kind = ClassKind::Concrete;
	std::set<std::string>	requiredAbstracts;
	std::set<std::string>	implementedOperations;
	bool			hasAnyImplementation = false;
	bool			isComplete = false;
};

using ClassificationCache = std::unordered_map<ClassKindCacheKey, ClassClassificationData, ClassKindCacheKeyHash>;
using ActiveSet = std::unordered_set<ClassKindCacheKey, ClassKindCacheKeyHash>;

bool isSpecialMemberOperation(const UML::Classification::Operation & operation,
  const UML::StructuredClassifiers::Class & owningClass)
{
	const std::string constructorName(owningClass.getName());
	const std::string destructorName("~" + constructorName);

	return operation.getName() == constructorName || operation.getName() == destructorName || operation.getName() == "operator=";
}

ClassClassificationData classifyClassKindRecursive(const std::shared_ptr<const UML::StructuredClassifiers::Class> & c,
  bool publicMethodsOnlyForAbstractness,
  ClassificationCache & cache,
  ActiveSet & active)
{
	if (!c)
		return {};

	const ClassKindCacheKey cacheKey{c.get(), publicMethodsOnlyForAbstractness};

	if (auto found = cache.find(cacheKey); found != cache.end() && found->second.isComplete)
		return found->second;

	if (!active.insert(cacheKey).second)
		return {};

	ClassClassificationData result;

	for (const std::shared_ptr<const UML::Classification::Generalization> & generalization : c->getGeneralization())
	{
		const std::shared_ptr<const UML::StructuredClassifiers::Class> generalClass(
		  std::dynamic_pointer_cast<const UML::StructuredClassifiers::Class>(generalization->getGeneral()));

		if (!generalClass)
			continue;

		const ClassClassificationData parentData(
		  classifyClassKindRecursive(generalClass, publicMethodsOnlyForAbstractness, cache, active));

		result.requiredAbstracts.insert(parentData.requiredAbstracts.begin(), parentData.requiredAbstracts.end());
		result.implementedOperations.insert(parentData.implementedOperations.begin(), parentData.implementedOperations.end());
		result.hasAnyImplementation = result.hasAnyImplementation || parentData.hasAnyImplementation;
	}

	for (const std::shared_ptr<UML::Classification::Operation> & operation : c->getOwnedOperation())
	{
		if (!operation || isSpecialMemberOperation(*operation, *c))
			continue;

		const std::string signature(buildOperationSignatureKey(*operation));

		if (operation->getIsAbstract())
			result.requiredAbstracts.insert(signature);
		else
		{
			result.implementedOperations.insert(signature);

			if (!publicMethodsOnlyForAbstractness || operation->getVisibility() == UML::CommonStructure::PUBLIC)
				result.hasAnyImplementation = true;
		}
	}

	for (const std::string & signature : result.implementedOperations)
		result.requiredAbstracts.erase(signature);

	if (result.requiredAbstracts.empty())
		result.kind = ClassKind::Concrete;
	else if (result.hasAnyImplementation)
		result.kind = ClassKind::Abstract;
	else
		result.kind = ClassKind::Interface;

	result.isComplete = true;
	cache[cacheKey] = result;
	active.erase(cacheKey);

	return result;
}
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

namespace
{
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

ClassKind classifyClassKind(const std::shared_ptr<const UML::StructuredClassifiers::Class> c,
  bool publicMethodsOnlyForAbstractness)
{
	static ClassificationCache	cache;
	ActiveSet			active;

	return classifyClassKindRecursive(c, publicMethodsOnlyForAbstractness, cache, active).kind;
}

bool isPureVirtual(const std::shared_ptr<const UML::StructuredClassifiers::Class> c,
  bool publicMethodsOnlyForAbstractness)
{
	return classifyClassKind(c, publicMethodsOnlyForAbstractness) == ClassKind::Interface;
}

bool isAbstract(const std::shared_ptr<const UML::StructuredClassifiers::Class> c,
  bool publicMethodsOnlyForAbstractness)
{
	return classifyClassKind(c, publicMethodsOnlyForAbstractness) == ClassKind::Abstract;
}
