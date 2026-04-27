///
/// @header UML::CommonBehavior::AnyReceiveEvent
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// cppuml is free software: you can redistribute it and/or modify it under the
/// terms of the GNU Lesser General Public License as published by the Free
/// Software Foundation, either version 3 of the License, or (at your option)
/// any later version.
///
/// cppuml is distributed in the hope that it will be useful, but WITHOUT ANY
/// WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR
/// A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more
/// details.
///
/// You should have received a copy of the GNU Lesser General Public License
/// along with cppuml. If not, see <https://www.gnu.org/licenses/>.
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
