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

#include <CallEvent.h>

#include <Operation.h>

UML::CommonBehavior::CallEvent::CallEvent(void)
{
}

std::shared_ptr<UML::Classification::Operation> UML::CommonBehavior::CallEvent::getOperation(void) const
{
	return _operation;
}

void UML::CommonBehavior::CallEvent::setOperation(std::shared_ptr<UML::Classification::Operation> newOperation)
{
	_operation	= newOperation;
}

void UML::CommonBehavior::CallEvent::clearOperation(void)
{
	_operation.reset();
}
