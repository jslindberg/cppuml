///
/// @header UML::CommonBehavior::CallEvent
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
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
