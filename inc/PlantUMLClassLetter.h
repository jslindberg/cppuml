// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / /
#ifndef PLANTUMLCLASSLETTER_H
#define PLANTUMLCLASSLETTER_H

#include "PlantUMLHelpers.h"
#include "UMLExporter.h"
#include "UMLLetter.h"

class PlantUMLClassLetter : public UMLLetter
{
public:
	PlantUMLClassLetter(const UMLExportContext & context,
	  const LetterSpec & spec,
	  const PlantUMLTextHelpers & textHelpers,
	  const PlantUMLCommentWriter & commentWriter,
	  const PlantUMLRelationshipWriter & relationshipWriter,
	  const PlantUMLClassNodeWriter & classNodeWriter);

	void	writeUML(void) const override;
private:
	void				removeNSClasses(std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>> & types,
					  const std::string & topLevelNS) const;
	void				generateGeneralizations(const std::shared_ptr<const UML::StructuredClassifiers::Class> c,
					  bool isConcrete,
					  GenVisFlags genVisFlag,
					  std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>> & drawnClasses,
					  std::stringstream & outClasses,
					  std::stringstream & outGeneralizations,
					  std::set<std::string> & writtenGeneralizations) const;
	void				generateBindingRealizations
					  (std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>> & types,
					  std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>> & drawnClasses,
					  std::stringstream & outClasses,
					  std::stringstream & outGeneralizations,
					  std::set<std::string> & writtenGeneralizations) const;
	const std::tuple<const std::string, const std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>>>
					createAttributeList(const std::shared_ptr<const UML::StructuredClassifiers::Class> c,
					  bool writeComplexTypes,
					  bool isPublicOnly,
					  const std::string & indent) const;
	const std::tuple<const std::string, std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>>>
					addAttribute(const std::shared_ptr<const UML::Classification::Property> a,
					  bool writeComplexTypes) const;
	const std::tuple<const std::string, const std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>>>
					createOperationList(const std::shared_ptr<const UML::StructuredClassifiers::Class> c,
					  const std::string & indent,
					  const std::set<ConfigFlags> & localFlags) const;
	const std::tuple<const std::string, std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>>>
					addOperation(const std::shared_ptr<const UML::Classification::Operation> o,
					  const std::set<ConfigFlags> & localFlags) const;

	const UMLExportContext &		m_context;
	LetterSpec				m_spec;
	const PlantUMLTextHelpers &		m_textHelpers;
	const PlantUMLCommentWriter &		m_commentWriter;
	const PlantUMLRelationshipWriter &	m_relationshipWriter;
	const PlantUMLClassNodeWriter &		m_classNodeWriter;
};

#endif // PLANTUMLCLASSLETTER_H
