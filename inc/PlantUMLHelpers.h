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
	//
	// Return the PlantUML directive that begins a diagram.
	//
	const std::string &	openDiagram(void) const;
	//
	// Return the PlantUML directive that closes a diagram.
	//
	const std::string &	closeDiagram(void) const;
	//
	// Build the stereotype suffix for an association-like relationship.
	//
	std::string		makeAssociationStereotypeString
				  (const std::shared_ptr<const UML::CommonStructure::Element> assoc,
				  GenVisFlags genVisFlag = GenVisFlags::ALL) const;
	//
	// Convert a UML stereotype object into its PlantUML text representation.
	//
	std::string		getStereotypeString(const std::shared_ptr<UML::Packages::Stereotype> st,
				  GenVisFlags genVisFlag = GenVisFlags::ALL) const;
	//
	// Build a PlantUML operation signature string while collecting referenced types.
	//
	std::string		buildOperationSignature(const std::shared_ptr<const UML::Classification::Operation> op,
				  std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>> & allTypeNames,
				  bool includeClass,
				  bool fullyQualifyClass,
				  bool includeTemplates,
				  bool includeParameters,
				  bool includeParameterNames,
				  bool fullyQualifyParameterTypes,
				  bool includeDefaults) const;
	//
	// Translate a UML visibility enumerator into the corresponding PlantUML symbol.
	//
	const std::string	getVisibilityString(UML::CommonStructure::VisibilityKind vk) const;
	//
	// Reconstruct a UML type as PlantUML text and return any referenced named elements.
	//
	const std::tuple<const std::string, const std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>>>
				rebuildTypeString(const std::shared_ptr<const UML::CommonStructure::Type> type,
				  bool qualifyType,
				  bool includeTemplates,
				  bool useTemplateBinding) const;
	//
	// Test whether the provided type name is one of the built-in primitive forms.
	//
	bool			isBuiltInType(const std::string & t) const;
	//
	// Test whether a named element can be drawn as a simple non-expanded type reference.
	//
	bool			isSimpleDrawableType(const std::shared_ptr<const UML::CommonStructure::NamedElement> & type) const;
	//
	// Build the template parameter list string for a templated UML element.
	//
	std::string		getTemplateString
				  (const std::shared_ptr<const UML::CommonStructure::TemplateableElement> templatedElement) const;
	//
	// Extract each template parameter string from a templated UML element.
	//
	void			getTemplateParameterStrings
				  (const std::shared_ptr<const UML::CommonStructure::TemplateableElement> templatedElement,
				  std::vector<std::string> & parameterStrings) const;
	//
	// Build the template binding argument list string for a bound UML template.
	//
	std::string		getTemplateBindingString
				  (const std::shared_ptr<const UML::CommonStructure::TemplateableElement> templateElement) const;
	//
	// Extract each template binding argument string from a bound UML template.
	//
	void			getTemplateParameterBindingStrings
				  (const std::shared_ptr<const UML::CommonStructure::TemplateableElement> templatedElement,
				  std::vector<std::string> & parameterStrings) const;
};

class PlantUMLCommentWriter
{
public:
	//
	// Construct a comment writer that uses the shared text helper policies.
	//
	explicit PlantUMLCommentWriter(const PlantUMLTextHelpers & textHelpers) : m_textHelpers(textHelpers) {}

	//
	// Emit attached UML comments as PlantUML note blocks for a class node.
	//
	void	addClassComments(const std::vector<std::shared_ptr<UML::CommonStructure::Comment>> & comments,
		  bool drawLocationComments,
		  const std::string & commentOwner,
		  std::stringstream & outComments) const;
	//
	// Emit typedef-related comments associated with a class node.
	//
	void	addTypedefComments(const std::shared_ptr<const UML::StructuredClassifiers::Class> & c,
		  bool drawTypedefComments,
		  const std::string & commentOwner,
		  std::stringstream & outComments) const;
	//
	// Emit stereotype-derived explanatory comments for a class node.
	//
	void	addStereotypeComments(const std::shared_ptr<const UML::StructuredClassifiers::Class> & c,
		  const std::string & commentOwner,
		  std::stringstream & outComments) const;
private:
	const PlantUMLTextHelpers &	m_textHelpers;
};

class PlantUMLClassNodeWriter
{
public:
	//
	// Construct a class node writer that uses the shared text helper policies.
	//
	explicit PlantUMLClassNodeWriter(const PlantUMLTextHelpers & textHelpers) : m_textHelpers(textHelpers) {}

	//
	// Emit the PlantUML text for a class-like node and return its qualified name and alias.
	//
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
	//
	// Construct a relationship writer that uses the shared text helper policies.
	//
	explicit PlantUMLRelationshipWriter(const PlantUMLTextHelpers & textHelpers) : m_textHelpers(textHelpers) {}

	//
	// Emit an association-style relationship between two named elements if it has not already been written.
	//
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
