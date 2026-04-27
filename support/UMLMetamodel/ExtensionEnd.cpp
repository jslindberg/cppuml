///
/// @header UML::Packages::ExtensionEnd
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
/// @class ExtensionEnd
///
/// @description
///
/// An extension end is used to tie an extension to a stereotype when extending a metaclass.
/// The default multiplicity of an extension end is 0..1.
///
/// Rule:  multiplicity
/// Description:
///	The multiplicity of ExtensionEnd is 0..1 or 1.
/// Body:
///	(lowerBound() = 0 or lowerBound() = 1) and upperBound() = 1
///
/// Rule:  aggregation
/// Description:
///	The aggregation of an ExtensionEnd is composite.
/// Body:
///	self.aggregation = AggregationKind::composite
///

#include <ExtensionEnd.h>

#include <Stereotype.h>

UML::Packages::ExtensionEnd::ExtensionEnd(void)
{
}

std::shared_ptr<UML::Packages::Stereotype> UML::Packages::ExtensionEnd::getTypeRedefined(void) const
{
	return std::dynamic_pointer_cast<UML::Packages::Stereotype>(getType());
}

void UML::Packages::ExtensionEnd::setTypeRedefined(std::shared_ptr<UML::Packages::Stereotype> newType)
{
	UML::CommonStructure::TypedElement::setType(newType);
}

void UML::Packages::ExtensionEnd::clearTypeRedefined(void)
{
	UML::CommonStructure::TypedElement::clearType();
}

long UML::Packages::ExtensionEnd::lowerBound(void)
{
	//
	// Behavior:
	//	result = (if lowerValue=null then 0 else lowerValue.integerValue() endif)
	//
	return 0;
}
