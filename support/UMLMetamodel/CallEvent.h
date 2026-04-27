///
/// @header UML::CommonBehavior::CallEvent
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
/// @class CallEvent
///
/// @description
///
/// A CallEvent models the receipt by an object of a message invoking a call of an Operation.
///

#ifndef UML_COMMONBEHAVIOR_CALLEVENT
#define UML_COMMONBEHAVIOR_CALLEVENT

#include <MessageEvent.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace Classification
	{
		class Operation;
	}
}

namespace UML
{
namespace CommonBehavior
{

class CallEvent :
  public virtual MessageEvent
{
protected:
	mutable std::shared_ptr<UML::Classification::Operation>	_operation;
	///
	/// @var operation
	/// @description
	/// Attribute operation has no special properties.
	///
	/// Designates the Operation whose invocation raised the CalEvent.
	///

public:
	CallEvent(void);
	///
	/// @var operation
	/// @description
	/// Attribute operation has no special properties.
	///
	/// Designates the Operation whose invocation raised the CalEvent.
	///
	virtual std::shared_ptr<UML::Classification::Operation> 	getOperation(void) const;

	virtual void	setOperation(std::shared_ptr<UML::Classification::Operation> newOperation);
	virtual void	clearOperation(void);

};

} // CommonBehavior
} // UML

#endif // UML_COMMONBEHAVIOR_CALLEVENT
