///
/// @header UML::Values::LiteralBoolean
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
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