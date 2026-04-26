///
/// @header UML::Values::LiteralUnlimitedNatural
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class LiteralUnlimitedNatural
///
/// @description
///
/// A LiteralUnlimitedNatural is a specification of an UnlimitedNatural number.
///

#include <LiteralUnlimitedNatural.h>


UML::Values::LiteralUnlimitedNatural::LiteralUnlimitedNatural(void) :
  _value(0)
{
}

unsigned long UML::Values::LiteralUnlimitedNatural::getValue(void) const
{
	return _value;
}

void UML::Values::LiteralUnlimitedNatural::setValue(unsigned long newValue)
{
	_value	= newValue;
}

void UML::Values::LiteralUnlimitedNatural::clearValue(void)
{
	_value	= 0;
}

bool UML::Values::LiteralUnlimitedNatural::isComputable(void)
{
	//
	// Behavior:
	//	result = (true)
	//
	return 0;
}

unsigned long UML::Values::LiteralUnlimitedNatural::unlimitedValue(void)
{
	//
	// Behavior:
	//	result = (value)
	//
	return 0;
}
