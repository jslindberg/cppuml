///
/// @header UML::Values::LiteralInteger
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
