///
/// @header UML::Actions::RaiseExceptionAction
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class RaiseExceptionAction
///
/// @description
///
/// A RaiseExceptionAction is an Action that causes an exception to occur. The input value becomes the exception object.
///

#include <RaiseExceptionAction.h>

#include <InputPin.h>

UML::Actions::RaiseExceptionAction::RaiseExceptionAction(void)
{
}

std::shared_ptr<UML::Actions::InputPin> UML::Actions::RaiseExceptionAction::getException(void) const
{
	return _exception;
}

void UML::Actions::RaiseExceptionAction::setException(std::shared_ptr<UML::Actions::InputPin> newException)
{
	_exception	= newException;

	addInput(newException);
}

void UML::Actions::RaiseExceptionAction::clearException(void)
{
	removeInput(_exception);

	_exception.reset();
}
