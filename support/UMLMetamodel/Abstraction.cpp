///
/// @header UML::CommonStructure::Abstraction
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// cppuml is free software: you can redistribute it and/or modify it under the
/// terms of the GNU Lesser General Public License as published by the Free
/// Software Foundation, either version 3 of the License, or (at your option)
/// any later version.
///
/// cppuml is distributed in the hope that it will be useful, but WITHOUT ANY
/// WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR
/// A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more
/// details.
///
/// You should have received a copy of the GNU Lesser General Public License
/// along with cppuml. If not, see <https://www.gnu.org/licenses/>.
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
