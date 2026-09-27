// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 
// Program:  PlantUML-Generation Plugin
// File:     Concrete PlantUML exporter handle declaration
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
#ifndef PLANTUMLEXPORTER_H
#define PLANTUMLEXPORTER_H

#include "UMLExporter.h"

#include <memory>

class PlantUMLExporter : public UMLExporter
{
public:
	//
	// Construct the concrete PlantUML exporter over the parsed namespace and class sets.
	//
	PlantUMLExporter(const UMLConfig & config,
	  const std::vector<std::shared_ptr<UML::CommonStructure::Namespace>> & namespaces,
	  const std::vector<std::shared_ptr<UML::StructuredClassifiers::Class>> & classes);

	~PlantUMLExporter() override { m_letters.clear(); }
	PlantUMLExporter(const PlantUMLExporter &) = delete;
	PlantUMLExporter & operator=(const PlantUMLExporter &) = delete;
	PlantUMLExporter(PlantUMLExporter &&) = delete;
	PlantUMLExporter & operator=(PlantUMLExporter &&) = delete;

	//
	// Write each configured PlantUML diagram to its destination.
	//
	void	writeUML(void) const override;
protected:
	//
	// Build the ordered list of diagram letters requested by the current configuration.
	//
	std::vector<LetterSpec>			buildLetterSpecs(void) const;
	//
	// Create the concrete letter implementation for one planned diagram.
	//
	virtual std::unique_ptr<UMLLetter>	createLetter(const LetterSpec & spec) const;
private:
	UMLExportContext		m_context;
};

#endif // PLANTUMLEXPORTER_H
