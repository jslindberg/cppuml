///
/// @header UML::CommonStructure::TypedElement
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class TypedElement
///
/// @description
///
/// A TypedElement is a NamedElement that may have a Type specified for it.
///

#include <TypedElement.h>

#include <Type.h>

UML::CommonStructure::TypedElement::TypedElement(void)
{
}

std::shared_ptr<UML::CommonStructure::Type> UML::CommonStructure::TypedElement::getType(void) const
{
	return _type;
}

void UML::CommonStructure::TypedElement::setType(std::shared_ptr<UML::CommonStructure::Type> newType)
{
	_type	= newType;
}

void UML::CommonStructure::TypedElement::clearType(void)
{
	_type.reset();
}
