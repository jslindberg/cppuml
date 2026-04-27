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

#ifndef UML_VALUES_LITERALINTEGER
#define UML_VALUES_LITERALINTEGER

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

class LiteralInteger :
  public virtual LiteralSpecification
{
protected:
	long	_value;
	///
	/// @var value
	/// @description
	/// Attribute value has no special properties.
	///
	/// The specified Integer value.
	///

public:
	LiteralInteger(void);
	///
	/// @var value
	/// @description
	/// Attribute value has no special properties.
	///
	/// The specified Integer value.
	///
	virtual long 	getValue(void) const;

	virtual void	setValue(long newValue);
	virtual void	clearValue(void);


	///
	/// @method integerValue
	/// @return long
	/// @description
	///
	/// The query integerValue() gives the value.
	///
	virtual long	integerValue(void);

	///
	/// @method isComputable
	/// @return bool
	/// @description
	///
	/// The query isComputable() is redefined to be true.
	///
	virtual bool	isComputable(void);
};

} // Values
} // UML

#endif // UML_VALUES_LITERALINTEGER
