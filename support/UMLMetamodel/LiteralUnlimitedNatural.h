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

#ifndef UML_VALUES_LITERALUNLIMITEDNATURAL
#define UML_VALUES_LITERALUNLIMITEDNATURAL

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

class LiteralUnlimitedNatural :
  public virtual LiteralSpecification
{
protected:
	unsigned long	_value;
	///
	/// @var value
	/// @description
	/// Attribute value has no special properties.
	///
	/// The specified UnlimitedNatural value.
	///

public:
	LiteralUnlimitedNatural(void);
	///
	/// @var value
	/// @description
	/// Attribute value has no special properties.
	///
	/// The specified UnlimitedNatural value.
	///
	virtual unsigned long 	getValue(void) const;

	virtual void	setValue(unsigned long newValue);
	virtual void	clearValue(void);


	///
	/// @method isComputable
	/// @return bool
	/// @description
	///
	/// The query isComputable() is redefined to be true.
	///
	virtual bool	isComputable(void);

	///
	/// @method unlimitedValue
	/// @return unsigned long
	/// @description
	///
	/// The query unlimitedValue() gives the value.
	///
	virtual unsigned long	unlimitedValue(void);
};

} // Values
} // UML

#endif // UML_VALUES_LITERALUNLIMITEDNATURAL
