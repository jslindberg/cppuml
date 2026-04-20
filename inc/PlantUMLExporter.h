// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / /
#ifndef PLANTUMLEXPORTER_H
#define PLANTUMLEXPORTER_H

#include "PlantUMLHelpers.h"
#include "UMLExporter.h"

#include <memory>

class PlantUMLExporter : public UMLExporter
{
public:
	PlantUMLExporter(const UMLConfig & config,
	  const std::vector<std::shared_ptr<UML::CommonStructure::Namespace>> & namespaces,
	  const std::vector<std::shared_ptr<UML::StructuredClassifiers::Class>> & classes);

	void	writeUML(void) const override;
protected:
	std::vector<LetterSpec>			buildLetterSpecs(void) const;
	virtual std::unique_ptr<UMLLetter>	createLetter(const LetterSpec & spec) const;
private:
	UMLExportContext		m_context;
	PlantUMLTextHelpers		m_textHelpers;
	PlantUMLCommentWriter		m_commentWriter;
	PlantUMLRelationshipWriter	m_relationshipWriter;
	PlantUMLClassNodeWriter		m_classNodeWriter;
};

#endif // PLANTUMLEXPORTER_H
