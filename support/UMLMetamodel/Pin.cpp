///
/// @header UML::Actions::Pin
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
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
