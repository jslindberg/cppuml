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

#ifndef UML_ACTIONS_REDUCEACTION
#define UML_ACTIONS_REDUCEACTION

#include <Action.h>
#include <ActionsEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace Actions
	{
		class InputPin;
		class OutputPin;
	}
	namespace CommonBehavior
	{
		class Behavior;
	}
}

namespace UML
{
namespace Actions
{

class ReduceAction :
  public virtual Action
{
protected:
	mutable std::shared_ptr<UML::Actions::InputPin>	_collection;
	///
	/// @var collection
	/// @description
	/// Attribute collection has the following properties:
	///   Subsets attribute UML::Actions::Action::input
	///
	/// The InputPin that provides the collection to be reduced.
	///

	bool	_isOrdered;
	///
	/// @var isOrdered
	/// @description
	/// Attribute isOrdered has no special properties.
	///
	/// Indicates whether the order of the input collection should determine the order in which the reducer Behavior is applied to its elements.
	///

	mutable std::shared_ptr<UML::CommonBehavior::Behavior>	_reducer;
	///
	/// @var reducer
	/// @description
	/// Attribute reducer has no special properties.
	///
	/// A Behavior that is repreatedly applied to two elements of the input collection to produce a value that is of the same type as elements of the collection.
	///

	mutable std::shared_ptr<UML::Actions::OutputPin>	_result;
	///
	/// @var result
	/// @description
	/// Attribute result has the following properties:
	///   Subsets attribute UML::Actions::Action::output
	///
	/// The output pin on which the result value is placed.
	///

public:
	ReduceAction(void);
	///
	/// @var collection
	/// @description
	/// Attribute collection has the following properties:
	///   Subsets attribute UML::Actions::Action::input
	///
	/// The InputPin that provides the collection to be reduced.
	///
	virtual std::shared_ptr<UML::Actions::InputPin> 	getCollection(void) const;

	virtual void	setCollection(std::shared_ptr<UML::Actions::InputPin> newCollection);
	virtual void	clearCollection(void);

	///
	/// @var isOrdered
	/// @description
	/// Attribute isOrdered has no special properties.
	///
	/// Indicates whether the order of the input collection should determine the order in which the reducer Behavior is applied to its elements.
	///
	virtual bool 	getIsOrdered(void) const;

	virtual void	setIsOrdered(bool newIsOrdered);
	virtual void	clearIsOrdered(void);

	///
	/// @var reducer
	/// @description
	/// Attribute reducer has no special properties.
	///
	/// A Behavior that is repreatedly applied to two elements of the input collection to produce a value that is of the same type as elements of the collection.
	///
	virtual std::shared_ptr<UML::CommonBehavior::Behavior> 	getReducer(void) const;

	virtual void	setReducer(std::shared_ptr<UML::CommonBehavior::Behavior> newReducer);
	virtual void	clearReducer(void);

	///
	/// @var result
	/// @description
	/// Attribute result has the following properties:
	///   Subsets attribute UML::Actions::Action::output
	///
	/// The output pin on which the result value is placed.
	///
	virtual std::shared_ptr<UML::Actions::OutputPin> 	getResult(void) const;

	virtual void	setResult(std::shared_ptr<UML::Actions::OutputPin> newResult);
	virtual void	clearResult(void);

};

} // Actions
} // UML

#endif // UML_ACTIONS_REDUCEACTION
