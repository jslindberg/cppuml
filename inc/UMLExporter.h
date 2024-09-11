// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 
// Program:  PlantUML-Generation Plugin
// File:     Format agnostic UML generation parts
// Date:     21 July 2024
// Author:   J. S. Lindberg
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
}

class UMLConfig;

class UMLExporter
{
public:
	virtual void	writeUML(const UMLConfig & config,
	  const std::vector<std::shared_ptr<UML::CommonStructure::Namespace>> & namespaces,
	  const std::vector<std::shared_ptr<UML::StructuredClassifiers::Class>> & classes) const;
protected:
	virtual void	generateClassDiagram(const UMLConfig & config,
	  const std::vector<std::shared_ptr<UML::CommonStructure::Namespace>> & namespaces,
	  const std::vector<std::shared_ptr<UML::StructuredClassifiers::Class>> & classes,
	  std::stringstream & umlString) const;
	virtual void	generateSequenceDiagram(const UMLConfig & config,
	  const std::vector<std::shared_ptr<UML::CommonStructure::Namespace>> & namespaces,
	  const std::vector<std::shared_ptr<UML::StructuredClassifiers::Class>> & classes,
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

	virtual void			generateGeneralizations(const std::shared_ptr<const UML::StructuredClassifiers::Class> c,
					  bool isConcrete,
					  std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>> & drawnClasses,
					  std::stringstream & outClasses,
					  std::stringstream & outGeneralizations,
					  std::set<std::string> & writtenGeneralizations) const;

	virtual void			generateBindingRealizations
					  (std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>> & types,
					  std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>> & drawnClasses,
					  std::stringstream & outClasses,
					  std::stringstream & outGeneralizations,
					  std::set<std::string> & writtenGeneralizations) const;

	virtual void			addAssociation(std::shared_ptr<const UML::CommonStructure::NamedElement> fromClass,
					  std::shared_ptr<const UML::CommonStructure::NamedElement> toClass,
					  std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>> & drawnClasses,
					  std::stringstream & outClasses,
					  std::stringstream & outAssociations,
					  const std::string & associationString,
					  std::set<std::string> & writtenAssociations) const;

	virtual void			addComments(const std::vector<std::shared_ptr<UML::CommonStructure::Comment>> & comments,
					  bool drawLocationComments,
					  const std::string & commentOwner,
					  std::stringstream & outComments) const;

	virtual const std::tuple<const std::string, const std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>>>
					  createAttributeList(const std::shared_ptr<const UML::StructuredClassifiers::Class> c,
					    bool writeComplexTypes,
					    const std::string & indent)
					  const;

	virtual const std::tuple<const std::string, std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>>>
					  addAttribute(const std::shared_ptr<const UML::Classification::Property> a,
					    bool writeComplexTypes)
					  const;

	virtual const std::tuple<const std::string, const std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>>>
					  createOperationList(const std::shared_ptr<const UML::StructuredClassifiers::Class> c,
					  const std::string & indent)
					  const;

	virtual const std::tuple<const std::string, std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>>>
					  addOperation(const std::shared_ptr<const UML::Classification::Operation> o) const;

	virtual const std::string	getVisibilityString(UML::CommonStructure::VisibilityKind vk) const;

	virtual const std::tuple<const std::string, const std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>>>
					rebuildTypeString(const std::shared_ptr<const UML::CommonStructure::Type> type) const;

	virtual bool			isBuiltInType(const std::string & t) const;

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
};

#endif // UMLEXPORTER_H
