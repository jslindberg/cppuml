///
/// @header UML::Values::Observation
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class Observation
///
/// @description
///
/// Observation specifies a value determined by observing an event or events that occur relative to other model Elements.
///

#ifndef UML_VALUES_OBSERVATION
#define UML_VALUES_OBSERVATION

#include <PackageableElement.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>


namespace UML
{
namespace Values
{

class Observation :
  public virtual UML::CommonStructure::PackageableElement
{
protected:
public:
	Observation(void);
};

} // Values
} // UML

#endif // UML_VALUES_OBSERVATION