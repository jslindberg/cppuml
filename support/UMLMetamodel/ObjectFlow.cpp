///
/// @header UML::Activities::ObjectFlow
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
/// @class ObjectFlow
///
/// @description
///
/// An ObjectFlow is an ActivityEdge that is traversed by object tokens that may hold values. Object flows also support multicast/receive, token selection from object nodes, and transformation of tokens.
///
/// Rule:  input_and_output_parameter
/// Description:
///	A selection Behavior has one input Parameter and one output Parameter. The input Parameter must have the same as or a supertype of the type of the source ObjectNode, be non-unique and have multiplicity 0..*. The output Parameter must be the same or a subtype of the type of source ObjectNode. The Behavior cannot have side effects.
/// Body:
///	selection<>null implies
///		selection.inputParameters()->size()=1 and
///		selection.inputParameters()->forAll(not isUnique and is(0,*)) and
///		selection.outputParameters()->size()=1
///
/// Rule:  no_executable_nodes
/// Description:
///	ObjectFlows may not have ExecutableNodes at either end.
/// Body:
///	not (source.oclIsKindOf(ExecutableNode) or target.oclIsKindOf(ExecutableNode))
///
/// Rule:  transformation_behavior
/// Description:
///	A transformation Behavior has one input Parameter and one output Parameter. The input Parameter must be the same as or a supertype of the type of object token coming from the source end. The output Parameter must be the same or a subtype of the type of object token expected downstream. The Behavior cannot have side effects.
/// Body:
///	transformation<>null implies
///		transformation.inputParameters()->size()=1 and
///		transformation.outputParameters()->size()=1
///
/// Rule:  selection_behavior
/// Description:
///	An ObjectFlow may have a selection Behavior only if it has an ObjectNode as its source.
/// Body:
///	selection<>null implies source.oclIsKindOf(ObjectNode)
///
/// Rule:  compatible_types
/// Description:
///	ObjectNodes connected by an ObjectFlow, with optionally intervening ControlNodes, must have compatible types. In particular, the downstream ObjectNode type must be the same or a supertype of the upstream ObjectNode type.
/// Body:
///	<empty>
///
/// Rule:  same_upper_bounds
/// Description:
///	ObjectNodes connected by an ObjectFlow, with optionally intervening ControlNodes, must have the same upperBounds.
/// Body:
///	<empty>
///
/// Rule:  target
/// Description:
///	An ObjectFlow with a constant weight may not target an ObjectNode, with optionally intervening ControlNodes, that has an upper bound less than the weight.
/// Body:
///	<empty>
///
/// Rule:  is_multicast_or_is_multireceive
/// Description:
///	isMulticast and isMultireceive cannot both be true.
/// Body:
///	not (isMulticast and isMultireceive)
///

#include <ObjectFlow.h>

#include <Behavior.h>

UML::Activities::ObjectFlow::ObjectFlow(void) :
  _isMulticast(false),
  _isMultireceive(false)
{
}

bool UML::Activities::ObjectFlow::getIsMulticast(void) const
{
	return _isMulticast;
}

void UML::Activities::ObjectFlow::setIsMulticast(bool newIsMulticast)
{
	_isMulticast	= newIsMulticast;
}

void UML::Activities::ObjectFlow::clearIsMulticast(void)
{
	_isMulticast	= false;
}

bool UML::Activities::ObjectFlow::getIsMultireceive(void) const
{
	return _isMultireceive;
}

void UML::Activities::ObjectFlow::setIsMultireceive(bool newIsMultireceive)
{
	_isMultireceive	= newIsMultireceive;
}

void UML::Activities::ObjectFlow::clearIsMultireceive(void)
{
	_isMultireceive	= false;
}

std::shared_ptr<UML::CommonBehavior::Behavior> UML::Activities::ObjectFlow::getSelection(void) const
{
	return _selection;
}

void UML::Activities::ObjectFlow::setSelection(std::shared_ptr<UML::CommonBehavior::Behavior> newSelection)
{
	_selection	= newSelection;
}

void UML::Activities::ObjectFlow::clearSelection(void)
{
	_selection.reset();
}

std::shared_ptr<UML::CommonBehavior::Behavior> UML::Activities::ObjectFlow::getTransformation(void) const
{
	return _transformation;
}

void UML::Activities::ObjectFlow::setTransformation(std::shared_ptr<UML::CommonBehavior::Behavior> newTransformation)
{
	_transformation	= newTransformation;
}

void UML::Activities::ObjectFlow::clearTransformation(void)
{
	_transformation.reset();
}
