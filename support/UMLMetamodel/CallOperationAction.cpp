///
/// @header UML::Actions::CallOperationAction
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
/// @class CallOperationAction
///
/// @description
///
/// A CallOperationAction is a CallAction that transmits an Operation call request to the target object, where it may cause the invocation of associated Behavior. The argument values of the CallOperationAction are passed on the input Parameters of the Operation. If call is synchronous, the execution of the CallOperationAction waits until the execution of the invoked Operation completes and the values of output Parameters of the Operation are placed on the result OutputPins. If the call is asynchronous, the CallOperationAction completes immediately and no results values can be provided.
///
/// Rule:  type_target_pin
/// Description:
///	If onPort has no value, the operation must be an owned or inherited feature of the type of the target InputPin, otherwise the Port given by onPort must be an owned or inherited feature of the type of the target InputPin, and the Port must have a required or provided Interface with the operation as an owned or inherited feature.
/// Body:
///	if onPort=null then  target.type.oclAsType(Classifier).allFeatures()->includes(operation)
///	else target.type.oclAsType(Classifier).allFeatures()->includes(onPort) and onPort.provided->union(onPort.required).allFeatures()->includes(operation)
///	endif
///

#include <CallOperationAction.h>

#include <Operation.h>
#include <Parameter.h>
#include <InputPin.h>

UML::Actions::CallOperationAction::CallOperationAction(void)
{
}

std::shared_ptr<UML::Classification::Operation> UML::Actions::CallOperationAction::getOperation(void) const
{
	return _operation;
}

void UML::Actions::CallOperationAction::setOperation(std::shared_ptr<UML::Classification::Operation> newOperation)
{
	_operation	= newOperation;
}

void UML::Actions::CallOperationAction::clearOperation(void)
{
	_operation.reset();
}

std::shared_ptr<UML::Actions::InputPin> UML::Actions::CallOperationAction::getTarget(void) const
{
	return _target;
}

void UML::Actions::CallOperationAction::setTarget(std::shared_ptr<UML::Actions::InputPin> newTarget)
{
	_target	= newTarget;

	addInput(newTarget);
}

void UML::Actions::CallOperationAction::clearTarget(void)
{
	removeInput(_target);

	_target.reset();
}

std::vector<std::shared_ptr<UML::Classification::Parameter>> UML::Actions::CallOperationAction::outputParameters(void)
{
	//
	// Behavior:
	//	result = (operation.outputParameters())
	//
	return std::vector<std::shared_ptr<UML::Classification::Parameter>>();
}

std::vector<std::shared_ptr<UML::Classification::Parameter>> UML::Actions::CallOperationAction::inputParameters(void)
{
	//
	// Behavior:
	//	result = (operation.inputParameters())
	//
	return std::vector<std::shared_ptr<UML::Classification::Parameter>>();
}
