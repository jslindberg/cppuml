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

#ifndef UML_COMMONBEHAVIOR_TRIGGER
#define UML_COMMONBEHAVIOR_TRIGGER

#include <NamedElement.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace CommonBehavior
	{
		class Event;
	}
	namespace StructuredClassifiers
	{
		class Port;
	}
}

namespace UML
{
namespace CommonBehavior
{

class Trigger :
  public virtual UML::CommonStructure::NamedElement
{
protected:
	mutable std::shared_ptr<UML::CommonBehavior::Event>	_event;
	///
	/// @var event
	/// @description
	/// Attribute event has no special properties.
	///
	/// The Event that detected by the Trigger.
	///

	mutable std::vector<std::shared_ptr<UML::StructuredClassifiers::Port>>	_port;
	///
	/// @var port
	/// @description
	/// Attribute port has no special properties.
	///
	/// A optional Port of through which the given effect is detected.
	///

public:
	Trigger(void);
	///
	/// @var event
	/// @description
	/// Attribute event has no special properties.
	///
	/// The Event that detected by the Trigger.
	///
	virtual std::shared_ptr<UML::CommonBehavior::Event> 	getEvent(void) const;

	virtual void	setEvent(std::shared_ptr<UML::CommonBehavior::Event> newEvent);
	virtual void	clearEvent(void);

	///
	/// @var port
	/// @description
	/// Attribute port has no special properties.
	///
	/// A optional Port of through which the given effect is detected.
	///
	virtual const std::vector<std::shared_ptr<UML::StructuredClassifiers::Port>> & 	getPort(void) const;

	virtual void	addPort(std::shared_ptr<UML::StructuredClassifiers::Port> newPort);
	virtual void	removePort(std::shared_ptr<UML::StructuredClassifiers::Port> oldPort);
	virtual void	clearPort(void);

};

} // CommonBehavior
} // UML

#endif // UML_COMMONBEHAVIOR_TRIGGER
