///
/// @header UML::CommonBehavior::TimeEvent
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class TimeEvent
///
/// @description
///
/// A TimeEvent is an Event that occurs at a specific point in time.
///
/// Rule:  when_non_negative
/// Description:
///	The ValueSpecification when must return a non-negative Integer.
/// Body:
///	when.integerValue() >= 0
///

#include <TimeEvent.h>

#include <TimeExpression.h>

UML::CommonBehavior::TimeEvent::TimeEvent(void) :
  _isRelative(false)
{
}

bool UML::CommonBehavior::TimeEvent::getIsRelative(void) const
{
	return _isRelative;
}

void UML::CommonBehavior::TimeEvent::setIsRelative(bool newIsRelative)
{
	_isRelative	= newIsRelative;
}

void UML::CommonBehavior::TimeEvent::clearIsRelative(void)
{
	_isRelative	= false;
}

std::shared_ptr<UML::Values::TimeExpression> UML::CommonBehavior::TimeEvent::getWhen(void) const
{
	return _when;
}

void UML::CommonBehavior::TimeEvent::setWhen(std::shared_ptr<UML::Values::TimeExpression> newWhen)
{
	_when	= newWhen;

	addOwnedElement(newWhen);
}

void UML::CommonBehavior::TimeEvent::clearWhen(void)
{
	removeOwnedElement(_when);

	_when.reset();
}
