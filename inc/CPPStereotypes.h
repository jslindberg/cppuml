// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 
// Program:  PlantUML-Generation Plugin
// File:     Stereotypes defined for describing C++ objects
// Date:     27 April 2025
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
#include <Stereotype.h>

class StereotypeVirtual : public UML::Packages::Stereotype {};
class StereotypeUnion : public UML::Packages::Stereotype {};
class StereotypeImplicit : public UML::Packages::Stereotype {};
class StereotypeFriend : public UML::Packages::Stereotype {};
class StereotypeMutable : public UML::Packages::Stereotype {};
class StereotypeConst : public UML::Packages::Stereotype {};
class StereotypeVolatile : public UML::Packages::Stereotype {};
class StereotypeLValueRefQualified : public UML::Packages::Stereotype {};
class StereotypeRValueRefQualified : public UML::Packages::Stereotype {};
class StereotypeVariadic : public UML::Packages::Stereotype {};

// Used for Generalizations and other concepts that are not NamedElements.
class StereotypeVisibility : public UML::Packages::Stereotype
{
public:
	StereotypeVisibility(UML::CommonStructure::VisibilityKind v) : m_visibility(v)	{}

	virtual UML::CommonStructure::VisibilityKind	getVisibility(void)		{ return m_visibility; }
private:
	UML::CommonStructure::VisibilityKind	m_visibility;
};

// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 
