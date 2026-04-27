///
/// @header UML::Activities::ActivityParameterNode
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
/// @class ActivityParameterNode
///
/// @description
///
/// An ActivityParameterNode is an ObjectNode for accepting values from the input Parameters or providing values to the output Parameters of an Activity.
///
/// Rule:  no_outgoing_edges
/// Description:
///	An ActivityParameterNode with no outgoing ActivityEdges and one or more incoming ActivityEdges must have a parameter with direction out, inout, or return.
/// Body:
///	(incoming->notEmpty() and outgoing->isEmpty()) implies 
///		(parameter.direction = ParameterDirectionKind::out or 
///		 parameter.direction = ParameterDirectionKind::inout or 
///		 parameter.direction = ParameterDirectionKind::return)
///
/// Rule:  has_parameters
/// Description:
///	The parameter of an ActivityParameterNode must be from the containing Activity.
/// Body:
///	activity.ownedParameter->includes(parameter)
///
/// Rule:  same_type
/// Description:
///	The type of an ActivityParameterNode is the same as the type of its parameter.
/// Body:
///	type = parameter.type
///
/// Rule:  no_incoming_edges
/// Description:
///	An ActivityParameterNode with no incoming ActivityEdges and one or more outgoing ActivityEdges must have a parameter with direction in or inout.
/// Body:
///	(outgoing->notEmpty() and incoming->isEmpty()) implies 
///		(parameter.direction = ParameterDirectionKind::_'in' or 
///		 parameter.direction = ParameterDirectionKind::inout)
///
/// Rule:  no_edges
/// Description:
///	An ActivityParameterNode may have all incoming ActivityEdges or all outgoing ActivityEdges, but it must not have both incoming and outgoing ActivityEdges.
/// Body:
///	incoming->isEmpty() or outgoing->isEmpty()
///

#include <ActivityParameterNode.h>

#include <Parameter.h>

UML::Activities::ActivityParameterNode::ActivityParameterNode(void)
{
}

std::shared_ptr<UML::Classification::Parameter> UML::Activities::ActivityParameterNode::getParameter(void) const
{
	return _parameter;
}

void UML::Activities::ActivityParameterNode::setParameter(std::shared_ptr<UML::Classification::Parameter> newParameter)
{
	_parameter	= newParameter;
}

void UML::Activities::ActivityParameterNode::clearParameter(void)
{
	_parameter.reset();
}
