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

#include <DurationObservation.h>

#include <NamedElement.h>

UML::Values::DurationObservation::DurationObservation(void)
{
}

const std::array<std::shared_ptr<UML::CommonStructure::NamedElement>, 2> & UML::Values::DurationObservation::getEvent(void) const
{
	return _event;
}

void UML::Values::DurationObservation::setEvent(std::shared_ptr<UML::CommonStructure::NamedElement> newEvent, std::array<std::shared_ptr<UML::CommonStructure::NamedElement>, 2>::size_type idx)
{
	if (idx < _event.size())
		_event[idx]	= newEvent;
	else
		;// TODO:  throw exception
}

void UML::Values::DurationObservation::removeEvent(std::array<std::shared_ptr<UML::CommonStructure::NamedElement>, 2>::size_type idx)
{
	if (idx < _event.size())
		_event[idx].reset();
}

void UML::Values::DurationObservation::clearEvent(void)
{
	for (std::array<std::shared_ptr<UML::CommonStructure::NamedElement>, 2>::size_type i = 0;
	  i < _event.size();
	  i++)
		_event[i].reset();
}

const std::array<bool, 2> & UML::Values::DurationObservation::getFirstEvent(void) const
{
	return _firstEvent;
}

void UML::Values::DurationObservation::setFirstEvent(bool newFirstEvent, std::array<bool, 2>::size_type idx)
{
	if (idx < _firstEvent.size())
		_firstEvent[idx]	= newFirstEvent;
	else
		;// TODO:  throw exception
}

void UML::Values::DurationObservation::removeFirstEvent(std::array<bool, 2>::size_type idx)
{
	if (idx < _firstEvent.size())
		_firstEvent[idx]	= false;
}

void UML::Values::DurationObservation::clearFirstEvent(void)
{
	for (std::array<bool, 2>::size_type i = 0;
	  i < _firstEvent.size();
	  i++)
		_firstEvent[i]	= false;
}
