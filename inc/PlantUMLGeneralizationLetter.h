// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / /
#ifndef PLANTUMLGENERALIZATIONLETTER_H
#define PLANTUMLGENERALIZATIONLETTER_H

#include "PlantUMLHelpers.h"
#include "UMLExporter.h"
#include "UMLLetter.h"

class PlantUMLGeneralizationLetter : public UMLLetter
{
public:
	PlantUMLGeneralizationLetter(const UMLExportContext & context,
	  const LetterSpec & spec,
	  const PlantUMLTextHelpers & textHelpers,
	  const PlantUMLCommentWriter & commentWriter,
	  const PlantUMLRelationshipWriter & relationshipWriter,
	  const PlantUMLClassNodeWriter & classNodeWriter);

	void	writeUML(void) const override;
private:
	enum class GeneralizationMode
	{
		Ancestor,
		Descendant,
		ParentChild
	};

	void			gatherAncestors(std::set<std::shared_ptr<UML::StructuredClassifiers::Class>> & ancestors) const;
	void			gatherDescendants(std::set<std::shared_ptr<UML::StructuredClassifiers::Class>> & descendants) const;
	GeneralizationMode	getMode(void) const;

	const UMLExportContext &		m_context;
	LetterSpec				m_spec;
	const PlantUMLTextHelpers &		m_textHelpers;
	const PlantUMLCommentWriter &		m_commentWriter;
	const PlantUMLRelationshipWriter &	m_relationshipWriter;
	const PlantUMLClassNodeWriter &		m_classNodeWriter;
};

#endif // PLANTUMLGENERALIZATIONLETTER_H
