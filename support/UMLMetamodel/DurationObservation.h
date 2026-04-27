///
/// @header UML::Values::DurationObservation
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
/// @class DurationObservation
///
/// @description
///
/// A DurationObservation is a reference to a duration during an execution. It points out the NamedElement(s) in the model to observe and whether the observations are when this NamedElement is entered or when it is exited.
///
/// Rule:  first_event_multiplicity
/// Description:
///	The multiplicity of firstEvent must be 2 if the multiplicity of event is 2. Otherwise the multiplicity of firstEvent is 0.
/// Body:
///	if (event->size() = 2)
///	  then (firstEvent->size() = 2) else (firstEvent->size() = 0)
///	endif
///

#ifndef UML_VALUES_DURATIONOBSERVATION
#define UML_VALUES_DURATIONOBSERVATION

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

class DurationObservation :
  public virtual Observation
{
protected:
	mutable std::array<std::shared_ptr<UML::CommonStructure::NamedElement>, 2>	_event;
	///
	/// @var event
	/// @description
	/// Attribute event has the following properties:
	///   Ordered
	///
	/// The DurationObservation is determined as the duration between the entering or exiting of a single event Element during execution, or the entering/exiting of one event Element and the entering/exiting of a second.
	///

	std::array<bool, 2>	_firstEvent;
	///
	/// @var firstEvent
	/// @description
	/// Attribute firstEvent has no special properties.
	///
	/// The value of firstEvent[i] is related to event[i] (where i is 1 or 2). If firstEvent[i] is true, then the corresponding observation event is the first time instant the execution enters event[i]. If firstEvent[i] is false, then the corresponding observation event is the time instant the execution exits event[i].
	///

public:
	DurationObservation(void);
	///
	/// @var event
	/// @description
	/// Attribute event has the following properties:
	///   Ordered
	///
	/// The DurationObservation is determined as the duration between the entering or exiting of a single event Element during execution, or the entering/exiting of one event Element and the entering/exiting of a second.
	///
	virtual const std::array<std::shared_ptr<UML::CommonStructure::NamedElement>, 2> & 	getEvent(void) const;

	virtual void	setEvent(std::shared_ptr<UML::CommonStructure::NamedElement> newEvent, std::array<std::shared_ptr<UML::CommonStructure::NamedElement>, 2>::size_type idx);
	virtual void	removeEvent(std::array<std::shared_ptr<UML::CommonStructure::NamedElement>, 2>::size_type idx);
	virtual void	clearEvent(void);

	///
	/// @var firstEvent
	/// @description
	/// Attribute firstEvent has no special properties.
	///
	/// The value of firstEvent[i] is related to event[i] (where i is 1 or 2). If firstEvent[i] is true, then the corresponding observation event is the first time instant the execution enters event[i]. If firstEvent[i] is false, then the corresponding observation event is the time instant the execution exits event[i].
	///
	virtual const std::array<bool, 2> & 	getFirstEvent(void) const;

	virtual void	setFirstEvent(bool newFirstEvent, std::array<bool, 2>::size_type idx);
	virtual void	removeFirstEvent(std::array<bool, 2>::size_type idx);
	virtual void	clearFirstEvent(void);

};

} // Values
} // UML

#endif // UML_VALUES_DURATIONOBSERVATION
