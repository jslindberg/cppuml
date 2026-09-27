// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / /
// Program:  PlantUML-Generation Plugin
// File:     Exporter interface and shared export planning types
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
#ifndef UMLEXPORTER_H
#define UMLEXPORTER_H

#include "UMLLetter.h"
#include "UMLConfig.h"

#include <memory>
#include <set>
#include <string>
#include <vector>

namespace UML
{
	namespace CommonStructure
	{
		class Namespace;
	}
	namespace StructuredClassifiers
	{
		class Class;
	}
}

class UMLConfig;
enum class LetterKind
{
	Class,
	Sequence,
	Ancestor,
	Descendant,
	ParentChild
};

struct LetterSpec
{
	LetterKind		kind;
	std::string		filename;
	std::set<std::string>	selectedClasses;
	std::set<std::string>	selectedFunctions;
};

struct UMLExportContext
{
	const UMLConfig config;
	std::vector<std::shared_ptr<UML::CommonStructure::Namespace>> namespaces;
	std::vector<std::shared_ptr<UML::StructuredClassifiers::Class>> classes;
};

class UMLExporter
{
public:
	virtual ~UMLExporter() = default;
	virtual void	writeUML(void) const = 0;
protected:
	std::vector<std::unique_ptr<UMLLetter>>	m_letters;
};

#endif // UMLEXPORTER_H
