///
/// @header UML::Values::LiteralString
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
