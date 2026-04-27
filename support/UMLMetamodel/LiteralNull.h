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

#ifndef UML_VALUES_LITERALNULL
#define UML_VALUES_LITERALNULL

#include <LiteralSpecification.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>


namespace UML
{
namespace Values
{

class LiteralNull :
  public virtual LiteralSpecification
{
protected:
public:
	LiteralNull(void);

	///
	/// @method isComputable
	/// @return bool
	/// @description
	///
	/// The query isComputable() is redefined to be true.
	///
	virtual bool	isComputable(void);

	///
	/// @method isNull
	/// @return bool
	/// @description
	///
	/// The query isNull() returns true.
	///
	virtual bool	isNull(void);
};

} // Values
} // UML

#endif // UML_VALUES_LITERALNULL
