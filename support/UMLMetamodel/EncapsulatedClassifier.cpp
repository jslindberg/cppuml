///
/// @header UML::StructuredClassifiers::EncapsulatedClassifier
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
/// @class EncapsulatedClassifier
///
/// @description
///
/// An EncapsulatedClassifier may own Ports to specify typed interaction points.
///

#include <EncapsulatedClassifier.h>

#include <Port.h>

UML::StructuredClassifiers::EncapsulatedClassifier::EncapsulatedClassifier(void)
{
}

const std::vector<std::shared_ptr<UML::StructuredClassifiers::Port>> & UML::StructuredClassifiers::EncapsulatedClassifier::getOwnedPort(void) const
{
	return _ownedPort;
}

void UML::StructuredClassifiers::EncapsulatedClassifier::addOwnedPort(std::shared_ptr<UML::StructuredClassifiers::Port> newOwnedPort)
{
	for (std::vector<std::shared_ptr<UML::StructuredClassifiers::Port>>::iterator i = _ownedPort.begin();
	  i != _ownedPort.end();
	  i++)
		if (*i == newOwnedPort)
			return;

	_ownedPort.push_back(newOwnedPort);

	addOwnedAttribute(newOwnedPort);
}

void UML::StructuredClassifiers::EncapsulatedClassifier::removeOwnedPort(std::shared_ptr<UML::StructuredClassifiers::Port> oldOwnedPort)
{
	removeOwnedAttribute(oldOwnedPort);

	for (std::vector<std::shared_ptr<UML::StructuredClassifiers::Port>>::iterator i = _ownedPort.begin();
	  i != _ownedPort.end();
	  i++)
		if (*i == oldOwnedPort)
		{
			_ownedPort.erase(i);
			return;
		}
}

void UML::StructuredClassifiers::EncapsulatedClassifier::clearOwnedPort(void)
{
	for (std::vector<std::shared_ptr<UML::StructuredClassifiers::Port>>::iterator i = _ownedPort.begin();
	  i != _ownedPort.end();
	  i++)
	{
		removeOwnedAttribute(*i);
	}

	_ownedPort.clear();
}

std::vector<std::shared_ptr<UML::StructuredClassifiers::Port>> UML::StructuredClassifiers::EncapsulatedClassifier::ownedPort(void)
{
	//
	// Behavior:
	//	result = (ownedAttribute->select(oclIsKindOf(Port))->collect(oclAsType(Port))->asOrderedSet())
	//
	return std::vector<std::shared_ptr<UML::StructuredClassifiers::Port>>();
}
