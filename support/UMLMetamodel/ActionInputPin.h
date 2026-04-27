///
/// @header UML::Actions::ActionInputPin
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
/// @class ActionInputPin
///
/// @description
///
/// An ActionInputPin is a kind of InputPin that executes an Action to determine the values to input to another Action.
///
/// Rule:  input_pin
/// Description:
///	The fromAction of an ActionInputPin must only have ActionInputPins as InputPins.
/// Body:
///	fromAction.input->forAll(oclIsKindOf(ActionInputPin))
///
/// Rule:  one_output_pin
/// Description:
///	The fromAction of an ActionInputPin must have exactly one OutputPin.
/// Body:
///	fromAction.output->size() = 1
///
/// Rule:  no_control_or_object_flow
/// Description:
///	The fromAction of an ActionInputPin cannot have ActivityEdges coming into or out of it or its Pins.
/// Body:
///	fromAction.incoming->union(outgoing)->isEmpty() and
///	fromAction.input.incoming->isEmpty() and
///	fromAction.output.outgoing->isEmpty()
///

#ifndef UML_ACTIONS_ACTIONINPUTPIN
#define UML_ACTIONS_ACTIONINPUTPIN

#include <InputPin.h>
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
		class Action;
	}
}

namespace UML
{
namespace Actions
{

class ActionInputPin :
  public virtual InputPin
{
protected:
	mutable std::shared_ptr<UML::Actions::Action>	_fromAction;
	///
	/// @var fromAction
	/// @description
	/// Attribute fromAction has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// The Action used to provide the values of the ActionInputPin.
	///

public:
	ActionInputPin(void);
	///
	/// @var fromAction
	/// @description
	/// Attribute fromAction has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// The Action used to provide the values of the ActionInputPin.
	///
	virtual std::shared_ptr<UML::Actions::Action> 	getFromAction(void) const;

	virtual void	setFromAction(std::shared_ptr<UML::Actions::Action> newFromAction);
	virtual void	clearFromAction(void);

};

} // Actions
} // UML

#endif // UML_ACTIONS_ACTIONINPUTPIN
