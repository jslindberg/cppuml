///
/// @header UML::Values::LiteralReal
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class LiteralReal
///
/// @description
///
/// A LiteralReal is a specification of a Real value.
///

#ifndef UML_VALUES_LITERALREAL
#define UML_VALUES_LITERALREAL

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

class LiteralReal :
  public virtual LiteralSpecification
{
protected:
	double	_value;
	///
	/// @var value
	/// @description
	/// Attribute value has no special properties.
	///
	/// The specified Real value.
	///

public:
	LiteralReal(void);
	///
	/// @var value
	/// @description
	/// Attribute value has no special properties.
	///
	/// The specified Real value.
	///
	virtual double 	getValue(void) const;

	virtual void	setValue(double newValue);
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
	/// @method realValue
	/// @return double
	/// @description
	///
	/// The query realValue() gives the value.
	///
	virtual double	realValue(void);
};

} // Values
} // UML

#endif // UML_VALUES_LITERALREAL