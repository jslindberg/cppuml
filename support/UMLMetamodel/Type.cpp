///
/// @header UML::CommonStructure::Type
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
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
