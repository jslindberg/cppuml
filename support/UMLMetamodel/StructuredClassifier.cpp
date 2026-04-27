///
/// @header UML::StructuredClassifiers::StructuredClassifier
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
/// @class StructuredClassifier
///
/// @description
///
/// StructuredClassifiers may contain an internal structure of connected elements each of which plays a role in the overall Behavior modeled by the StructuredClassifier.
///

#include <StructuredClassifier.h>

#include <Property.h>
#include <Connector.h>
#include <ConnectableElement.h>

UML::StructuredClassifiers::StructuredClassifier::StructuredClassifier(void)
{
}

const std::vector<std::shared_ptr<UML::Classification::Property>> & UML::StructuredClassifiers::StructuredClassifier::getOwnedAttribute(void) const
{
	return _ownedAttribute;
}

void UML::StructuredClassifiers::StructuredClassifier::addOwnedAttribute(std::shared_ptr<UML::Classification::Property> newOwnedAttribute)
{
	for (std::vector<std::shared_ptr<UML::Classification::Property>>::iterator i = _ownedAttribute.begin();
	  i != _ownedAttribute.end();
	  i++)
		if (*i == newOwnedAttribute)
			return;

	_ownedAttribute.push_back(newOwnedAttribute);

	addAttribute(newOwnedAttribute);
	addOwnedMember(newOwnedAttribute);
	addRole(newOwnedAttribute);
}

void UML::StructuredClassifiers::StructuredClassifier::removeOwnedAttribute(std::shared_ptr<UML::Classification::Property> oldOwnedAttribute)
{
	removeAttribute(oldOwnedAttribute);
	removeOwnedMember(oldOwnedAttribute);
	removeRole(oldOwnedAttribute);

	for (std::vector<std::shared_ptr<UML::Classification::Property>>::iterator i = _ownedAttribute.begin();
	  i != _ownedAttribute.end();
	  i++)
		if (*i == oldOwnedAttribute)
		{
			_ownedAttribute.erase(i);
			return;
		}
}

void UML::StructuredClassifiers::StructuredClassifier::clearOwnedAttribute(void)
{
	for (std::vector<std::shared_ptr<UML::Classification::Property>>::iterator i = _ownedAttribute.begin();
	  i != _ownedAttribute.end();
	  i++)
	{
		removeAttribute(*i);
		removeOwnedMember(*i);
		removeRole(*i);
	}

	_ownedAttribute.clear();
}

const std::vector<std::shared_ptr<UML::StructuredClassifiers::Connector>> & UML::StructuredClassifiers::StructuredClassifier::getOwnedConnector(void) const
{
	return _ownedConnector;
}

void UML::StructuredClassifiers::StructuredClassifier::addOwnedConnector(std::shared_ptr<UML::StructuredClassifiers::Connector> newOwnedConnector)
{
	for (std::vector<std::shared_ptr<UML::StructuredClassifiers::Connector>>::iterator i = _ownedConnector.begin();
	  i != _ownedConnector.end();
	  i++)
		if (*i == newOwnedConnector)
			return;

	_ownedConnector.push_back(newOwnedConnector);

	addFeature(newOwnedConnector);
	addOwnedMember(newOwnedConnector);
	// Attribute OwnedConnector subsets the unnavigable association redefinableElement
}

void UML::StructuredClassifiers::StructuredClassifier::removeOwnedConnector(std::shared_ptr<UML::StructuredClassifiers::Connector> oldOwnedConnector)
{
	removeFeature(oldOwnedConnector);
	removeOwnedMember(oldOwnedConnector);
	// Attribute OwnedConnector subsets the unnavigable association redefinableElement

	for (std::vector<std::shared_ptr<UML::StructuredClassifiers::Connector>>::iterator i = _ownedConnector.begin();
	  i != _ownedConnector.end();
	  i++)
		if (*i == oldOwnedConnector)
		{
			_ownedConnector.erase(i);
			return;
		}
}

void UML::StructuredClassifiers::StructuredClassifier::clearOwnedConnector(void)
{
	for (std::vector<std::shared_ptr<UML::StructuredClassifiers::Connector>>::iterator i = _ownedConnector.begin();
	  i != _ownedConnector.end();
	  i++)
	{
		removeFeature(*i);
		removeOwnedMember(*i);
		// Attribute OwnedConnector subsets the unnavigable association redefinableElement
	}

	_ownedConnector.clear();
}

const std::vector<std::shared_ptr<UML::Classification::Property>> & UML::StructuredClassifiers::StructuredClassifier::getPart(void) const
{
	return _part;
}

void UML::StructuredClassifiers::StructuredClassifier::addPart(std::shared_ptr<UML::Classification::Property> newPart)
{
	for (std::vector<std::shared_ptr<UML::Classification::Property>>::iterator i = _part.begin();
	  i != _part.end();
	  i++)
		if (*i == newPart)
			return;

	_part.push_back(newPart);
}

void UML::StructuredClassifiers::StructuredClassifier::removePart(std::shared_ptr<UML::Classification::Property> oldPart)
{
	for (std::vector<std::shared_ptr<UML::Classification::Property>>::iterator i = _part.begin();
	  i != _part.end();
	  i++)
		if (*i == oldPart)
		{
			_part.erase(i);
			return;
		}
}

void UML::StructuredClassifiers::StructuredClassifier::clearPart(void)
{
	_part.clear();
}

const std::vector<std::shared_ptr<UML::StructuredClassifiers::ConnectableElement>> & UML::StructuredClassifiers::StructuredClassifier::getRole(void) const
{
	return _role;
}

void UML::StructuredClassifiers::StructuredClassifier::addRole(std::shared_ptr<UML::StructuredClassifiers::ConnectableElement> newRole)
{
	for (std::vector<std::shared_ptr<UML::StructuredClassifiers::ConnectableElement>>::iterator i = _role.begin();
	  i != _role.end();
	  i++)
		if (*i == newRole)
			return;

	_role.push_back(newRole);

	addMember(newRole);
}

void UML::StructuredClassifiers::StructuredClassifier::removeRole(std::shared_ptr<UML::StructuredClassifiers::ConnectableElement> oldRole)
{
	removeMember(oldRole);

	for (std::vector<std::shared_ptr<UML::StructuredClassifiers::ConnectableElement>>::iterator i = _role.begin();
	  i != _role.end();
	  i++)
		if (*i == oldRole)
		{
			_role.erase(i);
			return;
		}
}

void UML::StructuredClassifiers::StructuredClassifier::clearRole(void)
{
	for (std::vector<std::shared_ptr<UML::StructuredClassifiers::ConnectableElement>>::iterator i = _role.begin();
	  i != _role.end();
	  i++)
	{
		removeMember(*i);
	}

	_role.clear();
}

std::vector<std::shared_ptr<UML::Classification::Property>> UML::StructuredClassifiers::StructuredClassifier::part(void)
{
	//
	// Behavior:
	//	result = (ownedAttribute->select(isComposite))
	//
	return std::vector<std::shared_ptr<UML::Classification::Property>>();
}

std::vector<std::shared_ptr<UML::StructuredClassifiers::ConnectableElement>> UML::StructuredClassifiers::StructuredClassifier::allRoles(void)
{
	//
	// Behavior:
	//	result = (allFeatures()->select(oclIsKindOf(ConnectableElement))->collect(oclAsType(ConnectableElement))->asSet())
	//
	return std::vector<std::shared_ptr<UML::StructuredClassifiers::ConnectableElement>>();
}
