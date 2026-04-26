///
/// @header UML::Values::LiteralInteger
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class LiteralInteger
///
/// @description
///
/// A LiteralInteger is a specification of an Integer value.
///

#include <LiteralInteger.h>


UML::Values::LiteralInteger::LiteralInteger(void) :
  _value(0)
{
}

long UML::Values::LiteralInteger::getValue(void) const
{
	return _value;
}

void UML::Values::LiteralInteger::setValue(long newValue)
{
	_value	= newValue;
}

void UML::Values::LiteralInteger::clearValue(void)
{
	_value	= 0;
}

long UML::Values::LiteralInteger::integerValue(void)
{
	//
	// Behavior:
	//	result = (value)
	//
	return 0;
}

bool UML::Values::LiteralInteger::isComputable(void)
{
	//
	// Behavior:
	//	result = (true)
	//
	return 0;
}
