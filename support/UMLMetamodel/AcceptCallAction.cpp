///
/// @header UML::Actions::AcceptCallAction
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
/// @class AcceptCallAction
///
/// @description
///
/// An AcceptCallAction is an AcceptEventAction that handles the receipt of a synchronous call request. In addition to the values from the Operation input parameters, the Action produces an output that is needed later to supply the information to the ReplyAction necessary to return control to the caller. An AcceptCallAction is for synchronous calls. If it is used to handle an asynchronous call, execution of the subsequent ReplyAction will complete immediately with no effect.
///
/// Rule:  result_pins
/// Description:
///	The number of result OutputPins must be the same as the number of input (in and inout) ownedParameters of the Operation specified by the trigger Event. The type, ordering and multiplicity of each result OutputPin must be consistent with the corresponding input Parameter.
/// Body:
///	let parameter: OrderedSet(Parameter) = trigger.event->asSequence()->first().oclAsType(CallEvent).operation.inputParameters() in
///	result->size() = parameter->size() and
///	Sequence{1..result->size()}->forAll(i | 
///		parameter->at(i).type.conformsTo(result->at(i).type) and 
///		parameter->at(i).isOrdered = result->at(i).isOrdered and
///		parameter->at(i).compatibleWith(result->at(i)))
///
/// Rule:  trigger_call_event
/// Description:
///	The action must have exactly one trigger, which must be for a CallEvent.
/// Body:
///	trigger->size()=1 and
///	trigger->asSequence()->first().event.oclIsKindOf(CallEvent)
///
/// Rule:  unmarshall
/// Description:
///	isUnmrashall must be true for an AcceptCallAction.
/// Body:
///	isUnmarshall = true
///

#include <AcceptCallAction.h>

#include <OutputPin.h>

UML::Actions::AcceptCallAction::AcceptCallAction(void)
{
}

std::shared_ptr<UML::Actions::OutputPin> UML::Actions::AcceptCallAction::getReturnInformation(void) const
{
	return _returnInformation;
}

void UML::Actions::AcceptCallAction::setReturnInformation(std::shared_ptr<UML::Actions::OutputPin> newReturnInformation)
{
	_returnInformation	= newReturnInformation;

	addOutput(newReturnInformation);
}

void UML::Actions::AcceptCallAction::clearReturnInformation(void)
{
	removeOutput(_returnInformation);

	_returnInformation.reset();
}
