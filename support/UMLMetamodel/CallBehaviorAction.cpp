///
/// @header UML::Actions::CallBehaviorAction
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
/// @class CallBehaviorAction
///
/// @description
///
/// A CallBehaviorAction is a CallAction that invokes a Behavior directly. The argument values of the CallBehaviorAction are passed on the input Parameters of the invoked Behavior. If the call is synchronous, the execution of the CallBehaviorAction waits until the execution of the invoked Behavior completes and the values of output Parameters of the Behavior are placed on the result OutputPins. If the call is asynchronous, the CallBehaviorAction completes immediately and no results values can be provided.
///
/// Rule:  no_onport
/// Description:
///	A CallBehaviorAction may not specify onPort.
/// Body:
///	onPort=null
///

#include <CallBehaviorAction.h>

#include <Behavior.h>
#include <Parameter.h>

UML::Actions::CallBehaviorAction::CallBehaviorAction(void)
{
}

std::shared_ptr<UML::CommonBehavior::Behavior> UML::Actions::CallBehaviorAction::getBehavior(void) const
{
	return _behavior;
}

void UML::Actions::CallBehaviorAction::setBehavior(std::shared_ptr<UML::CommonBehavior::Behavior> newBehavior)
{
	_behavior	= newBehavior;
}

void UML::Actions::CallBehaviorAction::clearBehavior(void)
{
	_behavior.reset();
}

std::vector<std::shared_ptr<UML::Classification::Parameter>> UML::Actions::CallBehaviorAction::outputParameters(void)
{
	//
	// Behavior:
	//	result = (behavior.outputParameters())
	//
	return std::vector<std::shared_ptr<UML::Classification::Parameter>>();
}

std::vector<std::shared_ptr<UML::Classification::Parameter>> UML::Actions::CallBehaviorAction::inputParameters(void)
{
	//
	// Behavior:
	//	result = (behavior.inputParameters())
	//
	return std::vector<std::shared_ptr<UML::Classification::Parameter>>();
}
