///
/// @header UML::Values::LiteralNull
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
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