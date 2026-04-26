///
/// @header UML::Values::LiteralSpecification
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class LiteralSpecification
///
/// @description
///
/// A LiteralSpecification identifies a literal constant being modeled.
///

#ifndef UML_VALUES_LITERALSPECIFICATION
#define UML_VALUES_LITERALSPECIFICATION

#include <ValueSpecification.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>


namespace UML
{
namespace Values
{

class LiteralSpecification :
  public virtual ValueSpecification
{
protected:
public:
	LiteralSpecification(void);
};

} // Values
} // UML

#endif // UML_VALUES_LITERALSPECIFICATION