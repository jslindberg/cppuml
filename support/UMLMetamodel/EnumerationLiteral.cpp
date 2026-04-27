///
/// @header UML::SimpleClassifiers::EnumerationLiteral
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
/// @class EnumerationLiteral
///
/// @description
///
/// An EnumerationLiteral is a user-defined data value for an Enumeration.
///

#include <EnumerationLiteral.h>

#include <Enumeration.h>

UML::SimpleClassifiers::EnumerationLiteral::EnumerationLiteral(void)
{
}

std::shared_ptr<UML::SimpleClassifiers::Enumeration> UML::SimpleClassifiers::EnumerationLiteral::getClassifierRedefined(void) const
{
	return std::dynamic_pointer_cast<UML::SimpleClassifiers::Enumeration>(getClassifier().empty() ?
	  nullptr : getClassifier()[0]);
}

void UML::SimpleClassifiers::EnumerationLiteral::setClassifierRedefined(std::shared_ptr<UML::SimpleClassifiers::Enumeration> newClassifier)
{
	UML::Classification::InstanceSpecification::clearClassifier();
	UML::Classification::InstanceSpecification::addClassifier(newClassifier);
}

void UML::SimpleClassifiers::EnumerationLiteral::clearClassifierRedefined(void)
{
	UML::Classification::InstanceSpecification::clearClassifier();
}

std::shared_ptr<UML::SimpleClassifiers::Enumeration> UML::SimpleClassifiers::EnumerationLiteral::getEnumeration(void) const
{
	return _enumeration;
}

void UML::SimpleClassifiers::EnumerationLiteral::setEnumeration(std::shared_ptr<UML::SimpleClassifiers::Enumeration> newEnumeration)
{
	_enumeration	= newEnumeration;

	setNamespaceKW(newEnumeration);
}

void UML::SimpleClassifiers::EnumerationLiteral::clearEnumeration(void)
{
	clearNamespaceKW();

	_enumeration.reset();
}

std::shared_ptr<UML::SimpleClassifiers::Enumeration> UML::SimpleClassifiers::EnumerationLiteral::classifier(void)
{
	//
	// Behavior:
	//	result = (enumeration)
	//
	return std::shared_ptr<UML::SimpleClassifiers::Enumeration>();
}
