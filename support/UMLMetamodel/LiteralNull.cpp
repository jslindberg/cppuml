///
/// @header UML::Values::LiteralNull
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
/// @class LiteralNull
///
/// @description
///
/// A LiteralNull specifies the lack of a value.
///

#include <LiteralNull.h>


UML::Values::LiteralNull::LiteralNull(void)
{
}

bool UML::Values::LiteralNull::isComputable(void)
{
	//
	// Behavior:
	//	result = (true)
	//
	return 0;
}

bool UML::Values::LiteralNull::isNull(void)
{
	//
	// Behavior:
	//	result = (true)
	//
	return 0;
}
