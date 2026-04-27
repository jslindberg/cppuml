///
/// @header UML::Packages::Extension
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
/// @class Extension
///
/// @description
///
/// An extension is used to indicate that the properties of a metaclass are extended through a stereotype, and gives the ability to flexibly add (and later remove) stereotypes to classes.
///
/// Rule:  non_owned_end
/// Description:
///	The non-owned end of an Extension is typed by a Class.
/// Body:
///	metaclassEnd()->notEmpty() and metaclassEnd().type.oclIsKindOf(Class)
///
/// Rule:  is_binary
/// Description:
///	An Extension is binary, i.e., it has only two memberEnds.
/// Body:
///	memberEnd->size() = 2
///

#include <Extension.h>

#include <Class.h>
#include <ExtensionEnd.h>
#include <Property.h>

UML::Packages::Extension::Extension(void)
{
}

bool UML::Packages::Extension::getIsRequired(void) const
{
	return _isRequired;
}

void UML::Packages::Extension::setIsRequired(bool newIsRequired)
{
	_isRequired	= newIsRequired;
}

void UML::Packages::Extension::clearIsRequired(void)
{
	_isRequired	= false;
}

std::shared_ptr<UML::StructuredClassifiers::Class> UML::Packages::Extension::getMetaclass(void) const
{
	return _metaclass;
}

void UML::Packages::Extension::setMetaclass(std::shared_ptr<UML::StructuredClassifiers::Class> newMetaclass)
{
	_metaclass	= newMetaclass;
}

void UML::Packages::Extension::clearMetaclass(void)
{
	_metaclass.reset();
}

std::shared_ptr<UML::Packages::ExtensionEnd> UML::Packages::Extension::getOwnedEndRedefined(void) const
{
	return std::dynamic_pointer_cast<UML::Packages::ExtensionEnd>(getOwnedEnd().empty() ?
	  nullptr : getOwnedEnd()[0]);
}

void UML::Packages::Extension::setOwnedEndRedefined(std::shared_ptr<UML::Packages::ExtensionEnd> newOwnedEnd)
{
	UML::StructuredClassifiers::Association::clearOwnedEnd();
	UML::StructuredClassifiers::Association::addOwnedEnd(newOwnedEnd);
}

void UML::Packages::Extension::clearOwnedEndRedefined(void)
{
	UML::StructuredClassifiers::Association::clearOwnedEnd();
}

bool UML::Packages::Extension::isRequired(void)
{
	//
	// Behavior:
	//	result = (ownedEnd.lowerBound() = 1)
	//
	return 0;
}

std::shared_ptr<UML::StructuredClassifiers::Class> UML::Packages::Extension::metaclass(void)
{
	//
	// Behavior:
	//	result = (metaclassEnd().type.oclAsType(Class))
	//
	return std::shared_ptr<UML::StructuredClassifiers::Class>();
}

std::shared_ptr<UML::Classification::Property> UML::Packages::Extension::metaclassEnd(void)
{
	//
	// Behavior:
	//	result = (memberEnd->reject(p | ownedEnd->includes(p.oclAsType(ExtensionEnd)))->any(true))
	//
	return std::shared_ptr<UML::Classification::Property>();
}
