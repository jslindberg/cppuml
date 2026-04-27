///
/// @header UML::Actions::SendObjectAction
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
/// @class SendObjectAction
///
/// @description
///
/// A SendObjectAction is an InvocationAction that transmits an input object to the target object, which is handled as a request message by the target object. The requestor continues execution immediately after the object is sent out and cannot receive reply values.
///
/// Rule:  type_target_pin
/// Description:
///	If onPort is not empty, the Port given by onPort must be an owned or inherited feature of the type of the target InputPin.
/// Body:
///	onPort<>null implies target.type.oclAsType(Classifier).allFeatures()->includes(onPort)
///

#include <SendObjectAction.h>

#include <InputPin.h>

UML::Actions::SendObjectAction::SendObjectAction(void)
{
}

std::shared_ptr<UML::Actions::InputPin> UML::Actions::SendObjectAction::getRequest(void) const
{
	_request	= std::dynamic_pointer_cast<UML::Actions::InputPin>(getArgument().empty() ?
	  nullptr : getArgument()[0]);
	return _request;
}

void UML::Actions::SendObjectAction::setRequest(std::shared_ptr<UML::Actions::InputPin> newRequest)
{
	_request	= newRequest;
	clearArgument();
	addArgument(newRequest);
}

void UML::Actions::SendObjectAction::clearRequest(void)
{
	_request.reset();
	clearArgument();
}

std::shared_ptr<UML::Actions::InputPin> UML::Actions::SendObjectAction::getTarget(void) const
{
	return _target;
}

void UML::Actions::SendObjectAction::setTarget(std::shared_ptr<UML::Actions::InputPin> newTarget)
{
	_target	= newTarget;

	addInput(newTarget);
}

void UML::Actions::SendObjectAction::clearTarget(void)
{
	removeInput(_target);

	_target.reset();
}
