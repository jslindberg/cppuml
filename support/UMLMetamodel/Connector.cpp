///
/// @header UML::StructuredClassifiers::Connector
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
/// @class Connector
///
/// @description
///
/// A Connector specifies links that enables communication between two or more instances. In contrast to Associations, which specify links between any instance of the associated Classifiers, Connectors specify links between instances playing the connected parts only.
///
/// Rule:  types
/// Description:
///	The types of the ConnectableElements that the ends of a Connector are attached to must conform to the types of the ends of the Association that types the Connector, if any.
/// Body:
///	type<>null implies 
///	  let noOfEnds : Integer = end->size() in 
///	  (type.memberEnd->size() = noOfEnds) and Sequence{1..noOfEnds}->forAll(i | end->at(i).role.type.conformsTo(type.memberEnd->at(i).type))
///
/// Rule:  roles
/// Description:
///	The ConnectableElements attached as roles to each ConnectorEnd owned by a Connector must be owned or inherited roles of the Classifier that owned the Connector, or they must be Ports of such roles.
/// Body:
///	structuredClassifier <> null
///	and
///	  end->forAll( e | structuredClassifier.allRoles()->includes(e.role)
///	or
///	  e.role.oclIsKindOf(Port) and structuredClassifier.allRoles()->includes(e.partWithPort))
///

#include <Connector.h>

#include <Behavior.h>
#include <ConnectorEnd.h>
#include <Connector.h>
#include <Association.h>

UML::StructuredClassifiers::Connector::Connector(void)
{
}

const std::vector<std::shared_ptr<UML::CommonBehavior::Behavior>> & UML::StructuredClassifiers::Connector::getContract(void) const
{
	return _contract;
}

void UML::StructuredClassifiers::Connector::addContract(std::shared_ptr<UML::CommonBehavior::Behavior> newContract)
{
	for (std::vector<std::shared_ptr<UML::CommonBehavior::Behavior>>::iterator i = _contract.begin();
	  i != _contract.end();
	  i++)
		if (*i == newContract)
			return;

	_contract.push_back(newContract);
}

void UML::StructuredClassifiers::Connector::removeContract(std::shared_ptr<UML::CommonBehavior::Behavior> oldContract)
{
	for (std::vector<std::shared_ptr<UML::CommonBehavior::Behavior>>::iterator i = _contract.begin();
	  i != _contract.end();
	  i++)
		if (*i == oldContract)
		{
			_contract.erase(i);
			return;
		}
}

void UML::StructuredClassifiers::Connector::clearContract(void)
{
	_contract.clear();
}

const std::vector<std::shared_ptr<UML::StructuredClassifiers::ConnectorEnd>> & UML::StructuredClassifiers::Connector::getEnd(void) const
{
	return _end;
}

void UML::StructuredClassifiers::Connector::addEnd(std::shared_ptr<UML::StructuredClassifiers::ConnectorEnd> newEnd)
{
	for (std::vector<std::shared_ptr<UML::StructuredClassifiers::ConnectorEnd>>::iterator i = _end.begin();
	  i != _end.end();
	  i++)
		if (*i == newEnd)
			return;

	_end.push_back(newEnd);

	addOwnedElement(newEnd);
}

void UML::StructuredClassifiers::Connector::removeEnd(std::shared_ptr<UML::StructuredClassifiers::ConnectorEnd> oldEnd)
{
	removeOwnedElement(oldEnd);

	for (std::vector<std::shared_ptr<UML::StructuredClassifiers::ConnectorEnd>>::iterator i = _end.begin();
	  i != _end.end();
	  i++)
		if (*i == oldEnd)
		{
			_end.erase(i);
			return;
		}
}

void UML::StructuredClassifiers::Connector::clearEnd(void)
{
	for (std::vector<std::shared_ptr<UML::StructuredClassifiers::ConnectorEnd>>::iterator i = _end.begin();
	  i != _end.end();
	  i++)
	{
		removeOwnedElement(*i);
	}

	_end.clear();
}

UML::StructuredClassifiers::ConnectorKind UML::StructuredClassifiers::Connector::getKind(void) const
{
	return _kind;
}

void UML::StructuredClassifiers::Connector::setKind(ConnectorKind newKind)
{
	_kind	= newKind;
}

const std::vector<std::shared_ptr<UML::StructuredClassifiers::Connector>> & UML::StructuredClassifiers::Connector::getRedefinedConnector(void) const
{
	return _redefinedConnector;
}

void UML::StructuredClassifiers::Connector::addRedefinedConnector(std::shared_ptr<UML::StructuredClassifiers::Connector> newRedefinedConnector)
{
	for (std::vector<std::shared_ptr<UML::StructuredClassifiers::Connector>>::iterator i = _redefinedConnector.begin();
	  i != _redefinedConnector.end();
	  i++)
		if (*i == newRedefinedConnector)
			return;

	_redefinedConnector.push_back(newRedefinedConnector);

	addRedefinedElement(newRedefinedConnector);
}

void UML::StructuredClassifiers::Connector::removeRedefinedConnector(std::shared_ptr<UML::StructuredClassifiers::Connector> oldRedefinedConnector)
{
	removeRedefinedElement(oldRedefinedConnector);

	for (std::vector<std::shared_ptr<UML::StructuredClassifiers::Connector>>::iterator i = _redefinedConnector.begin();
	  i != _redefinedConnector.end();
	  i++)
		if (*i == oldRedefinedConnector)
		{
			_redefinedConnector.erase(i);
			return;
		}
}

void UML::StructuredClassifiers::Connector::clearRedefinedConnector(void)
{
	for (std::vector<std::shared_ptr<UML::StructuredClassifiers::Connector>>::iterator i = _redefinedConnector.begin();
	  i != _redefinedConnector.end();
	  i++)
	{
		removeRedefinedElement(*i);
	}

	_redefinedConnector.clear();
}

std::shared_ptr<UML::StructuredClassifiers::Association> UML::StructuredClassifiers::Connector::getType(void) const
{
	return _type;
}

void UML::StructuredClassifiers::Connector::setType(std::shared_ptr<UML::StructuredClassifiers::Association> newType)
{
	_type	= newType;
}

void UML::StructuredClassifiers::Connector::clearType(void)
{
	_type.reset();
}

UML::StructuredClassifiers::ConnectorKind UML::StructuredClassifiers::Connector::kind(void)
{
	//
	// Behavior:
	//	result = (if end->exists(
	//	  		role.oclIsKindOf(Port) 
	//	  		and partWithPort->isEmpty()
	//	  		and not role.oclAsType(Port).isBehavior)
	//	  then ConnectorKind::delegation 
	//	  else ConnectorKind::assembly 
	//	  endif)
	//
	return ConnectorKind();
}
