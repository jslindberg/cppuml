///
/// @header UML::Values::LiteralUnlimitedNatural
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
