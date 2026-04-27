///
/// @header UML::CommonBehavior::TimeEvent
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
