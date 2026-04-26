///
/// @header UML::Interactions::ActionExecutionSpecification
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class ActionExecutionSpecification
///
/// @description
///
/// An ActionExecutionSpecification is a kind of ExecutionSpecification representing the execution of an Action.
///
/// Rule:  action_referenced
/// Description:
///	The Action referenced by the ActionExecutionSpecification must be owned by the Interaction owning that ActionExecutionSpecification.
/// Body:
///	(enclosingInteraction->notEmpty() or enclosingOperand.combinedFragment->notEmpty()) and
///	let parentInteraction : Set(Interaction) = enclosingInteraction.oclAsType(Interaction)->asSet()->union(
///	enclosingOperand.combinedFragment->closure(enclosingOperand.combinedFragment)->
///	collect(enclosingInteraction).oclAsType(Interaction)->asSet()) in
///	(parentInteraction->size() = 1) and self.action.interaction->asSet() = parentInteraction
///

#include <ActionExecutionSpecification.h>

#include <Action.h>

UML::Interactions::ActionExecutionSpecification::ActionExecutionSpecification(void)
{
}

std::shared_ptr<UML::Actions::Action> UML::Interactions::ActionExecutionSpecification::getAction(void) const
{
	return _action;
}

void UML::Interactions::ActionExecutionSpecification::setAction(std::shared_ptr<UML::Actions::Action> newAction)
{
	_action	= newAction;
}

void UML::Interactions::ActionExecutionSpecification::clearAction(void)
{
	_action.reset();
}
