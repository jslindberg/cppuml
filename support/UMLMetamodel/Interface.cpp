///
/// @header UML::SimpleClassifiers::Interface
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
/// @class Interface
///
/// @description
///
/// Interfaces declare coherent services that are implemented by BehavioredClassifiers that implement the Interfaces via InterfaceRealizations.
///
/// Rule:  visibility
/// Description:
///	The visibility of all Features owned by an Interface must be public.
/// Body:
///	feature->forAll(visibility = VisibilityKind::public)
///

#include <Interface.h>

#include <Classifier.h>
#include <Property.h>
#include <Operation.h>
#include <Reception.h>
#include <Interface.h>
#include <ProtocolStateMachine.h>

UML::SimpleClassifiers::Interface::Interface(void)
{
}

const std::vector<std::shared_ptr<UML::Classification::Classifier>> & UML::SimpleClassifiers::Interface::getNestedClassifier(void) const
{
	return _nestedClassifier;
}

void UML::SimpleClassifiers::Interface::addNestedClassifier(std::shared_ptr<UML::Classification::Classifier> newNestedClassifier)
{
	for (std::vector<std::shared_ptr<UML::Classification::Classifier>>::iterator i = _nestedClassifier.begin();
	  i != _nestedClassifier.end();
	  i++)
		if (*i == newNestedClassifier)
			return;

	_nestedClassifier.push_back(newNestedClassifier);

	addOwnedMember(newNestedClassifier);
	// Attribute NestedClassifier subsets the unnavigable association redefinableElement
}

void UML::SimpleClassifiers::Interface::removeNestedClassifier(std::shared_ptr<UML::Classification::Classifier> oldNestedClassifier)
{
	removeOwnedMember(oldNestedClassifier);
	// Attribute NestedClassifier subsets the unnavigable association redefinableElement

	for (std::vector<std::shared_ptr<UML::Classification::Classifier>>::iterator i = _nestedClassifier.begin();
	  i != _nestedClassifier.end();
	  i++)
		if (*i == oldNestedClassifier)
		{
			_nestedClassifier.erase(i);
			return;
		}
}

void UML::SimpleClassifiers::Interface::clearNestedClassifier(void)
{
	for (std::vector<std::shared_ptr<UML::Classification::Classifier>>::iterator i = _nestedClassifier.begin();
	  i != _nestedClassifier.end();
	  i++)
	{
		removeOwnedMember(*i);
		// Attribute NestedClassifier subsets the unnavigable association redefinableElement
	}

	_nestedClassifier.clear();
}

const std::vector<std::shared_ptr<UML::Classification::Property>> & UML::SimpleClassifiers::Interface::getOwnedAttribute(void) const
{
	return _ownedAttribute;
}

void UML::SimpleClassifiers::Interface::addOwnedAttribute(std::shared_ptr<UML::Classification::Property> newOwnedAttribute)
{
	for (std::vector<std::shared_ptr<UML::Classification::Property>>::iterator i = _ownedAttribute.begin();
	  i != _ownedAttribute.end();
	  i++)
		if (*i == newOwnedAttribute)
			return;

	_ownedAttribute.push_back(newOwnedAttribute);

	addAttribute(newOwnedAttribute);
	addOwnedMember(newOwnedAttribute);
}

void UML::SimpleClassifiers::Interface::removeOwnedAttribute(std::shared_ptr<UML::Classification::Property> oldOwnedAttribute)
{
	removeAttribute(oldOwnedAttribute);
	removeOwnedMember(oldOwnedAttribute);

	for (std::vector<std::shared_ptr<UML::Classification::Property>>::iterator i = _ownedAttribute.begin();
	  i != _ownedAttribute.end();
	  i++)
		if (*i == oldOwnedAttribute)
		{
			_ownedAttribute.erase(i);
			return;
		}
}

void UML::SimpleClassifiers::Interface::clearOwnedAttribute(void)
{
	for (std::vector<std::shared_ptr<UML::Classification::Property>>::iterator i = _ownedAttribute.begin();
	  i != _ownedAttribute.end();
	  i++)
	{
		removeAttribute(*i);
		removeOwnedMember(*i);
	}

	_ownedAttribute.clear();
}

const std::vector<std::shared_ptr<UML::Classification::Operation>> & UML::SimpleClassifiers::Interface::getOwnedOperation(void) const
{
	return _ownedOperation;
}

void UML::SimpleClassifiers::Interface::addOwnedOperation(std::shared_ptr<UML::Classification::Operation> newOwnedOperation)
{
	for (std::vector<std::shared_ptr<UML::Classification::Operation>>::iterator i = _ownedOperation.begin();
	  i != _ownedOperation.end();
	  i++)
		if (*i == newOwnedOperation)
			return;

	_ownedOperation.push_back(newOwnedOperation);

	addFeature(newOwnedOperation);
	addOwnedMember(newOwnedOperation);
	// Attribute OwnedOperation subsets the unnavigable association redefinableElement
}

void UML::SimpleClassifiers::Interface::removeOwnedOperation(std::shared_ptr<UML::Classification::Operation> oldOwnedOperation)
{
	removeFeature(oldOwnedOperation);
	removeOwnedMember(oldOwnedOperation);
	// Attribute OwnedOperation subsets the unnavigable association redefinableElement

	for (std::vector<std::shared_ptr<UML::Classification::Operation>>::iterator i = _ownedOperation.begin();
	  i != _ownedOperation.end();
	  i++)
		if (*i == oldOwnedOperation)
		{
			_ownedOperation.erase(i);
			return;
		}
}

void UML::SimpleClassifiers::Interface::clearOwnedOperation(void)
{
	for (std::vector<std::shared_ptr<UML::Classification::Operation>>::iterator i = _ownedOperation.begin();
	  i != _ownedOperation.end();
	  i++)
	{
		removeFeature(*i);
		removeOwnedMember(*i);
		// Attribute OwnedOperation subsets the unnavigable association redefinableElement
	}

	_ownedOperation.clear();
}

const std::vector<std::shared_ptr<UML::SimpleClassifiers::Reception>> & UML::SimpleClassifiers::Interface::getOwnedReception(void) const
{
	return _ownedReception;
}

void UML::SimpleClassifiers::Interface::addOwnedReception(std::shared_ptr<UML::SimpleClassifiers::Reception> newOwnedReception)
{
	for (std::vector<std::shared_ptr<UML::SimpleClassifiers::Reception>>::iterator i = _ownedReception.begin();
	  i != _ownedReception.end();
	  i++)
		if (*i == newOwnedReception)
			return;

	_ownedReception.push_back(newOwnedReception);

	addFeature(newOwnedReception);
	addOwnedMember(newOwnedReception);
}

void UML::SimpleClassifiers::Interface::removeOwnedReception(std::shared_ptr<UML::SimpleClassifiers::Reception> oldOwnedReception)
{
	removeFeature(oldOwnedReception);
	removeOwnedMember(oldOwnedReception);

	for (std::vector<std::shared_ptr<UML::SimpleClassifiers::Reception>>::iterator i = _ownedReception.begin();
	  i != _ownedReception.end();
	  i++)
		if (*i == oldOwnedReception)
		{
			_ownedReception.erase(i);
			return;
		}
}

void UML::SimpleClassifiers::Interface::clearOwnedReception(void)
{
	for (std::vector<std::shared_ptr<UML::SimpleClassifiers::Reception>>::iterator i = _ownedReception.begin();
	  i != _ownedReception.end();
	  i++)
	{
		removeFeature(*i);
		removeOwnedMember(*i);
	}

	_ownedReception.clear();
}

std::shared_ptr<UML::StateMachines::ProtocolStateMachine> UML::SimpleClassifiers::Interface::getProtocol(void) const
{
	return _protocol;
}

void UML::SimpleClassifiers::Interface::setProtocol(std::shared_ptr<UML::StateMachines::ProtocolStateMachine> newProtocol)
{
	_protocol	= newProtocol;

	addOwnedMember(newProtocol);
}

void UML::SimpleClassifiers::Interface::clearProtocol(void)
{
	removeOwnedMember(_protocol);

	_protocol.reset();
}

const std::vector<std::shared_ptr<UML::SimpleClassifiers::Interface>> & UML::SimpleClassifiers::Interface::getRedefinedInterface(void) const
{
	return _redefinedInterface;
}

void UML::SimpleClassifiers::Interface::addRedefinedInterface(std::shared_ptr<UML::SimpleClassifiers::Interface> newRedefinedInterface)
{
	for (std::vector<std::shared_ptr<UML::SimpleClassifiers::Interface>>::iterator i = _redefinedInterface.begin();
	  i != _redefinedInterface.end();
	  i++)
		if (*i == newRedefinedInterface)
			return;

	_redefinedInterface.push_back(newRedefinedInterface);

	addRedefinedClassifier(newRedefinedInterface);
}

void UML::SimpleClassifiers::Interface::removeRedefinedInterface(std::shared_ptr<UML::SimpleClassifiers::Interface> oldRedefinedInterface)
{
	removeRedefinedClassifier(oldRedefinedInterface);

	for (std::vector<std::shared_ptr<UML::SimpleClassifiers::Interface>>::iterator i = _redefinedInterface.begin();
	  i != _redefinedInterface.end();
	  i++)
		if (*i == oldRedefinedInterface)
		{
			_redefinedInterface.erase(i);
			return;
		}
}

void UML::SimpleClassifiers::Interface::clearRedefinedInterface(void)
{
	for (std::vector<std::shared_ptr<UML::SimpleClassifiers::Interface>>::iterator i = _redefinedInterface.begin();
	  i != _redefinedInterface.end();
	  i++)
	{
		removeRedefinedClassifier(*i);
	}

	_redefinedInterface.clear();
}
