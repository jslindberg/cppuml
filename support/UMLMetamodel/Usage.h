///
/// @header UML::CommonStructure::Usage
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class Usage
///
/// @description
///
/// A Usage is a Dependency in which the client Element requires the supplier Element (or set of Elements) for its full implementation or operation.
///

#ifndef UML_COMMONSTRUCTURE_USAGE
#define UML_COMMONSTRUCTURE_USAGE

#include <Dependency.h>
#include <CommonStructureEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>


namespace UML
{
namespace CommonStructure
{

class Usage :
  public virtual Dependency
{
protected:
public:
	Usage(void);
};

} // CommonStructure
} // UML

#endif // UML_COMMONSTRUCTURE_USAGE