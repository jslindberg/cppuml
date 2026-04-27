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

#include <ActionInputPin.h>

#include <Action.h>

UML::Actions::ActionInputPin::ActionInputPin(void)
{
}

std::shared_ptr<UML::Actions::Action> UML::Actions::ActionInputPin::getFromAction(void) const
{
	return _fromAction;
}

void UML::Actions::ActionInputPin::setFromAction(std::shared_ptr<UML::Actions::Action> newFromAction)
{
	_fromAction	= newFromAction;

	addOwnedElement(newFromAction);
}

void UML::Actions::ActionInputPin::clearFromAction(void)
{
	removeOwnedElement(_fromAction);

	_fromAction.reset();
}
