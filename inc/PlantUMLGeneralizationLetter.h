// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 
// Program:  PlantUML-Generation Plugin
// File:     Generalization diagram output letter declaration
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
#ifndef PLANTUMLGENERALIZATIONLETTER_H
#define PLANTUMLGENERALIZATIONLETTER_H

#include "UMLExporter.h"
#include "UMLLetter.h"

#include <memory>
#include <set>

class PlantUMLClassNodeWriter;
class PlantUMLCommentWriter;
class PlantUMLRelationshipWriter;
class PlantUMLTextHelpers;

namespace UML
{
	namespace StructuredClassifiers
	{
		class Class;
	}
}

class PlantUMLGeneralizationLetter : public UMLLetter
{
public:
	//
	// Construct the generalization-diagram letter with the shared export context and helper services.
	//
	PlantUMLGeneralizationLetter(const UMLExportContext & context,
	  const LetterSpec & spec,
	  const PlantUMLTextHelpers & textHelpers,
	  const PlantUMLCommentWriter & commentWriter,
	  const PlantUMLRelationshipWriter & relationshipWriter,
	  const PlantUMLClassNodeWriter & classNodeWriter);

	//
	// Write the complete PlantUML ancestor, descendant, or parent-child diagram for this letter.
	//
	void	writeUML(void) const override;
private:
	enum class GeneralizationMode
	{
		Ancestor,
		Descendant,
		ParentChild
	};

	//
	// Collect every ancestor class reachable from the configured seed classes.
	//
	void			gatherAncestors(std::set<std::shared_ptr<UML::StructuredClassifiers::Class>> & ancestors) const;
	//
	// Collect every descendant class reachable from the configured seed classes.
	//
	void			gatherDescendants(std::set<std::shared_ptr<UML::StructuredClassifiers::Class>> & descendants) const;
	//
	// Map the letter specification kind onto the concrete generalization traversal mode.
	//
	GeneralizationMode	getMode(void) const;

	const UMLExportContext &		m_context;
	LetterSpec				m_spec;
	const PlantUMLTextHelpers &		m_textHelpers;
	const PlantUMLCommentWriter &		m_commentWriter;
	const PlantUMLRelationshipWriter &	m_relationshipWriter;
	const PlantUMLClassNodeWriter &		m_classNodeWriter;
};

#endif // PLANTUMLGENERALIZATIONLETTER_H
