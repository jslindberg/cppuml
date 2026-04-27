///
/// @header UML::CommonStructure::Type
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
/// @class Type
///
/// @description
///
/// A Type constrains the values represented by a TypedElement.
///

#include <Type.h>

#include <Package.h>
#include <Type.h>

UML::CommonStructure::Type::Type(void)
{
}

std::shared_ptr<UML::Packages::Package> UML::CommonStructure::Type::getPackage(void) const
{
	return _package;
}

void UML::CommonStructure::Type::setPackage(std::shared_ptr<UML::Packages::Package> newPackage)
{
	_package	= newPackage;

	// Attribute Package subsets the unnavigable association owningPackage
}

void UML::CommonStructure::Type::clearPackage(void)
{
	// Attribute Package subsets the unnavigable association owningPackage

	_package.reset();
}

bool UML::CommonStructure::Type::conformsTo(const std::shared_ptr<UML::CommonStructure::Type> & other)
{
	//
	// Behavior:
	//	result = (false)
	//
	return 0;
}
