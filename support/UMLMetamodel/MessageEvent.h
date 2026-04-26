///
/// @header UML::CommonBehavior::MessageEvent
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class MessageEvent
///
/// @description
///
/// A MessageEvent specifies the receipt by an object of either an Operation call or a Signal instance.
///

#ifndef UML_COMMONBEHAVIOR_MESSAGEEVENT
#define UML_COMMONBEHAVIOR_MESSAGEEVENT

#include <Event.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>


namespace UML
{
namespace CommonBehavior
{

class MessageEvent :
  public virtual Event
{
protected:
public:
	MessageEvent(void);
};

} // CommonBehavior
} // UML

#endif // UML_COMMONBEHAVIOR_MESSAGEEVENT