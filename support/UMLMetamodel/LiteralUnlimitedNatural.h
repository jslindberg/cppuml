///
/// @header UML::Values::LiteralUnlimitedNatural
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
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