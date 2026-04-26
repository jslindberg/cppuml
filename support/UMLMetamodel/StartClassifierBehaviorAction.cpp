///
/// @header UML::Actions::StartClassifierBehaviorAction
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class StartClassifierBehaviorAction
///
/// @description
///
/// A StartClassifierBehaviorAction is an Action that starts the classifierBehavior of the input object.
///
/// Rule:  multiplicity
/// Description:
///	The multiplicity of the object InputPin is 1..1
/// Body:
///	object.is(1,1)
///
/// Rule:  type_has_classifier
/// Description:
///	If the InputPin has a type, then the type or one of its ancestors must have a classifierBehavior.
/// Body:
///	object.type->notEmpty() implies 
///	   (object.type.oclIsKindOf(BehavioredClassifier) and object.type.oclAsType(BehavioredClassifier).classifierBehavior<>null)
///

#include <StartClassifierBehaviorAction.h>

#include <InputPin.h>

UML::Actions::StartClassifierBehaviorAction::StartClassifierBehaviorAction(void)
{
}

std::shared_ptr<UML::Actions::InputPin> UML::Actions::StartClassifierBehaviorAction::getObject(void) const
{
	return _object;
}

void UML::Actions::StartClassifierBehaviorAction::setObject(std::shared_ptr<UML::Actions::InputPin> newObject)
{
	_object	= newObject;

	addInput(newObject);
}

void UML::Actions::StartClassifierBehaviorAction::clearObject(void)
{
	removeInput(_object);

	_object.reset();
}
