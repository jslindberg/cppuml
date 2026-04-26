///
/// @header UML::Values::LiteralReal
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class LiteralReal
///
/// @description
///
/// A LiteralReal is a specification of a Real value.
///

#include <LiteralReal.h>


UML::Values::LiteralReal::LiteralReal(void)
{
}

double UML::Values::LiteralReal::getValue(void) const
{
	return _value;
}

void UML::Values::LiteralReal::setValue(double newValue)
{
	_value	= newValue;
}

void UML::Values::LiteralReal::clearValue(void)
{
	_value	= 0;
}

bool UML::Values::LiteralReal::isComputable(void)
{
	//
	// Behavior:
	//	result = (true)
	//
	return 0;
}

double UML::Values::LiteralReal::realValue(void)
{
	//
	// Behavior:
	//	result = (value)
	//
	return 0;
}
