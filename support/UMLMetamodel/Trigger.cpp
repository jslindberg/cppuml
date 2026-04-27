///
/// @header UML::CommonBehavior::Trigger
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
/// @class Trigger
///
/// @description
///
/// A Trigger specifies a specific point  at which an Event occurrence may trigger an effect in a Behavior. A Trigger may be qualified by the Port on which the Event occurred.
///
/// Rule:  trigger_with_ports
/// Description:
///	If a Trigger specifies one or more ports, the event of the Trigger must be a MessageEvent.
/// Body:
///	port->notEmpty() implies event.oclIsKindOf(MessageEvent)
///

#include <Trigger.h>

#include <Event.h>
#include <Port.h>

UML::CommonBehavior::Trigger::Trigger(void)
{
}

std::shared_ptr<UML::CommonBehavior::Event> UML::CommonBehavior::Trigger::getEvent(void) const
{
	return _event;
}

void UML::CommonBehavior::Trigger::setEvent(std::shared_ptr<UML::CommonBehavior::Event> newEvent)
{
	_event	= newEvent;
}

void UML::CommonBehavior::Trigger::clearEvent(void)
{
	_event.reset();
}

const std::vector<std::shared_ptr<UML::StructuredClassifiers::Port>> & UML::CommonBehavior::Trigger::getPort(void) const
{
	return _port;
}

void UML::CommonBehavior::Trigger::addPort(std::shared_ptr<UML::StructuredClassifiers::Port> newPort)
{
	for (std::vector<std::shared_ptr<UML::StructuredClassifiers::Port>>::iterator i = _port.begin();
	  i != _port.end();
	  i++)
		if (*i == newPort)
			return;

	_port.push_back(newPort);
}

void UML::CommonBehavior::Trigger::removePort(std::shared_ptr<UML::StructuredClassifiers::Port> oldPort)
{
	for (std::vector<std::shared_ptr<UML::StructuredClassifiers::Port>>::iterator i = _port.begin();
	  i != _port.end();
	  i++)
		if (*i == oldPort)
		{
			_port.erase(i);
			return;
		}
}

void UML::CommonBehavior::Trigger::clearPort(void)
{
	_port.clear();
}
