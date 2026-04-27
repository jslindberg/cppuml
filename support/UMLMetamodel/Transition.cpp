///
/// @header UML::StateMachines::Transition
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
/// @class Transition
///
/// @description
///
/// A Transition represents an arc between exactly one source Vertex and exactly one Target vertex (the source and targets may be the same Vertex). It may form part of a compound transition, which takes the StateMachine from one steady State configuration to another, representing the full response of the StateMachine to an occurrence of an Event that triggered it.
///
/// Rule:  state_is_external
/// Description:
///	A Transition with kind external can source any Vertex except entry points.
/// Body:
///	(kind = TransitionKind::external) implies
///		not (source.oclIsKindOf(Pseudostate) and source.oclAsType(Pseudostate).kind = PseudostateKind::entryPoint)
///
/// Rule:  join_segment_guards
/// Description:
///	A join segment must not have Guards or Triggers.
/// Body:
///	(target.oclIsKindOf(Pseudostate) and target.oclAsType(Pseudostate).kind = PseudostateKind::join) implies (guard = null and trigger->isEmpty())
///
/// Rule:  state_is_internal
/// Description:
///	A Transition with kind internal must have a State as its source, and its source and target must be equal.
/// Body:
///	(kind = TransitionKind::internal) implies
///			(source.oclIsKindOf (State) and source = target)
///
/// Rule:  outgoing_pseudostates
/// Description:
///	Transitions outgoing Pseudostates may not have a Trigger.
/// Body:
///	source.oclIsKindOf(Pseudostate) and (source.oclAsType(Pseudostate).kind <> PseudostateKind::initial) implies trigger->isEmpty()
///
/// Rule:  join_segment_state
/// Description:
///	A join segment must always originate from a State.
/// Body:
///	(target.oclIsKindOf(Pseudostate) and target.oclAsType(Pseudostate).kind = PseudostateKind::join) implies (source.oclIsKindOf(State))
///
/// Rule:  fork_segment_state
/// Description:
///	A fork segment must always target a State.
/// Body:
///	(source.oclIsKindOf(Pseudostate) and  source.oclAsType(Pseudostate).kind = PseudostateKind::fork) implies (target.oclIsKindOf(State))
///
/// Rule:  state_is_local
/// Description:
///	A Transition with kind local must have a composite State or an entry point as its source.
/// Body:
///	(kind = TransitionKind::local) implies
///			((source.oclIsKindOf (State) and source.oclAsType(State).isComposite) or
///			(source.oclIsKindOf (Pseudostate) and source.oclAsType(Pseudostate).kind = PseudostateKind::entryPoint))
///
/// Rule:  initial_transition
/// Description:
///	An initial Transition at the topmost level Region of a StateMachine that has no Trigger.
/// Body:
///	(source.oclIsKindOf(Pseudostate) and container.stateMachine->notEmpty()) implies
///		trigger->isEmpty()
///
/// Rule:  fork_segment_guards
/// Description:
///	A fork segment must not have Guards or Triggers.
/// Body:
///	(source.oclIsKindOf(Pseudostate) and source.oclAsType(Pseudostate).kind = PseudostateKind::fork) implies (guard = null and trigger->isEmpty())
///
/// Rule:  transition_vertices
/// Description:
///	The source and target Vertices of a Transition must be contained in the same StateMachine as the Transition.
/// Body:
///	let stateMachine = self.containingStateMachine() in 
///	source.containingStateMachine() = stateMachine and 
///	target.containingStateMachine() = stateMachine
///

#include <Transition.h>

#include <Region.h>
#include <Transition.h>
#include <Vertex.h>
#include <StateMachine.h>
#include <Behavior.h>
#include <Trigger.h>
#include <Constraint.h>
#include <Classifier.h>
#include <RedefinableElement.h>

UML::StateMachines::Transition::Transition(void) :
  _kind(EXTERNAL)
{
}

std::shared_ptr<UML::StateMachines::Region> UML::StateMachines::Transition::getContainer(void) const
{
	return _container;
}

void UML::StateMachines::Transition::setContainer(std::shared_ptr<UML::StateMachines::Region> newContainer)
{
	_container	= newContainer;

	setNamespaceKW(newContainer);
}

void UML::StateMachines::Transition::clearContainer(void)
{
	clearNamespaceKW();

	_container.reset();
}

std::shared_ptr<UML::CommonBehavior::Behavior> UML::StateMachines::Transition::getEffect(void) const
{
	return _effect;
}

void UML::StateMachines::Transition::setEffect(std::shared_ptr<UML::CommonBehavior::Behavior> newEffect)
{
	_effect	= newEffect;

	addOwnedElement(newEffect);
}

void UML::StateMachines::Transition::clearEffect(void)
{
	removeOwnedElement(_effect);

	_effect.reset();
}

std::shared_ptr<UML::CommonStructure::Constraint> UML::StateMachines::Transition::getGuard(void) const
{
	return _guard;
}

void UML::StateMachines::Transition::setGuard(std::shared_ptr<UML::CommonStructure::Constraint> newGuard)
{
	_guard	= newGuard;

	addOwnedRule(newGuard);
}

void UML::StateMachines::Transition::clearGuard(void)
{
	removeOwnedRule(_guard);

	_guard.reset();
}

UML::StateMachines::TransitionKind UML::StateMachines::Transition::getKind(void) const
{
	return _kind;
}

void UML::StateMachines::Transition::setKind(TransitionKind newKind)
{
	_kind	= newKind;
}

std::shared_ptr<UML::StateMachines::Transition> UML::StateMachines::Transition::getRedefinedTransition(void) const
{
	return _redefinedTransition;
}

void UML::StateMachines::Transition::setRedefinedTransition(std::shared_ptr<UML::StateMachines::Transition> newRedefinedTransition)
{
	_redefinedTransition	= newRedefinedTransition;

	addRedefinedElement(newRedefinedTransition);
}

void UML::StateMachines::Transition::clearRedefinedTransition(void)
{
	removeRedefinedElement(_redefinedTransition);

	_redefinedTransition.reset();
}

std::shared_ptr<UML::Classification::Classifier> UML::StateMachines::Transition::getRedefinitionContextRedefined(void) const
{
	return std::dynamic_pointer_cast<UML::Classification::Classifier>(getRedefinitionContext().empty() ?
	  nullptr : getRedefinitionContext()[0]);
}

void UML::StateMachines::Transition::setRedefinitionContextRedefined(std::shared_ptr<UML::Classification::Classifier> newRedefinitionContext)
{
	UML::Classification::RedefinableElement::clearRedefinitionContext();
	UML::Classification::RedefinableElement::addRedefinitionContext(newRedefinitionContext);
}

void UML::StateMachines::Transition::clearRedefinitionContextRedefined(void)
{
	UML::Classification::RedefinableElement::clearRedefinitionContext();
}

std::shared_ptr<UML::StateMachines::Vertex> UML::StateMachines::Transition::getSource(void) const
{
	return _source;
}

void UML::StateMachines::Transition::setSource(std::shared_ptr<UML::StateMachines::Vertex> newSource)
{
	_source	= newSource;
}

void UML::StateMachines::Transition::clearSource(void)
{
	_source.reset();
}

std::shared_ptr<UML::StateMachines::Vertex> UML::StateMachines::Transition::getTarget(void) const
{
	return _target;
}

void UML::StateMachines::Transition::setTarget(std::shared_ptr<UML::StateMachines::Vertex> newTarget)
{
	_target	= newTarget;
}

void UML::StateMachines::Transition::clearTarget(void)
{
	_target.reset();
}

const std::vector<std::shared_ptr<UML::CommonBehavior::Trigger>> & UML::StateMachines::Transition::getTrigger(void) const
{
	return _trigger;
}

void UML::StateMachines::Transition::addTrigger(std::shared_ptr<UML::CommonBehavior::Trigger> newTrigger)
{
	for (std::vector<std::shared_ptr<UML::CommonBehavior::Trigger>>::iterator i = _trigger.begin();
	  i != _trigger.end();
	  i++)
		if (*i == newTrigger)
			return;

	_trigger.push_back(newTrigger);

	addOwnedElement(newTrigger);
}

void UML::StateMachines::Transition::removeTrigger(std::shared_ptr<UML::CommonBehavior::Trigger> oldTrigger)
{
	removeOwnedElement(oldTrigger);

	for (std::vector<std::shared_ptr<UML::CommonBehavior::Trigger>>::iterator i = _trigger.begin();
	  i != _trigger.end();
	  i++)
		if (*i == oldTrigger)
		{
			_trigger.erase(i);
			return;
		}
}

void UML::StateMachines::Transition::clearTrigger(void)
{
	for (std::vector<std::shared_ptr<UML::CommonBehavior::Trigger>>::iterator i = _trigger.begin();
	  i != _trigger.end();
	  i++)
	{
		removeOwnedElement(*i);
	}

	_trigger.clear();
}

std::shared_ptr<UML::StateMachines::StateMachine> UML::StateMachines::Transition::containingStateMachine(void)
{
	//
	// Behavior:
	//	result = (container.containingStateMachine())
	//
	return std::shared_ptr<UML::StateMachines::StateMachine>();
}

bool UML::StateMachines::Transition::isConsistentWith(const std::shared_ptr<UML::Classification::RedefinableElement> & redefiningElement)
{
	//
	// Precondition:
	//	redefiningElement.isRedefinitionContextValid(self)
	//
	//
	// Behavior:
	//	result = (redefiningElement.oclIsKindOf(Transition) and
	//	    redefiningElement.oclAsType(Transition).source.redefinedTransition = source)
	//
	//
	// Behavior:
	//	redefiningElement.isRedefinitionContextValid(self)
	//
	return 0;
}

std::shared_ptr<UML::Classification::Classifier> UML::StateMachines::Transition::redefinitionContext(void)
{
	//
	// Behavior:
	//	result = containingStateMachine()
	//
	return std::shared_ptr<UML::Classification::Classifier>();
}
