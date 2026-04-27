///
/// @header UML::Activities::ObjectNode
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
/// @class ObjectNode
///
/// @description
///
/// An ObjectNode is an abstract ActivityNode that may hold tokens within the object flow in an Activity. ObjectNodes also support token selection, limitation on the number of tokens held, specification of the state required for tokens being held, and carrying control values.
/// 
///
/// Rule:  input_output_parameter
/// Description:
///	A selection Behavior has one input Parameter and one output Parameter. The input Parameter must have the same type as  or a supertype of the type of ObjectNode, be non-unique, and have multiplicity 0..*. The output Parameter must be the same or a subtype of the type of ObjectNode. The Behavior cannot have side effects.
/// Body:
///	selection<>null implies
///		selection.inputParameters()->size()=1 and
///		selection.inputParameters()->forAll(p | not p.isUnique and p.is(0,*) and self.type.conformsTo(p.type)) and
///		selection.outputParameters()->size()=1 and
///			selection.inputParameters()->forAll(p | self.type.conformsTo(p.type))
///		
///
/// Rule:  selection_behavior
/// Description:
///	If an ObjectNode has a selection Behavior, then the ordering of the object node is ordered, and vice versa.
/// Body:
///	(selection<>null) = (ordering=ObjectNodeOrderingKind::ordered)
///
/// Rule:  object_flow_edges
/// Description:
///	If isControlType=false, the ActivityEdges incoming to or outgoing from an ObjectNode must all be ObjectFlows.
/// Body:
///	(not isControlType) implies incoming->union(outgoing)->forAll(oclIsKindOf(ObjectFlow))
///

#include <ObjectNode.h>

#include <State.h>
#include <Behavior.h>
#include <ValueSpecification.h>

UML::Activities::ObjectNode::ObjectNode(void) :
  _isControlType(false),
  _ordering(FIFO)
{
}

const std::vector<std::shared_ptr<UML::StateMachines::State>> & UML::Activities::ObjectNode::getInState(void) const
{
	return _inState;
}

void UML::Activities::ObjectNode::addInState(std::shared_ptr<UML::StateMachines::State> newInState)
{
	for (std::vector<std::shared_ptr<UML::StateMachines::State>>::iterator i = _inState.begin();
	  i != _inState.end();
	  i++)
		if (*i == newInState)
			return;

	_inState.push_back(newInState);
}

void UML::Activities::ObjectNode::removeInState(std::shared_ptr<UML::StateMachines::State> oldInState)
{
	for (std::vector<std::shared_ptr<UML::StateMachines::State>>::iterator i = _inState.begin();
	  i != _inState.end();
	  i++)
		if (*i == oldInState)
		{
			_inState.erase(i);
			return;
		}
}

void UML::Activities::ObjectNode::clearInState(void)
{
	_inState.clear();
}

bool UML::Activities::ObjectNode::getIsControlType(void) const
{
	return _isControlType;
}

void UML::Activities::ObjectNode::setIsControlType(bool newIsControlType)
{
	_isControlType	= newIsControlType;
}

void UML::Activities::ObjectNode::clearIsControlType(void)
{
	_isControlType	= false;
}

UML::Activities::ObjectNodeOrderingKind UML::Activities::ObjectNode::getOrdering(void) const
{
	return _ordering;
}

void UML::Activities::ObjectNode::setOrdering(ObjectNodeOrderingKind newOrdering)
{
	_ordering	= newOrdering;
}

std::shared_ptr<UML::CommonBehavior::Behavior> UML::Activities::ObjectNode::getSelection(void) const
{
	return _selection;
}

void UML::Activities::ObjectNode::setSelection(std::shared_ptr<UML::CommonBehavior::Behavior> newSelection)
{
	_selection	= newSelection;
}

void UML::Activities::ObjectNode::clearSelection(void)
{
	_selection.reset();
}

std::shared_ptr<UML::Values::ValueSpecification> UML::Activities::ObjectNode::getUpperBound(void) const
{
	return _upperBound;
}

void UML::Activities::ObjectNode::setUpperBound(std::shared_ptr<UML::Values::ValueSpecification> newUpperBound)
{
	_upperBound	= newUpperBound;

	addOwnedElement(newUpperBound);
}

void UML::Activities::ObjectNode::clearUpperBound(void)
{
	removeOwnedElement(_upperBound);

	_upperBound.reset();
}
