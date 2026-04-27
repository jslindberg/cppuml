///
/// @header UML::Actions::RaiseExceptionAction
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
