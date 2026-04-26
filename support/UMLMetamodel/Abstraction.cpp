///
/// @header UML::CommonStructure::Abstraction
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class Abstraction
///
/// @description
///
/// An Abstraction is a Relationship that relates two Elements or sets of Elements that represent the same concept at different levels of abstraction or from different viewpoints.
///

#include <Abstraction.h>

#include <OpaqueExpression.h>

UML::CommonStructure::Abstraction::Abstraction(void)
{
}

std::shared_ptr<UML::Values::OpaqueExpression> UML::CommonStructure::Abstraction::getMapping(void) const
{
	return _mapping;
}

void UML::CommonStructure::Abstraction::setMapping(std::shared_ptr<UML::Values::OpaqueExpression> newMapping)
{
	_mapping	= newMapping;

	addOwnedElement(newMapping);
}

void UML::CommonStructure::Abstraction::clearMapping(void)
{
	removeOwnedElement(_mapping);

	_mapping.reset();
}
