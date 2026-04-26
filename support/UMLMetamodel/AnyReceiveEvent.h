///
/// @header UML::CommonBehavior::AnyReceiveEvent
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class AnyReceiveEvent
///
/// @description
///
/// A trigger for an AnyReceiveEvent is triggered by the receipt of any message that is not explicitly handled by any related trigger.
///

#ifndef UML_COMMONBEHAVIOR_ANYRECEIVEEVENT
#define UML_COMMONBEHAVIOR_ANYRECEIVEEVENT

#include <MessageEvent.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>


namespace UML
{
namespace CommonBehavior
{

class AnyReceiveEvent :
  public virtual MessageEvent
{
protected:
public:
	AnyReceiveEvent(void);
};

} // CommonBehavior
} // UML

#endif // UML_COMMONBEHAVIOR_ANYRECEIVEEVENT