///
/// @header UML::StructuredClassifiers::ConnectorEnd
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
/// @class ConnectorEnd
///
/// @description
///
/// A ConnectorEnd is an endpoint of a Connector, which attaches the Connector to a ConnectableElement.
///
/// Rule:  role_and_part_with_port
/// Description:
///	If a ConnectorEnd references a partWithPort, then the role must be a Port that is defined or inherited by the type of the partWithPort.
/// Body:
///	partWithPort->notEmpty() implies 
///	  (role.oclIsKindOf(Port) and partWithPort.type.oclAsType(Namespace).member->includes(role))
///
/// Rule:  part_with_port_empty
/// Description:
///	If a ConnectorEnd is attached to a Port of the containing Classifier, partWithPort will be empty.
/// Body:
///	(role.oclIsKindOf(Port) and role.owner = connector.owner) implies partWithPort->isEmpty()
///
/// Rule:  multiplicity
/// Description:
///	The multiplicity of the ConnectorEnd may not be more general than the multiplicity of the corresponding end of the Association typing the owning Connector, if any.
/// Body:
///	self.compatibleWith(definingEnd)
///
/// Rule:  self_part_with_port
/// Description:
///	The Property held in self.partWithPort must not be a Port.
/// Body:
///	partWithPort->notEmpty() implies not partWithPort.oclIsKindOf(Port)
///

#include <ConnectorEnd.h>

#include <Property.h>
#include <ConnectableElement.h>

UML::StructuredClassifiers::ConnectorEnd::ConnectorEnd(void)
{
}

std::shared_ptr<UML::Classification::Property> UML::StructuredClassifiers::ConnectorEnd::getDefiningEnd(void) const
{
	return _definingEnd;
}

void UML::StructuredClassifiers::ConnectorEnd::setDefiningEnd(std::shared_ptr<UML::Classification::Property> newDefiningEnd)
{
	_definingEnd	= newDefiningEnd;
}

void UML::StructuredClassifiers::ConnectorEnd::clearDefiningEnd(void)
{
	_definingEnd.reset();
}

std::shared_ptr<UML::Classification::Property> UML::StructuredClassifiers::ConnectorEnd::getPartWithPort(void) const
{
	return _partWithPort;
}

void UML::StructuredClassifiers::ConnectorEnd::setPartWithPort(std::shared_ptr<UML::Classification::Property> newPartWithPort)
{
	_partWithPort	= newPartWithPort;
}

void UML::StructuredClassifiers::ConnectorEnd::clearPartWithPort(void)
{
	_partWithPort.reset();
}

std::shared_ptr<UML::StructuredClassifiers::ConnectableElement> UML::StructuredClassifiers::ConnectorEnd::getRole(void) const
{
	return _role;
}

void UML::StructuredClassifiers::ConnectorEnd::setRole(std::shared_ptr<UML::StructuredClassifiers::ConnectableElement> newRole)
{
	_role	= newRole;
}

void UML::StructuredClassifiers::ConnectorEnd::clearRole(void)
{
	_role.reset();
}

std::shared_ptr<UML::Classification::Property> UML::StructuredClassifiers::ConnectorEnd::definingEnd(void)
{
	//
	// Behavior:
	//	result = (if connector.type = null 
	//	  then
	//	    null 
	//	  else
	//	    let index : Integer = connector.end->indexOf(self) in
	//	      connector.type.memberEnd->at(index)
	//	  endif)
	//
	return std::shared_ptr<UML::Classification::Property>();
}
