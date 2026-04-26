///
/// @header UML::Values::LiteralString
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class LiteralString
///
/// @description
///
/// A LiteralString is a specification of a String value.
///

#include <LiteralString.h>


UML::Values::LiteralString::LiteralString(void)
{
}

const std::string & UML::Values::LiteralString::getValue(void) const
{
	return _value;
}

void UML::Values::LiteralString::setValue(const std::string & newValue)
{
	_value	= newValue;
}

void UML::Values::LiteralString::clearValue(void)
{
	_value.clear();
}

bool UML::Values::LiteralString::isComputable(void)
{
	//
	// Behavior:
	//	result = (true)
	//
	return 0;
}

std::string UML::Values::LiteralString::stringValue(void)
{
	//
	// Behavior:
	//	result = (value)
	//
	return std::string();
}
