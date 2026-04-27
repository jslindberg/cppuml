///
/// @header UML::Actions::Pin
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
/// @class Pin
///
/// @description
///
/// A Pin is an ObjectNode and MultiplicityElement that provides input values to an Action or accepts output values from an Action.
///
/// Rule:  control_pins
/// Description:
///	A control Pin has a control type.
/// Body:
///	isControl implies isControlType
///
/// Rule:  not_unique
/// Description:
///	Pin multiplicity is not unique.
/// Body:
///	not isUnique
///

#include <Pin.h>


UML::Actions::Pin::Pin(void) :
  _isControl(false)
{
}

bool UML::Actions::Pin::getIsControl(void) const
{
	return _isControl;
}

void UML::Actions::Pin::setIsControl(bool newIsControl)
{
	_isControl	= newIsControl;
}

void UML::Actions::Pin::clearIsControl(void)
{
	_isControl	= false;
}
