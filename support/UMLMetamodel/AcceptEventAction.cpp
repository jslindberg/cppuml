///
/// @header UML::Actions::AcceptEventAction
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
/// @class AcceptEventAction
///
/// @description
///
/// An AcceptEventAction is an Action that waits for the occurrence of one or more specific Events.
///
/// Rule:  one_output_pin
/// Description:
///	If isUnmarshall=false and any of the triggers are for SignalEvents or TimeEvents, there must be exactly one result OutputPin with multiplicity 1..1.
/// Body:
///	not isUnmarshall and trigger->exists(event.oclIsKindOf(SignalEvent) or event.oclIsKindOf(TimeEvent)) implies 
///		output->size() = 1 and output->first().is(1,1)
///
/// Rule:  no_input_pins
/// Description:
///	AcceptEventActions may have no input pins.
/// Body:
///	input->size() = 0
///
/// Rule:  no_output_pins
/// Description:
///	There are no OutputPins if the trigger events are only ChangeEvents and/or CallEvents when this action is an instance of AcceptEventAction and not an instance of a descendant of AcceptEventAction (such as AcceptCallAction).
/// Body:
///	(self.oclIsTypeOf(AcceptEventAction) and
///	   (trigger->forAll(event.oclIsKindOf(ChangeEvent) or  
///	                             event.oclIsKindOf(CallEvent))))
///	implies output->size() = 0
///
/// Rule:  unmarshall_signal_events
/// Description:
///	If isUnmarshall is true (and this is not an AcceptCallAction), there must be exactly one trigger, which is for a SignalEvent. The number of result output pins must be the same as the number of attributes of the signal. The type and ordering of each result output pin must be the same as the corresponding attribute of the signal. The multiplicity of each result output pin must be compatible with the multiplicity of the corresponding attribute.
/// Body:
///	isUnmarshall and self.oclIsTypeOf(AcceptEventAction) implies
///		trigger->size()=1 and
///		trigger->asSequence()->first().event.oclIsKindOf(SignalEvent) and
///		let attribute: OrderedSet(Property) = trigger->asSequence()->first().event.oclAsType(SignalEvent).signal.allAttributes() in
///		attribute->size()>0 and result->size() = attribute->size() and
///		Sequence{1..result->size()}->forAll(i | 
///			result->at(i).type = attribute->at(i).type and 
///			result->at(i).isOrdered = attribute->at(i).isOrdered and
///			result->at(i).includesMultiplicity(attribute->at(i)))
///
/// Rule:  conforming_type
/// Description:
///	If isUnmarshall=false and all the triggers are for SignalEvents, then the type of the single result OutputPin must either be null or all the signals must conform to it.
/// Body:
///	not isUnmarshall implies 
///		result->isEmpty() or
///		let type: Type = result->first().type in type=null or 
///			(trigger->forAll(event.oclIsKindOf(SignalEvent)) and 
///			 trigger.event.oclAsType(SignalEvent).signal->forAll(s | s.conformsTo(type)))
///

#include <AcceptEventAction.h>

#include <OutputPin.h>
#include <Trigger.h>

UML::Actions::AcceptEventAction::AcceptEventAction(void) :
  _isUnmarshall(false)
{
}

bool UML::Actions::AcceptEventAction::getIsUnmarshall(void) const
{
	return _isUnmarshall;
}

void UML::Actions::AcceptEventAction::setIsUnmarshall(bool newIsUnmarshall)
{
	_isUnmarshall	= newIsUnmarshall;
}

void UML::Actions::AcceptEventAction::clearIsUnmarshall(void)
{
	_isUnmarshall	= false;
}

const std::vector<std::shared_ptr<UML::Actions::OutputPin>> & UML::Actions::AcceptEventAction::getResult(void) const
{
	return _result;
}

void UML::Actions::AcceptEventAction::addResult(std::shared_ptr<UML::Actions::OutputPin> newResult)
{
	for (std::vector<std::shared_ptr<UML::Actions::OutputPin>>::iterator i = _result.begin();
	  i != _result.end();
	  i++)
		if (*i == newResult)
			return;

	_result.push_back(newResult);

	addOutput(newResult);
}

void UML::Actions::AcceptEventAction::removeResult(std::shared_ptr<UML::Actions::OutputPin> oldResult)
{
	removeOutput(oldResult);

	for (std::vector<std::shared_ptr<UML::Actions::OutputPin>>::iterator i = _result.begin();
	  i != _result.end();
	  i++)
		if (*i == oldResult)
		{
			_result.erase(i);
			return;
		}
}

void UML::Actions::AcceptEventAction::clearResult(void)
{
	for (std::vector<std::shared_ptr<UML::Actions::OutputPin>>::iterator i = _result.begin();
	  i != _result.end();
	  i++)
	{
		removeOutput(*i);
	}

	_result.clear();
}

const std::vector<std::shared_ptr<UML::CommonBehavior::Trigger>> & UML::Actions::AcceptEventAction::getTrigger(void) const
{
	return _trigger;
}

void UML::Actions::AcceptEventAction::addTrigger(std::shared_ptr<UML::CommonBehavior::Trigger> newTrigger)
{
	for (std::vector<std::shared_ptr<UML::CommonBehavior::Trigger>>::iterator i = _trigger.begin();
	  i != _trigger.end();
	  i++)
		if (*i == newTrigger)
			return;

	_trigger.push_back(newTrigger);

	addOwnedElement(newTrigger);
}

void UML::Actions::AcceptEventAction::removeTrigger(std::shared_ptr<UML::CommonBehavior::Trigger> oldTrigger)
{
	removeOwnedElement(oldTrigger);

	for (std::vector<std::shared_ptr<UML::CommonBehavior::Trigger>>::iterator i = _trigger.begin();
	  i != _trigger.end();
	  i++)
		if (*i == oldTrigger)
		{
			_trigger.erase(i);
			return;
		}
}

void UML::Actions::AcceptEventAction::clearTrigger(void)
{
	for (std::vector<std::shared_ptr<UML::CommonBehavior::Trigger>>::iterator i = _trigger.begin();
	  i != _trigger.end();
	  i++)
	{
		removeOwnedElement(*i);
	}

	_trigger.clear();
}
