///
/// @header UML::Values::TimeObservation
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
/// @class TimeObservation
///
/// @description
///
/// A TimeObservation is a reference to a time instant during an execution. It points out the NamedElement in the model to observe and whether the observation is when this NamedElement is entered or when it is exited.
///

#ifndef UML_VALUES_TIMEOBSERVATION
#define UML_VALUES_TIMEOBSERVATION

#include <Observation.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace CommonStructure
	{
		class NamedElement;
	}
}

namespace UML
{
namespace Values
{

class TimeObservation :
  public virtual Observation
{
protected:
	mutable std::shared_ptr<UML::CommonStructure::NamedElement>	_event;
	///
	/// @var event
	/// @description
	/// Attribute event has no special properties.
	///
	/// The TimeObservation is determined by the entering or exiting of the event Element during execution.
	///

	bool	_firstEvent;
	///
	/// @var firstEvent
	/// @description
	/// Attribute firstEvent has no special properties.
	///
	/// The value of firstEvent is related to the event. If firstEvent is true, then the corresponding observation event is the first time instant the execution enters the event Element. If firstEvent is false, then the corresponding observation event is the time instant the execution exits the event Element.
	///

public:
	TimeObservation(void);
	///
	/// @var event
	/// @description
	/// Attribute event has no special properties.
	///
	/// The TimeObservation is determined by the entering or exiting of the event Element during execution.
	///
	virtual std::shared_ptr<UML::CommonStructure::NamedElement> 	getEvent(void) const;

	virtual void	setEvent(std::shared_ptr<UML::CommonStructure::NamedElement> newEvent);
	virtual void	clearEvent(void);

	///
	/// @var firstEvent
	/// @description
	/// Attribute firstEvent has no special properties.
	///
	/// The value of firstEvent is related to the event. If firstEvent is true, then the corresponding observation event is the first time instant the execution enters the event Element. If firstEvent is false, then the corresponding observation event is the time instant the execution exits the event Element.
	///
	virtual bool 	getFirstEvent(void) const;

	virtual void	setFirstEvent(bool newFirstEvent);
	virtual void	clearFirstEvent(void);

};

} // Values
} // UML

#endif // UML_VALUES_TIMEOBSERVATION
