///
/// @header UML::Values::LiteralBoolean
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class LiteralBoolean
///
/// @description
///
/// A LiteralBoolean is a specification of a Boolean value.
///

#include <LiteralBoolean.h>


UML::Values::LiteralBoolean::LiteralBoolean(void) :
  _value(false)
{
}

bool UML::Values::LiteralBoolean::getValue(void) const
{
	return _value;
}

void UML::Values::LiteralBoolean::setValue(bool newValue)
{
	_value	= newValue;
}

void UML::Values::LiteralBoolean::clearValue(void)
{
	_value	= false;
}

bool UML::Values::LiteralBoolean::booleanValue(void)
{
	//
	// Behavior:
	//	result = (value)
	//
	return 0;
}

bool UML::Values::LiteralBoolean::isComputable(void)
{
	//
	// Behavior:
	//	result = (true)
	//
	return 0;
}
