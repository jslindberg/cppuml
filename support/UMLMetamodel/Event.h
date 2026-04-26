///
/// @header UML::CommonBehavior::Event
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class Event
///
/// @description
///
/// An Event is the specification of some occurrence that may potentially trigger effects by an object.
///

#ifndef UML_COMMONBEHAVIOR_EVENT
#define UML_COMMONBEHAVIOR_EVENT

#include <PackageableElement.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>


namespace UML
{
namespace CommonBehavior
{

class Event :
  public virtual UML::CommonStructure::PackageableElement
{
protected:
public:
	Event(void);
};

} // CommonBehavior
} // UML

#endif // UML_COMMONBEHAVIOR_EVENT