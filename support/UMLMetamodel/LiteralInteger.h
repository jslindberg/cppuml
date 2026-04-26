///
/// @header UML::Values::LiteralInteger
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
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