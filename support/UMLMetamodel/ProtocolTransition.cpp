///
/// @header UML::StateMachines::ProtocolTransition
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class ProtocolTransition
///
/// @description
///
/// A ProtocolTransition specifies a legal Transition for an Operation. Transitions of ProtocolStateMachines have the following information: a pre-condition (guard), a Trigger, and a post-condition. Every ProtocolTransition is associated with at most one BehavioralFeature belonging to the context Classifier of the ProtocolStateMachine.
///
/// Rule:  refers_to_operation
/// Description:
///	If a ProtocolTransition refers to an Operation (i.e., has a CallEvent trigger corresponding to an Operation), then that Operation should apply to the context Classifier of the StateMachine of the ProtocolTransition.
/// Body:
///	if (referred()->notEmpty() and containingStateMachine()._'context'->notEmpty()) then 
///	    containingStateMachine()._'context'.oclAsType(BehavioredClassifier).allFeatures()->includesAll(referred())
///	else true endif
///
/// Rule:  associated_actions
/// Description:
///	A ProtocolTransition never has associated Behaviors.
/// Body:
///	effect = null
///
/// Rule:  belongs_to_psm
/// Description:
///	A ProtocolTransition always belongs to a ProtocolStateMachine.
/// Body:
///	container.belongsToPSM()
///

#include <ProtocolTransition.h>

#include <Constraint.h>
#include <Operation.h>

UML::StateMachines::ProtocolTransition::ProtocolTransition(void)
{
}

std::shared_ptr<UML::CommonStructure::Constraint> UML::StateMachines::ProtocolTransition::getPostCondition(void) const
{
	return _postCondition;
}

void UML::StateMachines::ProtocolTransition::setPostCondition(std::shared_ptr<UML::CommonStructure::Constraint> newPostCondition)
{
	_postCondition	= newPostCondition;

	addOwnedRule(newPostCondition);
}

void UML::StateMachines::ProtocolTransition::clearPostCondition(void)
{
	removeOwnedRule(_postCondition);

	_postCondition.reset();
}

std::shared_ptr<UML::CommonStructure::Constraint> UML::StateMachines::ProtocolTransition::getPreCondition(void) const
{
	return _preCondition;
}

void UML::StateMachines::ProtocolTransition::setPreCondition(std::shared_ptr<UML::CommonStructure::Constraint> newPreCondition)
{
	_preCondition	= newPreCondition;

	setGuard(newPreCondition);
}

void UML::StateMachines::ProtocolTransition::clearPreCondition(void)
{
	clearGuard();

	_preCondition.reset();
}

const std::vector<std::shared_ptr<UML::Classification::Operation>> & UML::StateMachines::ProtocolTransition::getReferred(void) const
{
	return _referred;
}

void UML::StateMachines::ProtocolTransition::addReferred(std::shared_ptr<UML::Classification::Operation> newReferred)
{
	for (std::vector<std::shared_ptr<UML::Classification::Operation>>::iterator i = _referred.begin();
	  i != _referred.end();
	  i++)
		if (*i == newReferred)
			return;

	_referred.push_back(newReferred);
}

void UML::StateMachines::ProtocolTransition::removeReferred(std::shared_ptr<UML::Classification::Operation> oldReferred)
{
	for (std::vector<std::shared_ptr<UML::Classification::Operation>>::iterator i = _referred.begin();
	  i != _referred.end();
	  i++)
		if (*i == oldReferred)
		{
			_referred.erase(i);
			return;
		}
}

void UML::StateMachines::ProtocolTransition::clearReferred(void)
{
	_referred.clear();
}

std::vector<std::shared_ptr<UML::Classification::Operation>> UML::StateMachines::ProtocolTransition::referred(void)
{
	//
	// Behavior:
	//	result = (trigger->collect(event)->select(oclIsKindOf(CallEvent))->collect(oclAsType(CallEvent).operation)->asSet())
	//
	return std::vector<std::shared_ptr<UML::Classification::Operation>>();
}
