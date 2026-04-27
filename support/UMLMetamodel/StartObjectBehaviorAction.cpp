///
/// @header UML::Actions::StartObjectBehaviorAction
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
/// @class StartObjectBehaviorAction
///
/// @description
///
/// A StartObjectBehaviorAction is an InvocationAction that starts the execution either of a directly instantiated Behavior or of the classifierBehavior of an object. Argument values may be supplied for the input Parameters of the Behavior. If the Behavior is invoked synchronously, then output values may be obtained for output Parameters.
///
/// Rule:  multiplicity_of_object
/// Description:
///	The multiplicity of the object InputPin must be 1..1.
/// Body:
///	object.is(1,1)
///
/// Rule:  type_of_object
/// Description:
///	The type of the object InputPin must be either a Behavior or a BehavioredClassifier with a classifierBehavior.
/// Body:
///	self.behavior()<>null
///
/// Rule:  no_onport
/// Description:
///	A StartObjectBehaviorAction may not specify onPort.
/// Body:
///	onPort->isEmpty()
///

#include <StartObjectBehaviorAction.h>

#include <InputPin.h>
#include <Parameter.h>
#include <Behavior.h>

UML::Actions::StartObjectBehaviorAction::StartObjectBehaviorAction(void)
{
}

std::shared_ptr<UML::Actions::InputPin> UML::Actions::StartObjectBehaviorAction::getObject(void) const
{
	return _object;
}

void UML::Actions::StartObjectBehaviorAction::setObject(std::shared_ptr<UML::Actions::InputPin> newObject)
{
	_object	= newObject;

	addInput(newObject);
}

void UML::Actions::StartObjectBehaviorAction::clearObject(void)
{
	removeInput(_object);

	_object.reset();
}

std::vector<std::shared_ptr<UML::Classification::Parameter>> UML::Actions::StartObjectBehaviorAction::outputParameters(void)
{
	//
	// Behavior:
	//	result = (self.behavior().outputParameters())
	//
	return std::vector<std::shared_ptr<UML::Classification::Parameter>>();
}

std::vector<std::shared_ptr<UML::Classification::Parameter>> UML::Actions::StartObjectBehaviorAction::inputParameters(void)
{
	//
	// Behavior:
	//	result = (self.behavior().inputParameters())
	//
	return std::vector<std::shared_ptr<UML::Classification::Parameter>>();
}

std::shared_ptr<UML::CommonBehavior::Behavior> UML::Actions::StartObjectBehaviorAction::behavior(void)
{
	//
	// Behavior:
	//	result = (if object.type.oclIsKindOf(Behavior) then
	//	    object.type.oclAsType(Behavior)
	//	  else if object.type.oclIsKindOf(BehavioredClassifier) then
	//	    object.type.oclAsType(BehavioredClassifier).classifierBehavior
	//	  else
	//	    null
	//	  endif
	//	  endif)
	//
	return std::shared_ptr<UML::CommonBehavior::Behavior>();
}
