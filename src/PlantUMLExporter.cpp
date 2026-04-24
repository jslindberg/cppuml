// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 
// Program:  PlantUML-Generation Plugin
// File:     Concrete PlantUML exporter handle definitions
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

#include "PlantUMLExporter.h"

#include "NameIdentity.h"
#include "PlantUMLClassLetter.h"
#include "PlantUMLGeneralizationLetter.h"
#include "PlantUMLSequenceLetter.h"
#include "UtilityFunctions.h"

#include <Class.h>

PlantUMLExporter::PlantUMLExporter(const UMLConfig & config,
  const std::vector<std::shared_ptr<UML::CommonStructure::Namespace>> & namespaces,
  const std::vector<std::shared_ptr<UML::StructuredClassifiers::Class>> & classes) :
	m_context{config, namespaces, classes},
	m_commentWriter(m_textHelpers),
	m_relationshipWriter(m_textHelpers),
	m_classNodeWriter(m_textHelpers)
{
	for (const LetterSpec & spec : buildLetterSpecs())
		m_letters.emplace_back(createLetter(spec));
}

void PlantUMLExporter::writeUML(void) const
{
	for (const std::unique_ptr<UMLLetter> & letter : m_letters)
		letter->writeUML();
}

std::vector<LetterSpec> PlantUMLExporter::buildLetterSpecs(void) const
{
	std::vector<LetterSpec> specs;
	const UMLConfig & config(m_context.config);
	bool outputGenerated(false);

	if (config.hasDiagram(DiagramTypes::CLASS) && !m_context.classes.empty())
	{
		specs.push_back({LetterKind::Class, config.getOutputFilename(), {}, {}});
		outputGenerated = true;
	}
	else if (config.hasDiagram(DiagramTypes::SEQUENCE))
	{
		specs.push_back({LetterKind::Sequence, config.getOutputFilename(), {}, {}});
		outputGenerated = true;
	}
	else if (config.hasDiagram(DiagramTypes::ANCESTOR))
	{
		specs.push_back({LetterKind::Ancestor, config.getOutputFilename(), {}, {}});
		outputGenerated = true;
	}
	else if (config.hasDiagram(DiagramTypes::DESCENDANT))
	{
		specs.push_back({LetterKind::Descendant, config.getOutputFilename(), {}, {}});
		outputGenerated = true;
	}
	else if (config.hasDiagram(DiagramTypes::PARENTCHILD))
	{
		specs.push_back({LetterKind::ParentChild, config.getOutputFilename(), {}, {}});
		outputGenerated = true;
	}

	(void)outputGenerated;

	for (const UMLConfig::DiagramDescription & description : config.getClassDiagrams())
		specs.push_back({LetterKind::Class, description.first, description.second, {}});

	for (const UMLConfig::DiagramDescription & description : config.getSequenceDiagrams())
	{
		std::set<std::string> targetClasses;
		std::set<std::string> targetFunctions;

		for (const std::string & function : description.second)
		{
			std::string::size_type functionIndex(function.rfind("::"));

			if (functionIndex == std::string::npos)
			{
				targetClasses.insert(config.getUtilityPseudoclass());
				targetFunctions.insert(function);
			}
			else
			{
				std::string	className(function.substr(0, functionIndex));
				bool		isKnownClass(false);

				for (const std::shared_ptr<UML::StructuredClassifiers::Class> & candidate : m_context.classes)
					if (candidate && buildQualifiedName(candidate) == className)
					{
						isKnownClass = true;
						break;
					}

				if (isKnownClass)
				{
					targetClasses.insert(className);
					targetFunctions.insert(function.substr(functionIndex + 2));
				}
				else
				{
					targetClasses.insert(function.substr(functionIndex + 2).starts_with("operator") ?
					  config.getOperatorPseudoclass() : config.getUtilityPseudoclass());
					targetFunctions.insert(function);
				}
			}
		}

		specs.push_back({LetterKind::Sequence, description.first, targetClasses, targetFunctions});
	}

	for (const UMLConfig::DiagramDescription & description : config.getAncestorDiagrams())
		specs.push_back({LetterKind::Ancestor, description.first, description.second, {}});

	for (const UMLConfig::DiagramDescription & description : config.getDescendantDiagrams())
		specs.push_back({LetterKind::Descendant, description.first, description.second, {}});

	for (const UMLConfig::DiagramDescription & description : config.getParentChildDiagrams())
		specs.push_back({LetterKind::ParentChild, description.first, description.second, {}});

	return specs;
}

std::unique_ptr<UMLLetter> PlantUMLExporter::createLetter(const LetterSpec & spec) const
{
	switch (spec.kind)
	{
	case LetterKind::Class:
		return std::make_unique<PlantUMLClassLetter>
		  (m_context, spec, m_textHelpers, m_commentWriter, m_relationshipWriter, m_classNodeWriter);
	case LetterKind::Sequence:
		return std::make_unique<PlantUMLSequenceLetter>(m_context, spec, m_textHelpers);
	case LetterKind::Ancestor:
	case LetterKind::Descendant:
	case LetterKind::ParentChild:
		return std::make_unique<PlantUMLGeneralizationLetter>
		  (m_context, spec, m_textHelpers, m_commentWriter, m_relationshipWriter, m_classNodeWriter);
	}

	return std::unique_ptr<UMLLetter>();
}
