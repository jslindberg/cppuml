// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 
// Program:  PlantUML-Generation Plugin
// File:     Stereotypes defined for describing C++ objects
// Date:     27 April 2025
// Author:   J. S. Lindberg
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
