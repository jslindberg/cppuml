///
/// @header UML::Activities::JoinNode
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
/// @class JoinNode
///
/// @description
///
/// A JoinNode is a ControlNode that synchronizes multiple flows.
///
/// Rule:  one_outgoing_edge
/// Description:
///	A JoinNode has one outgoing ActivityEdge.
/// Body:
///	outgoing->size() = 1
///
/// Rule:  incoming_object_flow
/// Description:
///	If one of the incoming ActivityEdges of a JoinNode is an ObjectFlow, then its outgoing ActivityEdge must be an ObjectFlow. Otherwise its outgoing ActivityEdge must be a ControlFlow.
/// Body:
///	if incoming->exists(oclIsKindOf(ObjectFlow)) then outgoing->forAll(oclIsKindOf(ObjectFlow))
///	else outgoing->forAll(oclIsKindOf(ControlFlow))
///	endif
///

#include <JoinNode.h>

#include <ValueSpecification.h>

UML::Activities::JoinNode::JoinNode(void) :
  _isCombineDuplicate(false)
{
}

bool UML::Activities::JoinNode::getIsCombineDuplicate(void) const
{
	return _isCombineDuplicate;
}

void UML::Activities::JoinNode::setIsCombineDuplicate(bool newIsCombineDuplicate)
{
	_isCombineDuplicate	= newIsCombineDuplicate;
}

void UML::Activities::JoinNode::clearIsCombineDuplicate(void)
{
	_isCombineDuplicate	= false;
}

std::shared_ptr<UML::Values::ValueSpecification> UML::Activities::JoinNode::getJoinSpec(void) const
{
	return _joinSpec;
}

void UML::Activities::JoinNode::setJoinSpec(std::shared_ptr<UML::Values::ValueSpecification> newJoinSpec)
{
	_joinSpec	= newJoinSpec;

	addOwnedElement(newJoinSpec);
}

void UML::Activities::JoinNode::clearJoinSpec(void)
{
	removeOwnedElement(_joinSpec);

	_joinSpec.reset();
}
