// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 
// Program:  PlantUML-Generation Plugin
// File:     Format agnostic UML generation parts
// Date:     21 July 2024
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
#ifndef UMLEXPORTER_H
#define UMLEXPORTER_H

#include "UMLConfig.h"

#include <CommonStructureEnumerations.h>

#include <vector>
#include <set>
#include <memory>
#include <string>
#include <tuple>
#include <sstream>

namespace UML
{
	namespace CommonStructure
	{
		class Namespace;
		class Type;
		class TemplateableElement;
		class Comment;
	}
	namespace StructuredClassifiers
	{
		class Class;
	}
	namespace Classification
	{
		class Property;
		class Operation;
	}
	namespace Interactions
	{
		class OccurrenceSpecification;
		class MessageOccurrenceSpecification;
		class Message;
	}
	namespace Packages
	{
		class Stereotype;
	}
}

class UMLConfig;

struct SequenceDiagram
{
	std::stringstream							outClasses;
	std::stringstream							outMessages;
	std::set<std::shared_ptr<const UML::StructuredClassifiers::Class>>	drawnClasses;
	std::vector<std::string>						recursionStack;
	std::shared_ptr<const UML::CommonStructure::NamedElement>		initialClass;
	const UMLConfig &							config;
	unsigned								descent	= 0;

	SequenceDiagram(const UMLConfig & _config) : config(_config)	{}
};

class UMLExporter
{
public:
	//
	// Based on the configuration determine what kinds of drawings should be created and call
	// the appropriate drawing functions.
	//
	virtual void	writeUML(const UMLConfig & config,
	  const std::vector<std::shared_ptr<UML::CommonStructure::Namespace>> & namespaces,
	  const std::vector<std::shared_ptr<UML::StructuredClassifiers::Class>> & classes) const;
protected:
	virtual void	writeFile(const std::stringstream & umlString, const std::string & filename) const;
	//
	// Generate a class diagram focused on the classes named in the configuration.
	//
	virtual void	generateClassDiagram(const UMLConfig & config,
			  const std::set<std::string> & targetClasses,
			  const std::vector<std::shared_ptr<UML::CommonStructure::Namespace>> & namespaces,
			  const std::vector<std::shared_ptr<UML::StructuredClassifiers::Class>> & classes,
			  std::stringstream & umlString) const;
	//
	// Generate a sequence diagram focused on the classes and functions named in the configuration.
	//
	virtual void	generateSequenceDiagram(const UMLConfig & config,
			  const std::set<std::string> & targetClasses,
			  const std::set<std::string> & targetFunctions,
			  const std::vector<std::shared_ptr<UML::CommonStructure::Namespace>> & namespaces,
			  const std::vector<std::shared_ptr<UML::StructuredClassifiers::Class>> & classes,
			  std::stringstream & umlString) const;
	//
	// Find all of the generalization ancestors of the classes named in the configuration.  This function
	// works with generateGeneralizationDiagram to generate ancestor and parentchild diagrams.
	//
	virtual void	gatherAncestors(const UMLConfig & config,
			  const std::set<std::string> & targetClasses,
			  const std::vector<std::shared_ptr<UML::StructuredClassifiers::Class>> & classes,
			  std::set<std::shared_ptr<UML::StructuredClassifiers::Class>> & ancestors) const;
	//
	// Find all of the generalization descendants of the classes named in the configuration.  This function
	// works with generateGeneralizationDiagram to generate descendant and parentchild diagrams.
	// Since UML does not define a back-reference for generalizations, this requires a brute force search
	// of all classes to determine if they are descendants of any requested class.
	//
	virtual void	gatherDescendants(const UMLConfig & config,
			  const std::set<std::string> & targetClasses,
			  const std::vector<std::shared_ptr<UML::StructuredClassifiers::Class>> & classes,
			  std::set<std::shared_ptr<UML::StructuredClassifiers::Class>> & descendants) const;
	//
	// Generate a diagram containing all of the generalization relationships found by calling either
	// gatherAncestors (ancestor diagram), gatherDescendants (descendant diagram), or both (parentchild
	// diagram).
	//
	virtual void	generateGeneralizationDiagram(const UMLConfig & config,
			  const std::set<std::shared_ptr<UML::StructuredClassifiers::Class>> & classes,
			  std::stringstream & umlString) const;

	virtual const std::string &	openDiagram(void) const;
	virtual const std::string &	closeDiagram(void) const;

	virtual std::tuple<std::string, std::string>	// indent, package closing
					generateClass(const UMLConfig & config,
					  const std::set<ConfigFlags> & localFlags,
					  const std::shared_ptr<const UML::StructuredClassifiers::Class> c,
					  const std::string & typeString,
					  std::stringstream & outClasses) const;

	virtual void			removeNSClasses(std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>>& types,
					  const std::string & topLevelNS)
					  const;

		virtual void			generateGeneralizations(const UMLConfig & config,
						  const std::shared_ptr<const UML::StructuredClassifiers::Class> c,
						  bool isConcrete,
						  GenVisFlags genVisFlag,
						  std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>> & drawnClasses,
						  std::stringstream & outClasses,
						  std::stringstream & outGeneralizations,
						  std::set<std::string> & writtenGeneralizations) const;

		virtual void			generateBindingRealizations
						  (const UMLConfig & config,
						  std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>> & types,
						  std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>> & drawnClasses,
						  std::stringstream & outClasses,
						  std::stringstream & outGeneralizations,
						  std::set<std::string> & writtenGeneralizations) const;

	virtual std::string		makeAssociationStereotypeString
					  (const std::shared_ptr<const UML::CommonStructure::Element> assoc,
					  GenVisFlags genVisFlag = GenVisFlags::ALL) const;

	virtual std::string		getStereotypeString(const std::shared_ptr<UML::Packages::Stereotype> st,
					  GenVisFlags genVisFlag = GenVisFlags::ALL) const;

		virtual void			addAssociation(const UMLConfig & config,
						  std::shared_ptr<const UML::CommonStructure::NamedElement> fromClass,
						  std::shared_ptr<const UML::CommonStructure::NamedElement> toClass,
						  std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>> & drawnClasses,
						  std::stringstream & outClasses,
						  std::stringstream & outAssociations,
					  const std::string & associationString,
					  std::set<std::string> & writtenAssociations,
					  const std::string & stereotypes = "",
					  std::shared_ptr<const UML::CommonStructure::Element> association = nullptr) const;

	virtual void			addClassComments
					  (const std::vector<std::shared_ptr<UML::CommonStructure::Comment>> & comments,
					  bool drawLocationComments,
					  const std::string & commentOwner,
					  std::stringstream & outComments) const;

	virtual void			addTypedefComments(const std::shared_ptr<const UML::StructuredClassifiers::Class> & c,
					  bool drawTypedefComments,
					  const std::string & commentOwner,
					  std::stringstream & outComments) const;

	virtual void			addStereotypeComments(const std::shared_ptr<const UML::StructuredClassifiers::Class> & c,
					  const std::string & commentOwner,
					  std::stringstream & outComments) const;

	virtual void			addSequenceComments
					  (const std::vector<std::shared_ptr<UML::CommonStructure::Comment>> & comments,
					  bool drawLocationComments,
					  const std::string classAlias,
					  std::stringstream & outMessages) const;

	virtual void			addGotoComments
					  (const std::vector<std::shared_ptr<UML::CommonStructure::Comment>> & comments,
					  const std::string classAlias,
					  std::stringstream & outMessages) const;

	virtual const std::tuple<const std::string, const std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>>>
					  createAttributeList(const std::shared_ptr<const UML::StructuredClassifiers::Class> c,
					    bool writeComplexTypes,
					    bool isPublicOnly,
					    const std::string & indent)
					  const;

	virtual const std::tuple<const std::string, std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>>>
					  addAttribute(const std::shared_ptr<const UML::Classification::Property> a,
					    bool writeComplexTypes)
					  const;

	virtual const std::tuple<const std::string, const std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>>>
					  createOperationList(const std::shared_ptr<const UML::StructuredClassifiers::Class> c,
					  const std::string & indent,
					  const std::set<ConfigFlags> & localFlags)
					  const;

	virtual const std::tuple<const std::string, std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>>>
					  addOperation(const std::shared_ptr<const UML::Classification::Operation> o,
					  const std::set<ConfigFlags> & localFlags) const;

	virtual std::string		buildOperationSignature(const std::shared_ptr<const UML::Classification::Operation> op,
					  std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>> & allTypeNames,
					  bool includeClass,
					  bool fullyQualifyClass,
					  bool includeTemplates,
					  bool includeParameters,
					  bool includeParameterNames,
					  bool fullyQualifyParameterTypes,
					  bool includeDefaults) const;

	virtual const std::string	getVisibilityString(UML::CommonStructure::VisibilityKind vk) const;

	virtual const std::tuple<const std::string, const std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>>>
					rebuildTypeString(const std::shared_ptr<const UML::CommonStructure::Type> type,
					  bool qualifyType,
					  bool includeTemplates,
					  bool useTemplateBinding) const;

	virtual bool			isBuiltInType(const std::string & t) const;
	virtual bool			isSimpleDrawableType(const std::shared_ptr<const UML::CommonStructure::NamedElement> & type) const;

	virtual std::string		getTemplateString
					  (const std::shared_ptr<const UML::CommonStructure::TemplateableElement> templatedElement)
					  const;

	virtual void			getTemplateParameterStrings
					  (const std::shared_ptr<const UML::CommonStructure::TemplateableElement> templatedElement,   
					  std::vector<std::string> & parameterStrings) const;

	virtual std::string		getTemplateBindingString
					  (const std::shared_ptr<const UML::CommonStructure::TemplateableElement> templateElement)
					  const;

	virtual void			getTemplateParameterBindingStrings
					  (const std::shared_ptr<const UML::CommonStructure::TemplateableElement> templatedElement,
					  std::vector<std::string> & parameterStrings) const;

	virtual bool			isSequenceClassDrawn(const std::string & name,
					  const std::set<std::shared_ptr<const UML::StructuredClassifiers::Class>> & drawnClasses)
					  const;

	virtual std::tuple<std::shared_ptr<const UML::StructuredClassifiers::Class>, bool /* is new */>
					findActualReceiver(const std::string & receiverName,
					  const std::set<std::shared_ptr<const UML::StructuredClassifiers::Class>> & drawnClasses,
					  const std::vector<std::shared_ptr<UML::StructuredClassifiers::Class>> & allClasses) const;

	virtual const std::string	buildAliasFromName(const std::string & name) const;

	virtual void			fixReceiverName(std::string & name) const;

	virtual bool			drawFunction(SequenceDiagram & diagram,
					  const std::vector<std::shared_ptr<UML::StructuredClassifiers::Class>> & classes,
					  const std::string & className,
					  const std::string & classAlias,
					  const std::string & returnAlias,
					  const std::string & returnOp,
					  const std::shared_ptr<const UML::Classification::Operation> op,
					  bool isFirst) const;

	virtual void			drawSequenceClass(std::stringstream & outClasses,
					  const std::string & name,
					  const std::string & alias,
					  const std::string & typedefs) const;

	virtual std::string		buildQualifiedFunctionIdentifier(const std::string & className,
					  const std::shared_ptr<const UML::Classification::Operation> op) const;

	virtual bool			ifStackContains(const std::vector<std::string> & recursionStack, const std::string & name)
					  const;

	virtual void			extractFunction(SequenceDiagram & diagram,
					  std::shared_ptr<UML::Interactions::MessageOccurrenceSpecification> event,
					  std::shared_ptr<UML::Interactions::Message> message,
					  const std::vector<std::shared_ptr<UML::StructuredClassifiers::Class>> & classes,
					  const std::string & classAlias) const;

	virtual bool			extractStatements(SequenceDiagram & diagram,
					  const std::vector<std::shared_ptr<UML::StructuredClassifiers::Class>> & classes,
					  const std::string & classAlias,
					  const std::string & returnAlias,
					  const std::string & returnOp,
					  std::shared_ptr<UML::Interactions::OccurrenceSpecification> start,
					  std::shared_ptr<UML::Interactions::OccurrenceSpecification> finish) const;

	virtual bool			extractBlock(SequenceDiagram & diagram,
					  std::shared_ptr<UML::Interactions::Message> message,
					  const std::vector<std::shared_ptr<UML::StructuredClassifiers::Class>> & classes,
					  const std::string & classAlias,
					  const std::string & returnAlias,
					  const std::string & returnOp) const;
};

#endif // UMLEXPORTER_H
