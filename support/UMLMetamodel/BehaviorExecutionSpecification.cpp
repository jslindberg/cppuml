///
/// @header UML::Interactions::BehaviorExecutionSpecification
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class BehaviorExecutionSpecification
///
/// @description
///
/// A BehaviorExecutionSpecification is a kind of ExecutionSpecification representing the execution of a Behavior.
///

#include <BehaviorExecutionSpecification.h>

#include <Behavior.h>

UML::Interactions::BehaviorExecutionSpecification::BehaviorExecutionSpecification(void)
{
}

std::shared_ptr<UML::CommonBehavior::Behavior> UML::Interactions::BehaviorExecutionSpecification::getBehavior(void) const
{
	return _behavior;
}

void UML::Interactions::BehaviorExecutionSpecification::setBehavior(std::shared_ptr<UML::CommonBehavior::Behavior> newBehavior)
{
	_behavior	= newBehavior;
}

void UML::Interactions::BehaviorExecutionSpecification::clearBehavior(void)
{
	_behavior.reset();
}
