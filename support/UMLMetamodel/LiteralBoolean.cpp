///
/// @header UML::Values::LiteralBoolean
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
