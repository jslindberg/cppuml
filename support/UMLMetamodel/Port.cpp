///
/// @header UML::StructuredClassifiers::Port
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
/// @class Port
///
/// @description
///
/// A Port is a property of an EncapsulatedClassifier that specifies a distinct interaction point between that EncapsulatedClassifier and its environment or between the (behavior of the) EncapsulatedClassifier and its internal parts. Ports are connected to Properties of the EncapsulatedClassifier by Connectors through which requests can be made to invoke BehavioralFeatures. A Port may specify the services an EncapsulatedClassifier provides (offers) to its environment as well as the services that an EncapsulatedClassifier expects (requires) of its environment.  A Port may have an associated ProtocolStateMachine.
///
/// Rule:  port_aggregation
/// Description:
///	Port.aggregation must be composite.
/// Body:
///	aggregation = AggregationKind::composite
///
/// Rule:  default_value
/// Description:
///	A defaultValue for port cannot be specified when the type of the Port is an Interface.
/// Body:
///	type.oclIsKindOf(Interface) implies defaultValue->isEmpty()
///
/// Rule:  encapsulated_owner
/// Description:
///	All Ports are owned by an EncapsulatedClassifier.
/// Body:
///	owner = encapsulatedClassifier
///

#include <Port.h>

#include <ProtocolStateMachine.h>
#include <Interface.h>
#include <Port.h>

UML::StructuredClassifiers::Port::Port(void) :
  _isBehavior(false),
  _isConjugated(false),
  _isService(false)
{
}

bool UML::StructuredClassifiers::Port::getIsBehavior(void) const
{
	return _isBehavior;
}

void UML::StructuredClassifiers::Port::setIsBehavior(bool newIsBehavior)
{
	_isBehavior	= newIsBehavior;
}

void UML::StructuredClassifiers::Port::clearIsBehavior(void)
{
	_isBehavior	= false;
}

bool UML::StructuredClassifiers::Port::getIsConjugated(void) const
{
	return _isConjugated;
}

void UML::StructuredClassifiers::Port::setIsConjugated(bool newIsConjugated)
{
	_isConjugated	= newIsConjugated;
}

void UML::StructuredClassifiers::Port::clearIsConjugated(void)
{
	_isConjugated	= false;
}

bool UML::StructuredClassifiers::Port::getIsService(void) const
{
	return _isService;
}

void UML::StructuredClassifiers::Port::setIsService(bool newIsService)
{
	_isService	= newIsService;
}

void UML::StructuredClassifiers::Port::clearIsService(void)
{
	_isService	= false;
}

std::shared_ptr<UML::StateMachines::ProtocolStateMachine> UML::StructuredClassifiers::Port::getProtocol(void) const
{
	return _protocol;
}

void UML::StructuredClassifiers::Port::setProtocol(std::shared_ptr<UML::StateMachines::ProtocolStateMachine> newProtocol)
{
	_protocol	= newProtocol;
}

void UML::StructuredClassifiers::Port::clearProtocol(void)
{
	_protocol.reset();
}

const std::vector<std::shared_ptr<UML::SimpleClassifiers::Interface>> & UML::StructuredClassifiers::Port::getProvided(void) const
{
	return _provided;
}

void UML::StructuredClassifiers::Port::addProvided(std::shared_ptr<UML::SimpleClassifiers::Interface> newProvided)
{
	for (std::vector<std::shared_ptr<UML::SimpleClassifiers::Interface>>::iterator i = _provided.begin();
	  i != _provided.end();
	  i++)
		if (*i == newProvided)
			return;

	_provided.push_back(newProvided);
}

void UML::StructuredClassifiers::Port::removeProvided(std::shared_ptr<UML::SimpleClassifiers::Interface> oldProvided)
{
	for (std::vector<std::shared_ptr<UML::SimpleClassifiers::Interface>>::iterator i = _provided.begin();
	  i != _provided.end();
	  i++)
		if (*i == oldProvided)
		{
			_provided.erase(i);
			return;
		}
}

void UML::StructuredClassifiers::Port::clearProvided(void)
{
	_provided.clear();
}

const std::vector<std::shared_ptr<UML::StructuredClassifiers::Port>> & UML::StructuredClassifiers::Port::getRedefinedPort(void) const
{
	return _redefinedPort;
}

void UML::StructuredClassifiers::Port::addRedefinedPort(std::shared_ptr<UML::StructuredClassifiers::Port> newRedefinedPort)
{
	for (std::vector<std::shared_ptr<UML::StructuredClassifiers::Port>>::iterator i = _redefinedPort.begin();
	  i != _redefinedPort.end();
	  i++)
		if (*i == newRedefinedPort)
			return;

	_redefinedPort.push_back(newRedefinedPort);

	addRedefinedProperty(newRedefinedPort);
}

void UML::StructuredClassifiers::Port::removeRedefinedPort(std::shared_ptr<UML::StructuredClassifiers::Port> oldRedefinedPort)
{
	removeRedefinedProperty(oldRedefinedPort);

	for (std::vector<std::shared_ptr<UML::StructuredClassifiers::Port>>::iterator i = _redefinedPort.begin();
	  i != _redefinedPort.end();
	  i++)
		if (*i == oldRedefinedPort)
		{
			_redefinedPort.erase(i);
			return;
		}
}

void UML::StructuredClassifiers::Port::clearRedefinedPort(void)
{
	for (std::vector<std::shared_ptr<UML::StructuredClassifiers::Port>>::iterator i = _redefinedPort.begin();
	  i != _redefinedPort.end();
	  i++)
	{
		removeRedefinedProperty(*i);
	}

	_redefinedPort.clear();
}

const std::vector<std::shared_ptr<UML::SimpleClassifiers::Interface>> & UML::StructuredClassifiers::Port::getRequired(void) const
{
	return _required;
}

void UML::StructuredClassifiers::Port::addRequired(std::shared_ptr<UML::SimpleClassifiers::Interface> newRequired)
{
	for (std::vector<std::shared_ptr<UML::SimpleClassifiers::Interface>>::iterator i = _required.begin();
	  i != _required.end();
	  i++)
		if (*i == newRequired)
			return;

	_required.push_back(newRequired);
}

void UML::StructuredClassifiers::Port::removeRequired(std::shared_ptr<UML::SimpleClassifiers::Interface> oldRequired)
{
	for (std::vector<std::shared_ptr<UML::SimpleClassifiers::Interface>>::iterator i = _required.begin();
	  i != _required.end();
	  i++)
		if (*i == oldRequired)
		{
			_required.erase(i);
			return;
		}
}

void UML::StructuredClassifiers::Port::clearRequired(void)
{
	_required.clear();
}

std::vector<std::shared_ptr<UML::SimpleClassifiers::Interface>> UML::StructuredClassifiers::Port::provided(void)
{
	//
	// Behavior:
	//	result = (if isConjugated then basicRequired() else basicProvided() endif)
	//
	return std::vector<std::shared_ptr<UML::SimpleClassifiers::Interface>>();
}

std::vector<std::shared_ptr<UML::SimpleClassifiers::Interface>> UML::StructuredClassifiers::Port::required(void)
{
	//
	// Behavior:
	//	result = (if isConjugated then basicProvided() else basicRequired() endif)
	//
	return std::vector<std::shared_ptr<UML::SimpleClassifiers::Interface>>();
}

std::vector<std::shared_ptr<UML::SimpleClassifiers::Interface>> UML::StructuredClassifiers::Port::basicProvided(void)
{
	//
	// Behavior:
	//	result = (if type.oclIsKindOf(Interface) 
	//	  then type.oclAsType(Interface)->asSet() 
	//	  else type.oclAsType(Classifier).allRealizedInterfaces() 
	//	  endif)
	//
	return std::vector<std::shared_ptr<UML::SimpleClassifiers::Interface>>();
}

std::vector<std::shared_ptr<UML::SimpleClassifiers::Interface>> UML::StructuredClassifiers::Port::basicRequired(void)
{
	//
	// Behavior:
	//	result = ( type.oclAsType(Classifier).allUsedInterfaces() )
	//
	return std::vector<std::shared_ptr<UML::SimpleClassifiers::Interface>>();
}
