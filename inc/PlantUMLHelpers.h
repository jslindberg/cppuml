// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 
// Program:  PlantUML-Generation Plugin
// File:     Shared PlantUML rendering helper declarations
// Date:     19 April 2026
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
#ifndef PLANTUMLHELPERS_H
#define PLANTUMLHELPERS_H

#include "UMLConfig.h"

#include <CommonStructureEnumerations.h>

#include <memory>
#include <set>
#include <sstream>
#include <string>
#include <tuple>
#include <vector>

namespace UML
{
	namespace CommonStructure
	{
		class Comment;
		class Element;
		class NamedElement;
		class TemplateableElement;
		class Type;
	}
	namespace StructuredClassifiers
	{
		class Class;
	}
	namespace Classification
	{
		class Operation;
		class Property;
	}
	namespace Packages
	{
		class Stereotype;
		class Package;
	}
}

class PlantUMLTextHelpers
{
public:
	const std::string &	openDiagram(void) const;
	const std::string &	closeDiagram(void) const;
	std::string		makeAssociationStereotypeString
				  (const std::shared_ptr<const UML::CommonStructure::Element> assoc,
				  GenVisFlags genVisFlag = GenVisFlags::ALL) const;
	std::string		getStereotypeString(const std::shared_ptr<UML::Packages::Stereotype> st,
				  GenVisFlags genVisFlag = GenVisFlags::ALL) const;
	std::string		buildOperationSignature(const std::shared_ptr<const UML::Classification::Operation> op,
				  std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>> & allTypeNames,
				  bool includeClass,
				  bool fullyQualifyClass,
				  bool includeTemplates,
				  bool includeParameters,
				  bool includeParameterNames,
				  bool fullyQualifyParameterTypes,
				  bool includeDefaults) const;
	const std::string	getVisibilityString(UML::CommonStructure::VisibilityKind vk) const;
	const std::tuple<const std::string, const std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>>>
				rebuildTypeString(const std::shared_ptr<const UML::CommonStructure::Type> type,
				  bool qualifyType,
				  bool includeTemplates,
				  bool useTemplateBinding) const;
	bool			isBuiltInType(const std::string & t) const;
	bool			isSimpleDrawableType(const std::shared_ptr<const UML::CommonStructure::NamedElement> & type) const;
	std::string		getTemplateString
				  (const std::shared_ptr<const UML::CommonStructure::TemplateableElement> templatedElement) const;
	void			getTemplateParameterStrings
				  (const std::shared_ptr<const UML::CommonStructure::TemplateableElement> templatedElement,
				  std::vector<std::string> & parameterStrings) const;
	std::string		getTemplateBindingString
				  (const std::shared_ptr<const UML::CommonStructure::TemplateableElement> templateElement) const;
	void			getTemplateParameterBindingStrings
				  (const std::shared_ptr<const UML::CommonStructure::TemplateableElement> templatedElement,
				  std::vector<std::string> & parameterStrings) const;
};

class PlantUMLCommentWriter
{
public:
	explicit PlantUMLCommentWriter(const PlantUMLTextHelpers & textHelpers) : m_textHelpers(textHelpers) {}

	void	addClassComments(const std::vector<std::shared_ptr<UML::CommonStructure::Comment>> & comments,
		  bool drawLocationComments,
		  const std::string & commentOwner,
		  std::stringstream & outComments) const;
	void	addTypedefComments(const std::shared_ptr<const UML::StructuredClassifiers::Class> & c,
		  bool drawTypedefComments,
		  const std::string & commentOwner,
		  std::stringstream & outComments) const;
	void	addStereotypeComments(const std::shared_ptr<const UML::StructuredClassifiers::Class> & c,
		  const std::string & commentOwner,
		  std::stringstream & outComments) const;
private:
	const PlantUMLTextHelpers &	m_textHelpers;
};

class PlantUMLClassNodeWriter
{
public:
	explicit PlantUMLClassNodeWriter(const PlantUMLTextHelpers & textHelpers) : m_textHelpers(textHelpers) {}

	std::tuple<std::string, std::string>
		generateClass(const UMLConfig & config,
		  const std::set<ConfigFlags> & localFlags,
		  const std::shared_ptr<const UML::StructuredClassifiers::Class> c,
		  const std::string & typeString,
		  std::stringstream & outClasses) const;
private:
	const PlantUMLTextHelpers &	m_textHelpers;
};

class PlantUMLRelationshipWriter
{
public:
	explicit PlantUMLRelationshipWriter(const PlantUMLTextHelpers & textHelpers) : m_textHelpers(textHelpers) {}

	void	addAssociation(const UMLConfig & config,
		  std::shared_ptr<const UML::CommonStructure::NamedElement> fromClass,
		  std::shared_ptr<const UML::CommonStructure::NamedElement> toClass,
		  std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>> & drawnClasses,
		  std::stringstream & outClasses,
		  std::stringstream & outAssociations,
		  const std::string & arrowType,
		  std::set<std::string> & writtenAssociations,
		  const std::string & stereotypes = "",
		  std::shared_ptr<const UML::CommonStructure::Element> association = nullptr) const;
private:
	const PlantUMLTextHelpers &	m_textHelpers;
};

#endif // PLANTUMLHELPERS_H
