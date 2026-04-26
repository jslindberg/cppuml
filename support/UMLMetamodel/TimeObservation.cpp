///
/// @header UML::Values::TimeObservation
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class TimeObservation
///
/// @description
///
/// A TimeObservation is a reference to a time instant during an execution. It points out the NamedElement in the model to observe and whether the observation is when this NamedElement is entered or when it is exited.
///

#include <TimeObservation.h>

#include <NamedElement.h>

UML::Values::TimeObservation::TimeObservation(void) :
  _firstEvent(false)
{
}

std::shared_ptr<UML::CommonStructure::NamedElement> UML::Values::TimeObservation::getEvent(void) const
{
	return _event;
}

void UML::Values::TimeObservation::setEvent(std::shared_ptr<UML::CommonStructure::NamedElement> newEvent)
{
	_event	= newEvent;
}

void UML::Values::TimeObservation::clearEvent(void)
{
	_event.reset();
}

bool UML::Values::TimeObservation::getFirstEvent(void) const
{
	return _firstEvent;
}

void UML::Values::TimeObservation::setFirstEvent(bool newFirstEvent)
{
	_firstEvent	= newFirstEvent;
}

void UML::Values::TimeObservation::clearFirstEvent(void)
{
	_firstEvent	= false;
}
