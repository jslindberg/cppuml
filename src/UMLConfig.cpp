// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 
// Program:  PlantUML-Generation Plugin
// File:     Configuration Monostate object
// Date:     15 July 2023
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

#include "UMLConfig.h"
#include "NameIdentity.h"
#include "UtilityFunctions.h"

#include <Element.h>
#include <NamedElement.h>

#include <clang/Basic/SourceLocation.h>
#include <clang/Basic/FileEntry.h>

#include <sstream>
#include <iostream>
#include <algorithm>
#include <limits>
#include <stdexcept>

std::set<std::string>									UMLConfig::m_targetClasses;
std::set<std::string>									UMLConfig::m_targetFunctions;
std::set<std::string>									UMLConfig::m_excludeClasses;
std::set<std::string>									UMLConfig::m_noOperationBlock;
std::set<std::string>									UMLConfig::m_noAttributeBlock;
std::set<DiagramTypes>									UMLConfig::m_generatedTypes;
std::vector<UMLConfig::DiagramDescription>						UMLConfig::m_classDiagrams;
std::vector<UMLConfig::DiagramDescription>						UMLConfig::m_sequenceDiagrams;
std::vector<UMLConfig::DiagramDescription>						UMLConfig::m_ancestorDiagrams;
std::vector<UMLConfig::DiagramDescription>						UMLConfig::m_descendantDiagrams;
std::vector<UMLConfig::DiagramDescription>						UMLConfig::m_parentChildDiagrams;
std::string										UMLConfig::m_commentFlag("<>->");
bool											UMLConfig::m_elisionFlag(false);
std::map<std::tuple<std::string, unsigned, unsigned, unsigned, unsigned>, std::set<ConfigFlags>>	UMLConfig::m_localFlags;
std::map<std::shared_ptr<const UML::CommonStructure::Element>,
  std::tuple<std::string, unsigned, unsigned, unsigned, unsigned>>			UMLConfig::m_classLocations;
const std::array<std::string, static_cast<unsigned long int>(DiagramTypes::NUM_TYPES)>	UMLConfig::m_dtNames =
{
	"class",
	"sequence",
	"ancestor",
	"descendant",
	"parentchild"
};
const std::array<std::string, static_cast<unsigned long int>(GenVisFlags::NUM_TYPES)>	UMLConfig::m_gvNames =
{
	"none",
	"nonpublic",
	"all"
};
bool								UMLConfig::m_writeComplexTypes(true);
bool								UMLConfig::m_drawPackages(true);
bool								UMLConfig::m_drawComments(false);
bool								UMLConfig::m_drawLocationComments(false);
bool								UMLConfig::m_drawCallLocationComments(false);
bool								UMLConfig::m_drawBlockLocationComments(false);
bool								UMLConfig::m_drawTypedefComments(false);
std::string							UMLConfig::m_filename("uml.txt");
bool								UMLConfig::m_drawSTD(false);
bool								UMLConfig::m_drawGNUCXX(false);
bool								UMLConfig::m_suppressCommentFlags(false);
bool								UMLConfig::m_canonicalizeLocations(false);
bool								UMLConfig::m_fileOnlyLocations(false);
GenVisFlags							UMLConfig::m_generalizationVisibility(GenVisFlags::NONPUBLIC);
bool								UMLConfig::m_fullDefinitionLocation(false);
bool								UMLConfig::m_omitLocationLine(false);
bool								UMLConfig::m_qualifyExprCallees(false);
bool								UMLConfig::m_simpleSequenceObjects(false);
bool								UMLConfig::m_sequenceObjectTemplates(false);
std::string							UMLConfig::m_utilityPseudoclass("UtilityFunctions");
std::string							UMLConfig::m_operatorPseudoclass("OperatorOverload");
float								UMLConfig::m_scale(1.0);
bool								UMLConfig::m_enableAutonumber(false);
bool								UMLConfig::m_hideDependencies(false);
bool								UMLConfig::m_operationTemplates(false);
bool								UMLConfig::m_operationParameters(false);
bool								UMLConfig::m_operationNames(false);
bool								UMLConfig::m_operationQualifyParams(false);
bool								UMLConfig::m_skipSTDObjects(false);
bool								UMLConfig::m_noDrawCreate(false);
std::set<std::string>						UMLConfig::m_noDrawFunctions;
std::set<std::string>						UMLConfig::m_noDescendFunctions;
unsigned							UMLConfig::m_maxDescent(std::numeric_limits<unsigned>::max());
std::set<std::string>						UMLConfig::m_ignoredMacros;
bool								UMLConfig::m_publicOnly(false);

const std::string	DRAW_CLASS("draw class");
const std::string	PUBLIC_ONLY("public only");
const std::string	SIMPLE_TYPES("simple types");
const std::string	COMPLEX_TYPES("complex types");
const std::string	DRAW_PACKAGES("draw packages");
const std::string	DRAW_FULLY_QUALIFIED_NAMES("draw fully qualified names");
const std::string	DRAW_COMMENTS("draw comments");
const std::string	DRAW_LOCATION_COMMENTS("draw location comments");
const std::string	DRAW_CALL_LOCATION_COMMENTS("draw call location comments");
const std::string	DRAW_BLOCK_LOCATION_COMMENTS("draw block location comments");
const std::string	DRAW_TYPEDEF_COMMENTS("draw typedef comments");
const std::string	DRAW_FUNCTION("draw function");
const std::string	GENVIS_NONE("generalization visibility none");
const std::string	GENVIS_NONPUBLIC("generalization visibility nonpublic");
const std::string	GENVIS_ALL("generalization visibility all");
const std::string	OPERATION_TEMPLATES("draw operation templates");
const std::string	OPERATION_PARAMETERS("draw operation parameters");
const std::string	OPERATION_NAMES("draw operation names");
const std::string	OPERATION_QUALIFY_PARAMETERS("draw operation parameters qualified");
const std::string	NO_DRAW_FUNCTION("no draw function");
const std::string	NO_DESCEND_FUNCTION("no descend function");
const std::string	NO_OPERATION_BLOCK("no operation block");
const std::string	NO_ATTRIBUTE_BLOCK("no attribute block");

void UMLConfig::extractLocalFlags(const std::string & filename,
  unsigned startLineNumber,
  unsigned startColumnNumber,
  unsigned endLineNumber,
  unsigned endColumnNumber,
  const std::string & comment)
{
	if (m_suppressCommentFlags)
		return;

	std::vector<std::string>	flagStrings;

	extractFlagLines(comment, flagStrings);

	for (const std::string & flagString : flagStrings)
		iterateArgString(flagString, ";",
		  [this, & filename, startLineNumber, startColumnNumber, endLineNumber, endColumnNumber] (const std::string & v)
		  {
			parseFlag(v.substr(v.find_first_not_of(" \t")),
			  filename,
			  startLineNumber,
			  startColumnNumber,
			  endLineNumber,
			  endColumnNumber);
		  });

}

void UMLConfig::extractFlagLines(const std::string comment, std::vector<std::string> & flagStrings)
{
	std::istringstream	lineStream(comment);

	for (std::string line; std::getline(lineStream, line); )
	{
		line	= extractFlagString(line);

		if (!line.empty())
			flagStrings.emplace_back(line);
	}
}

std::string UMLConfig::extractFlagString(const std::string & comment)
{
	std::string::size_type	flagPos(comment.find(m_commentFlag));

	if (flagPos != std::string::npos)
		return comment.substr(flagPos + m_commentFlag.size());
	else
		return std::string();
}

void UMLConfig::parseFlag(const std::string flagString,
  const std::string & filename,
  unsigned startLineNumber,
  unsigned startColumnNumber,
  unsigned endLineNumber,
  unsigned endColumnNumber)
{
	if (flagString.starts_with(DRAW_CLASS))
		m_localFlags[std::make_tuple(filename, startLineNumber, startColumnNumber, endLineNumber, endColumnNumber)].
		  insert(ConfigFlags::DRAW_CLASS);
	else if (flagString.starts_with(PUBLIC_ONLY))
		m_localFlags[std::make_tuple(filename, startLineNumber, startColumnNumber, endLineNumber, endColumnNumber)].
		  insert(ConfigFlags::PUBLIC_ONLY);
	else if (flagString.starts_with(SIMPLE_TYPES))
		m_localFlags[std::make_tuple(filename, startLineNumber, startColumnNumber, endLineNumber, endColumnNumber)].
		  insert(ConfigFlags::SIMPLE_TYPES);
	else if (flagString.starts_with(COMPLEX_TYPES))
		m_localFlags[std::make_tuple(filename, startLineNumber, startColumnNumber, endLineNumber, endColumnNumber)].
		  insert(ConfigFlags::COMPLEX_TYPES);
	else if (flagString.starts_with(DRAW_PACKAGES))
		m_localFlags[std::make_tuple(filename, startLineNumber, startColumnNumber, endLineNumber, endColumnNumber)].
		  insert(ConfigFlags::DRAW_PACKAGES);
	else if (flagString.starts_with(DRAW_FULLY_QUALIFIED_NAMES))
		m_localFlags[std::make_tuple(filename, startLineNumber, startColumnNumber, endLineNumber, endColumnNumber)].
		  insert(ConfigFlags::DRAW_FULLY_QUALIFIED_NAMES);
	else if (flagString.starts_with(DRAW_COMMENTS))
		m_localFlags[std::make_tuple(filename, startLineNumber, startColumnNumber, endLineNumber, endColumnNumber)].
		  insert(ConfigFlags::DRAW_COMMENTS);
	else if (flagString.starts_with(DRAW_LOCATION_COMMENTS))
		m_localFlags[std::make_tuple(filename, startLineNumber, startColumnNumber, endLineNumber, endColumnNumber)].
		  insert(ConfigFlags::DRAW_LOCATION_COMMENTS);
	else if (flagString.starts_with(DRAW_CALL_LOCATION_COMMENTS))
		m_localFlags[std::make_tuple(filename, startLineNumber, startColumnNumber, endLineNumber, endColumnNumber)].
		  insert(ConfigFlags::DRAW_CALL_LOCATION_COMMENTS);
	else if (flagString.starts_with(DRAW_BLOCK_LOCATION_COMMENTS))
		m_localFlags[std::make_tuple(filename, startLineNumber, startColumnNumber, endLineNumber, endColumnNumber)].
		  insert(ConfigFlags::DRAW_BLOCK_LOCATION_COMMENTS);
	else if (flagString.starts_with(DRAW_TYPEDEF_COMMENTS))
		m_localFlags[std::make_tuple(filename, startLineNumber, startColumnNumber, endLineNumber, endColumnNumber)].
		  insert(ConfigFlags::DRAW_TYPEDEF_COMMENTS);
	else if (flagString.starts_with(DRAW_FUNCTION))
		m_localFlags[std::make_tuple(filename, startLineNumber, startColumnNumber, endLineNumber, endColumnNumber)].
		  insert(ConfigFlags::DRAW_FUNCTION);
	else if (flagString.starts_with(GENVIS_NONE))
		m_localFlags[std::make_tuple(filename, startLineNumber, startColumnNumber, endLineNumber, endColumnNumber)].
		  insert(ConfigFlags::GENVIS_NONE);
	else if (flagString.starts_with(GENVIS_NONPUBLIC))
		m_localFlags[std::make_tuple(filename, startLineNumber, startColumnNumber, endLineNumber, endColumnNumber)].
		  insert(ConfigFlags::GENVIS_NONPUBLIC);
	else if (flagString.starts_with(GENVIS_ALL))
		m_localFlags[std::make_tuple(filename, startLineNumber, startColumnNumber, endLineNumber, endColumnNumber)].
		  insert(ConfigFlags::GENVIS_ALL);
	else if (flagString.starts_with(OPERATION_TEMPLATES))
		m_localFlags[std::make_tuple(filename, startLineNumber, startColumnNumber, endLineNumber, endColumnNumber)].
		  insert(ConfigFlags::OPERATION_TEMPLATES);
	else if (flagString.starts_with(OPERATION_PARAMETERS))
		m_localFlags[std::make_tuple(filename, startLineNumber, startColumnNumber, endLineNumber, endColumnNumber)].
		  insert(ConfigFlags::OPERATION_PARAMETERS);
	else if (flagString.starts_with(OPERATION_NAMES))
		m_localFlags[std::make_tuple(filename, startLineNumber, startColumnNumber, endLineNumber, endColumnNumber)].
		  insert(ConfigFlags::OPERATION_NAMES);
	else if (flagString.starts_with(OPERATION_QUALIFY_PARAMETERS))
		m_localFlags[std::make_tuple(filename, startLineNumber, startColumnNumber, endLineNumber, endColumnNumber)].
		  insert(ConfigFlags::OPERATION_QUALIFY_PARAMETERS);
	else if (flagString.starts_with(NO_DRAW_FUNCTION))
		m_localFlags[std::make_tuple(filename, startLineNumber, startColumnNumber, endLineNumber, endColumnNumber)].
		  insert(ConfigFlags::NO_DRAW_FUNCTION);
	else if (flagString.starts_with(NO_DESCEND_FUNCTION))
		m_localFlags[std::make_tuple(filename, startLineNumber, startColumnNumber, endLineNumber, endColumnNumber)].
		  insert(ConfigFlags::NO_DESCEND_FUNCTION);
	else if (flagString.starts_with(NO_OPERATION_BLOCK))
		m_localFlags[std::make_tuple(filename, startLineNumber, startColumnNumber, endLineNumber, endColumnNumber)].
		  insert(ConfigFlags::NO_OPERATION_BLOCK);
	else if (flagString.starts_with(NO_ATTRIBUTE_BLOCK))
		m_localFlags[std::make_tuple(filename, startLineNumber, startColumnNumber, endLineNumber, endColumnNumber)].
		  insert(ConfigFlags::NO_ATTRIBUTE_BLOCK);
}

void UMLConfig::recordLocation(std::shared_ptr<UML::CommonStructure::Element> element,
  const clang::FullSourceLoc & beginLocation,
  const clang::FullSourceLoc & endLocation)
{
	m_classLocations[element]	= std::make_tuple(beginLocation.getFileEntryRef() ?
	    beginLocation.getFileEntryRef()->getName().str() : "<unspecified>",
	  beginLocation.getLineNumber(),
	  beginLocation.getColumnNumber(),
	  endLocation.getLineNumber(),
	  endLocation.getColumnNumber());

}

std::tuple<std::string, unsigned, unsigned, unsigned, unsigned>
  UMLConfig::getLocation(const std::shared_ptr<const UML::CommonStructure::Element> element) const
{
	return m_classLocations[element];
}

void UMLConfig::setGeneralizationVisibility(const std::string & vis)
{
	m_generalizationVisibility = convertEnum<GenVisFlags>(vis, m_gvNames.begin(), m_gvNames.end());
}

bool UMLConfig::isDrawNamedElement(const std::shared_ptr<const UML::CommonStructure::NamedElement> element,
  const std::set<std::string> & targetClasses,
  const std::set<ConfigFlags> & localFlags) const
{
	std::string	fullyQualifiedName(buildQualifiedName(element));
// std::cout << "Looking for '" << fullyQualifiedName << "'." << std::endl;

	if (targetClasses.contains(fullyQualifiedName) ||
	  m_targetClasses.contains(fullyQualifiedName) ||
	  localFlags.contains(ConfigFlags::DRAW_CLASS))
		return true;

	return false;
}

bool UMLConfig::isWriteComplexTypes(const std::shared_ptr<const UML::CommonStructure::NamedElement> element,
  const std::set<ConfigFlags> & localFlags) const
{
	if (localFlags.contains(ConfigFlags::SIMPLE_TYPES))
		return false;
	else if (localFlags.contains(ConfigFlags::COMPLEX_TYPES))
		return true;
	else
		return m_writeComplexTypes;
}

bool UMLConfig::isDrawPackages(const std::shared_ptr<const UML::CommonStructure::NamedElement> element,
  const std::set<ConfigFlags> & localFlags) const
{
	if (localFlags.contains(ConfigFlags::DRAW_FULLY_QUALIFIED_NAMES))
		return false;
	else if (localFlags.contains(ConfigFlags::DRAW_PACKAGES))
		return true;
	else
		return m_drawPackages;
}

bool UMLConfig::isDrawComments(const std::shared_ptr<const UML::CommonStructure::NamedElement> element,
  const std::set<ConfigFlags> & localFlags) const
{
	if (localFlags.contains(ConfigFlags::DRAW_COMMENTS))
		return true;
	else
		return m_drawComments;
}

bool UMLConfig::isDrawLocationComments(const std::shared_ptr<const UML::CommonStructure::NamedElement> element,
  const std::set<ConfigFlags> & localFlags) const
{
	if (localFlags.contains(ConfigFlags::DRAW_LOCATION_COMMENTS))
		return true;
	else
		return m_drawLocationComments;
}

bool UMLConfig::isDrawCallLocationComments(const std::shared_ptr<const UML::CommonStructure::NamedElement> element,
  const std::set<ConfigFlags> & localFlags) const
{
	if (localFlags.contains(ConfigFlags::DRAW_CALL_LOCATION_COMMENTS))
		return true;
	else
		return m_drawCallLocationComments;
}

bool UMLConfig::isDrawBlockLocationComments(const std::shared_ptr<const UML::CommonStructure::NamedElement> element,
  const std::set<ConfigFlags> & localFlags) const
{
	if (localFlags.contains(ConfigFlags::DRAW_BLOCK_LOCATION_COMMENTS))
		return true;
	else
		return m_drawBlockLocationComments;
}

bool UMLConfig::isDrawTypedefComments(const std::shared_ptr<const UML::CommonStructure::NamedElement> element,
  const std::set<ConfigFlags> & localFlags) const
{
	if (localFlags.contains(ConfigFlags::DRAW_TYPEDEF_COMMENTS))
		return true;
	else
		return m_drawTypedefComments;
}

bool UMLConfig::isDrawFunction(const std::shared_ptr<const UML::CommonStructure::NamedElement> element,
  const std::set<std::string> & targetFunctions,
  const std::set<ConfigFlags> & localFlags) const
{
	std::string	functionName(element->getName());
	std::string	qualifiedFunctionName(buildQualifiedName(element));

	if (std::shared_ptr<const UML::CommonStructure::NamedElement>
	  owner(std::dynamic_pointer_cast<const UML::CommonStructure::NamedElement>(element->getOwner()));
	  owner && (owner->getName() == UTILITY_CLASS_LABEL || owner->getName() == OPERATOR_CLASS_LABEL))
		qualifiedFunctionName	= functionName;

	if (targetFunctions.contains(functionName) ||
	  targetFunctions.contains(qualifiedFunctionName) ||
	  m_targetFunctions.contains(functionName) ||
	  m_targetFunctions.contains(qualifiedFunctionName) ||
	  m_targetFunctions.contains("<all>")||
	  (!m_targetFunctions.contains("<override>") && localFlags.contains(ConfigFlags::DRAW_FUNCTION)))
		return true;

	return false;
}

GenVisFlags UMLConfig::isGeneralizationVisibility(const std::set<ConfigFlags> & localFlags) const
{
	if (localFlags.contains(ConfigFlags::GENVIS_NONE))
		return GenVisFlags::NONE;
	else if (localFlags.contains(ConfigFlags::GENVIS_NONPUBLIC))
		return GenVisFlags::NONPUBLIC;
	else if (localFlags.contains(ConfigFlags::GENVIS_ALL))
		return GenVisFlags::ALL;
	else
		return m_generalizationVisibility;
}

void UMLConfig::setScale(const std::string & s)
{
	try
	{
		float	tempScale(std::stof(s));

		if (tempScale > 0.0 && tempScale <= 1.0)
			m_scale	= tempScale;
	}
	catch (const std::exception & e)
	{
		std::cerr << "Warning: invalid scale-diagram value \"" << s
			  << "\" (" << e.what() << "); leaving scale unchanged." << std::endl;
	}
}

bool UMLConfig::isOperationTemplates(const std::shared_ptr<const UML::CommonStructure::NamedElement> element,
  const std::set<ConfigFlags> & localFlags) const
{
	if (localFlags.contains(ConfigFlags::OPERATION_TEMPLATES))
		return true;
	else
		return m_operationTemplates;
}

bool UMLConfig::isOperationParameters(const std::shared_ptr<const UML::CommonStructure::NamedElement> element,
  const std::set<ConfigFlags> & localFlags) const
{
	if (localFlags.contains(ConfigFlags::OPERATION_PARAMETERS))
		return true;
	else
		return m_operationParameters;
}

bool UMLConfig::isOperationNames(const std::shared_ptr<const UML::CommonStructure::NamedElement> element,
  const std::set<ConfigFlags> & localFlags) const
{
	if (localFlags.contains(ConfigFlags::OPERATION_NAMES))
		return true;
	else
		return m_operationNames;
}

bool UMLConfig::isOperationQualifyParameters(const std::shared_ptr<const UML::CommonStructure::NamedElement> element,
  const std::set<ConfigFlags> & localFlags) const
{
	if (localFlags.contains(ConfigFlags::OPERATION_QUALIFY_PARAMETERS))
		return true;
	else
		return m_operationQualifyParams;
}

bool UMLConfig::isNoDrawFunction(const std::shared_ptr<const UML::CommonStructure::NamedElement> element,
  const std::set<ConfigFlags> & localFlags) const
{
	std::string	fullyQualifiedName(buildQualifiedName(element));

	if (localFlags.contains(ConfigFlags::NO_DRAW_FUNCTION) ||
	  std::find_if(m_noDrawFunctions.begin(), m_noDrawFunctions.end(),
	    [& fullyQualifiedName] (auto & n) { return fullyQualifiedName.starts_with(n); }) != m_noDrawFunctions.end())
		return true;

	return false;
}

bool UMLConfig::isNoDrawFunction(const std::string & fullyQualifiedName) const
{
	if (std::find_if(m_noDrawFunctions.begin(), m_noDrawFunctions.end(),
	    [& fullyQualifiedName] (auto & n) { return fullyQualifiedName.starts_with(n); }) != m_noDrawFunctions.end())
		return true;

	return false;
}

bool UMLConfig::isNoDescendFunction(const std::shared_ptr<const UML::CommonStructure::NamedElement> element,
  const std::set<ConfigFlags> & localFlags) const
{
	std::string	fullyQualifiedName(buildQualifiedName(element));

	if (localFlags.contains(ConfigFlags::NO_DESCEND_FUNCTION) ||
	  std::find_if(m_noDescendFunctions.begin(), m_noDescendFunctions.end(),
	    [& fullyQualifiedName] (auto & n) { return fullyQualifiedName.starts_with(n); }) != m_noDescendFunctions.end())
		return true;

	return false;
}

void UMLConfig::setMaxDescent(const std::string & newMax)
{
	try
	{
		m_maxDescent	= std::stoul(newMax);
	}
	catch (const std::exception & e)
	{
		std::cerr << "Warning: invalid max-descent value \"" << newMax
			  << "\" (" << e.what() << "); leaving value unchanged." << std::endl;
	}
}

bool UMLConfig::isPublicOnly(const std::shared_ptr<const UML::CommonStructure::NamedElement> element,
  const std::set<ConfigFlags> & localFlags) const
{
	if (localFlags.contains(ConfigFlags::PUBLIC_ONLY))
		return true;
	else
		return m_publicOnly;
}

bool UMLConfig::isNoOperationBlock(const std::shared_ptr<const UML::CommonStructure::NamedElement> element,
  const std::set<ConfigFlags> & localFlags) const
{
	std::string	fullyQualifiedName(buildQualifiedName(element));

	if (localFlags.contains(ConfigFlags::NO_OPERATION_BLOCK) || m_noOperationBlock.contains(fullyQualifiedName))
		return true;

	return false;
}

bool UMLConfig::isNoAttributeBlock(const std::shared_ptr<const UML::CommonStructure::NamedElement> element,
  const std::set<ConfigFlags> & localFlags) const
{
	std::string	fullyQualifiedName(buildQualifiedName(element));

	if (localFlags.contains(ConfigFlags::NO_ATTRIBUTE_BLOCK) || m_noAttributeBlock.contains(fullyQualifiedName))
		return true;

	return false;
}
