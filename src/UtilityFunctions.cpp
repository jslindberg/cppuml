// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 
// Program:  PlantUML-Generation Plugin
// File:     Standalone utility functions
// Date:     01 August 2024
// Author:   J. S. Lindberg
// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 

#include "UtilityFunctions.h"

#include <NamedElement.h>
#include <Package.h>
#include <Class.h>
#include <Operation.h>
#include <TemplateParameterSubstitution.h>
#include <TemplateableElement.h>
#include <TemplateBinding.h>

#include <sstream>
#include <cctype>
#include <map>
#include <algorithm>

const std::string	COMMENT_START("-- Source Locations --");
const std::string	TYPEDEF_COMMENT_START("-- Typedefs --");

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
	static std::map<const UML::CommonStructure::NamedElement *, std::string>	cache;
	std::map<const UML::CommonStructure::NamedElement *, std::string>::iterator	cachedValue(cache.find(element.get()));

	if (cachedValue != cache.end())
		return cachedValue->second;

	std::stringstream	stream;

	buildQualifiedName(stream, element, colons);

	cache[element.get()]	= stream.str();

	return stream.str();
}

std::string buildAlias(const std::shared_ptr<const UML::CommonStructure::NamedElement> element)
{
	static const std::string							underscore("_");
	static std::map<const UML::CommonStructure::NamedElement *, std::string>	cache;
	std::map<const UML::CommonStructure::NamedElement *, std::string>::iterator	cachedValue(cache.find(element.get()));

	if (cachedValue != cache.end())
		return cachedValue->second;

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

	std::string &	modString(cache[element.get()]);

	modString.reserve(stream.str().size() + 1);

	for (std::string::value_type c : stream.str())
		modString += ((std::isalnum(c) || c == '_') ? c : '_');

	return modString;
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
			stream << indent << opening << element->getName() << " {\n";
			return indent + "\t";
		}
		else
			return indent;
	}
	else
	{
		if (std::dynamic_pointer_cast<const UML::Packages::Package>(element))
		{
			stream << opening << element->getName() << " {\n";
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
