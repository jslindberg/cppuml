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

#ifndef UML_VALUES_LITERALBOOLEAN
#define UML_VALUES_LITERALBOOLEAN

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

class LiteralBoolean :
  public virtual LiteralSpecification
{
protected:
	bool	_value;
	///
	/// @var value
	/// @description
	/// Attribute value has no special properties.
	///
	/// The specified Boolean value.
	///

public:
	LiteralBoolean(void);
	///
	/// @var value
	/// @description
	/// Attribute value has no special properties.
	///
	/// The specified Boolean value.
	///
	virtual bool 	getValue(void) const;

	virtual void	setValue(bool newValue);
	virtual void	clearValue(void);


	///
	/// @method booleanValue
	/// @return bool
	/// @description
	///
	/// The query booleanValue() gives the value.
	///
	virtual bool	booleanValue(void);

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

#endif // UML_VALUES_LITERALBOOLEAN
