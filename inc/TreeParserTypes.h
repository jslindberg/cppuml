// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 
// Program:  PlantUML-Generation Plugin
// File:     Parsed data management types
// Date:     20 August 2025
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
#ifndef TREEPARSERTYPES_H
#define TREEPARSERTYPES_H

#include <compare>
#include <memory>
#include <string>
#include <vector>

class ClassImpl;

namespace UML
{
	namespace CommonStructure
	{
		class Namespace;
	}

	namespace Interactions
	{
		class Interaction;
	}
}

struct SourceSpanKey
{
	std::string	filename;
	unsigned	startLineNumber;
	unsigned	startColumnNumber;
	unsigned	endLineNumber;
	unsigned	endColumnNumber;

	auto operator<=>(const SourceSpanKey &) const = default;
};

struct NamespaceRecord
{
	std::string						fullyQualifiedName;
	std::vector<std::string>				nameParts;
	std::shared_ptr<UML::CommonStructure::Namespace>	node;
};

typedef std::vector<std::shared_ptr<NamespaceRecord>>						NamespaceList;

struct ClassRecord
{
	std::string			fullyQualifiedName;
	std::vector<std::string>	nameParts;
	std::shared_ptr<ClassImpl>	node;
	bool				fullyInitialized	= false;
	bool				suppressExport		= false;
};

typedef std::vector<std::shared_ptr<ClassRecord>>						ClassList;

struct DummyEndpointRecord
{
	std::string						fullyQualifiedName;
	std::shared_ptr<UML::Interactions::Interaction>	interaction;
};

#endif // TREEPARSERTYPES_H
