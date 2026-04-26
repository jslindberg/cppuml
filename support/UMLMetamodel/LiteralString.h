///
/// @header UML::Values::LiteralString
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class LiteralString
///
/// @description
///
/// A LiteralString is a specification of a String value.
///

#ifndef UML_VALUES_LITERALSTRING
#define UML_VALUES_LITERALSTRING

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

class LiteralString :
  public virtual LiteralSpecification
{
protected:
	std::string	_value;
	///
	/// @var value
	/// @description
	/// Attribute value has no special properties.
	///
	/// The specified String value.
	///

public:
	LiteralString(void);
	///
	/// @var value
	/// @description
	/// Attribute value has no special properties.
	///
	/// The specified String value.
	///
	virtual const std::string & 	getValue(void) const;

	virtual void	setValue(const std::string & newValue);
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
	/// @method stringValue
	/// @return std::string
	/// @description
	///
	/// The query stringValue() gives the value.
	///
	virtual std::string	stringValue(void);
};

} // Values
} // UML

#endif // UML_VALUES_LITERALSTRING