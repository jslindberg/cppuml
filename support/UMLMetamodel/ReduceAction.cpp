///
/// @header UML::Actions::ReduceAction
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
/// @class ReduceAction
///
/// @description
///
/// A ReduceAction is an Action that reduces a collection to a single value by repeatedly combining the elements of the collection using a reducer Behavior.
///
/// Rule:  reducer_inputs_output
/// Description:
///	The reducer Behavior must have two input ownedParameters and one output ownedParameter, where the type of the output Parameter and the type of elements of the input collection conform to the types of the input Parameters.
/// Body:
///	let inputs: OrderedSet(Parameter) = reducer.inputParameters() in
///	let outputs: OrderedSet(Parameter) = reducer.outputParameters() in
///	inputs->size()=2 and outputs->size()=1 and
///	inputs.type->forAll(t | 
///		outputs.type->forAll(conformsTo(t)) and 
///		-- Note that the following only checks the case when the collection is via multiple tokens.
///		collection.upperBound()>1 implies collection.type.conformsTo(t))
///
/// Rule:  input_type_is_collection
/// Description:
///	The type of the collection InputPin must be a collection.
/// Body:
///	<empty>
///
/// Rule:  output_types_are_compatible
/// Description:
///	The type of the output of the reducer Behavior must conform to the type of the result OutputPin.
/// Body:
///	reducer.outputParameters().type->forAll(conformsTo(result.type))
///

#include <ReduceAction.h>

#include <InputPin.h>
#include <OutputPin.h>
#include <Behavior.h>

UML::Actions::ReduceAction::ReduceAction(void) :
  _isOrdered(false)
{
}

std::shared_ptr<UML::Actions::InputPin> UML::Actions::ReduceAction::getCollection(void) const
{
	return _collection;
}

void UML::Actions::ReduceAction::setCollection(std::shared_ptr<UML::Actions::InputPin> newCollection)
{
	_collection	= newCollection;

	addInput(newCollection);
}

void UML::Actions::ReduceAction::clearCollection(void)
{
	removeInput(_collection);

	_collection.reset();
}

bool UML::Actions::ReduceAction::getIsOrdered(void) const
{
	return _isOrdered;
}

void UML::Actions::ReduceAction::setIsOrdered(bool newIsOrdered)
{
	_isOrdered	= newIsOrdered;
}

void UML::Actions::ReduceAction::clearIsOrdered(void)
{
	_isOrdered	= false;
}

std::shared_ptr<UML::CommonBehavior::Behavior> UML::Actions::ReduceAction::getReducer(void) const
{
	return _reducer;
}

void UML::Actions::ReduceAction::setReducer(std::shared_ptr<UML::CommonBehavior::Behavior> newReducer)
{
	_reducer	= newReducer;
}

void UML::Actions::ReduceAction::clearReducer(void)
{
	_reducer.reset();
}

std::shared_ptr<UML::Actions::OutputPin> UML::Actions::ReduceAction::getResult(void) const
{
	return _result;
}

void UML::Actions::ReduceAction::setResult(std::shared_ptr<UML::Actions::OutputPin> newResult)
{
	_result	= newResult;

	addOutput(newResult);
}

void UML::Actions::ReduceAction::clearResult(void)
{
	removeOutput(_result);

	_result.reset();
}
