///
/// @header UML::Actions::ReplyAction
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
/// @class ReplyAction
///
/// @description
///
/// A ReplyAction is an Action that accepts a set of reply values and a value containing return information produced by a previous AcceptCallAction. The ReplyAction returns the values to the caller of the previous call, completing execution of the call.
///
/// Rule:  pins_match_parameter
/// Description:
///	The replyValue InputPins must match the output (return, out, and inout) parameters of the operation of the event of the replyToCall Trigger in number, type, ordering, and multiplicity.
/// Body:
///	let parameter:OrderedSet(Parameter) = replyToCall.event.oclAsType(CallEvent).operation.outputParameters() in
///	replyValue->size()=parameter->size() and
///	Sequence{1..replyValue->size()}->forAll(i |
///		replyValue->at(i).type.conformsTo(parameter->at(i).type) and
///		replyValue->at(i).isOrdered=parameter->at(i).isOrdered and
///		replyValue->at(i).compatibleWith(parameter->at(i)))
///
/// Rule:  event_on_reply_to_call_trigger
/// Description:
///	The event of the replyToCall Trigger must be a CallEvent.
/// Body:
///	replyToCall.event.oclIsKindOf(CallEvent)
///

#include <ReplyAction.h>

#include <Trigger.h>
#include <InputPin.h>

UML::Actions::ReplyAction::ReplyAction(void)
{
}

std::shared_ptr<UML::CommonBehavior::Trigger> UML::Actions::ReplyAction::getReplyToCall(void) const
{
	return _replyToCall;
}

void UML::Actions::ReplyAction::setReplyToCall(std::shared_ptr<UML::CommonBehavior::Trigger> newReplyToCall)
{
	_replyToCall	= newReplyToCall;
}

void UML::Actions::ReplyAction::clearReplyToCall(void)
{
	_replyToCall.reset();
}

const std::vector<std::shared_ptr<UML::Actions::InputPin>> & UML::Actions::ReplyAction::getReplyValue(void) const
{
	return _replyValue;
}

void UML::Actions::ReplyAction::addReplyValue(std::shared_ptr<UML::Actions::InputPin> newReplyValue)
{
	for (std::vector<std::shared_ptr<UML::Actions::InputPin>>::iterator i = _replyValue.begin();
	  i != _replyValue.end();
	  i++)
		if (*i == newReplyValue)
			return;

	_replyValue.push_back(newReplyValue);

	addInput(newReplyValue);
}

void UML::Actions::ReplyAction::removeReplyValue(std::shared_ptr<UML::Actions::InputPin> oldReplyValue)
{
	removeInput(oldReplyValue);

	for (std::vector<std::shared_ptr<UML::Actions::InputPin>>::iterator i = _replyValue.begin();
	  i != _replyValue.end();
	  i++)
		if (*i == oldReplyValue)
		{
			_replyValue.erase(i);
			return;
		}
}

void UML::Actions::ReplyAction::clearReplyValue(void)
{
	for (std::vector<std::shared_ptr<UML::Actions::InputPin>>::iterator i = _replyValue.begin();
	  i != _replyValue.end();
	  i++)
	{
		removeInput(*i);
	}

	_replyValue.clear();
}

std::shared_ptr<UML::Actions::InputPin> UML::Actions::ReplyAction::getReturnInformation(void) const
{
	return _returnInformation;
}

void UML::Actions::ReplyAction::setReturnInformation(std::shared_ptr<UML::Actions::InputPin> newReturnInformation)
{
	_returnInformation	= newReturnInformation;

	addInput(newReturnInformation);
}

void UML::Actions::ReplyAction::clearReturnInformation(void)
{
	removeInput(_returnInformation);

	_returnInformation.reset();
}
