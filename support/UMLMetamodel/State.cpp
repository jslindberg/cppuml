///
/// @header UML::StateMachines::State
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
/// @class State
///
/// @description
///
/// A State models a situation during which some (usually implicit) invariant condition holds.
///
/// Rule:  entry_or_exit
/// Description:
///	Only entry or exit Pseudostates can serve as connection points.
/// Body:
///	connectionPoint->forAll(kind = PseudostateKind::entryPoint or kind = PseudostateKind::exitPoint)
///
/// Rule:  submachine_states
/// Description:
///	Only submachine States can have connection point references.
/// Body:
///	isSubmachineState implies connection->notEmpty( )
///
/// Rule:  composite_states
/// Description:
///	Only composite States can have entry or exit Pseudostates defined.
/// Body:
///	connectionPoint->notEmpty() implies isComposite
///
/// Rule:  destinations_or_sources_of_transitions
/// Description:
///	The connection point references used as destinations/sources of Transitions associated with a submachine State must be defined as entry/exit points in the submachine StateMachine.
/// Body:
///	self.isSubmachineState implies (self.connection->forAll (cp |
///	  cp.entry->forAll (ps | ps.stateMachine = self.submachine) and
///	  cp.exit->forAll (ps | ps.stateMachine = self.submachine)))
///
/// Rule:  submachine_or_regions
/// Description:
///	A State is not allowed to have both a submachine and Regions.
/// Body:
///	isComposite implies not isSubmachineState
///

#include <State.h>

#include <ConnectionPointReference.h>
#include <Pseudostate.h>
#include <Region.h>
#include <StateMachine.h>
#include <Trigger.h>
#include <Behavior.h>
#include <Constraint.h>
#include <RedefinableElement.h>

UML::StateMachines::State::State(void)
{
}

const std::vector<std::shared_ptr<UML::StateMachines::ConnectionPointReference>> & UML::StateMachines::State::getConnection(void) const
{
	return _connection;
}

void UML::StateMachines::State::addConnection(std::shared_ptr<UML::StateMachines::ConnectionPointReference> newConnection)
{
	for (std::vector<std::shared_ptr<UML::StateMachines::ConnectionPointReference>>::iterator i = _connection.begin();
	  i != _connection.end();
	  i++)
		if (*i == newConnection)
			return;

	_connection.push_back(newConnection);

	addOwnedMember(newConnection);
}

void UML::StateMachines::State::removeConnection(std::shared_ptr<UML::StateMachines::ConnectionPointReference> oldConnection)
{
	removeOwnedMember(oldConnection);

	for (std::vector<std::shared_ptr<UML::StateMachines::ConnectionPointReference>>::iterator i = _connection.begin();
	  i != _connection.end();
	  i++)
		if (*i == oldConnection)
		{
			_connection.erase(i);
			return;
		}
}

void UML::StateMachines::State::clearConnection(void)
{
	for (std::vector<std::shared_ptr<UML::StateMachines::ConnectionPointReference>>::iterator i = _connection.begin();
	  i != _connection.end();
	  i++)
	{
		removeOwnedMember(*i);
	}

	_connection.clear();
}

const std::vector<std::shared_ptr<UML::StateMachines::Pseudostate>> & UML::StateMachines::State::getConnectionPoint(void) const
{
	return _connectionPoint;
}

void UML::StateMachines::State::addConnectionPoint(std::shared_ptr<UML::StateMachines::Pseudostate> newConnectionPoint)
{
	for (std::vector<std::shared_ptr<UML::StateMachines::Pseudostate>>::iterator i = _connectionPoint.begin();
	  i != _connectionPoint.end();
	  i++)
		if (*i == newConnectionPoint)
			return;

	_connectionPoint.push_back(newConnectionPoint);

	addOwnedMember(newConnectionPoint);
}

void UML::StateMachines::State::removeConnectionPoint(std::shared_ptr<UML::StateMachines::Pseudostate> oldConnectionPoint)
{
	removeOwnedMember(oldConnectionPoint);

	for (std::vector<std::shared_ptr<UML::StateMachines::Pseudostate>>::iterator i = _connectionPoint.begin();
	  i != _connectionPoint.end();
	  i++)
		if (*i == oldConnectionPoint)
		{
			_connectionPoint.erase(i);
			return;
		}
}

void UML::StateMachines::State::clearConnectionPoint(void)
{
	for (std::vector<std::shared_ptr<UML::StateMachines::Pseudostate>>::iterator i = _connectionPoint.begin();
	  i != _connectionPoint.end();
	  i++)
	{
		removeOwnedMember(*i);
	}

	_connectionPoint.clear();
}

const std::vector<std::shared_ptr<UML::CommonBehavior::Trigger>> & UML::StateMachines::State::getDeferrableTrigger(void) const
{
	return _deferrableTrigger;
}

void UML::StateMachines::State::addDeferrableTrigger(std::shared_ptr<UML::CommonBehavior::Trigger> newDeferrableTrigger)
{
	for (std::vector<std::shared_ptr<UML::CommonBehavior::Trigger>>::iterator i = _deferrableTrigger.begin();
	  i != _deferrableTrigger.end();
	  i++)
		if (*i == newDeferrableTrigger)
			return;

	_deferrableTrigger.push_back(newDeferrableTrigger);

	addOwnedElement(newDeferrableTrigger);
}

void UML::StateMachines::State::removeDeferrableTrigger(std::shared_ptr<UML::CommonBehavior::Trigger> oldDeferrableTrigger)
{
	removeOwnedElement(oldDeferrableTrigger);

	for (std::vector<std::shared_ptr<UML::CommonBehavior::Trigger>>::iterator i = _deferrableTrigger.begin();
	  i != _deferrableTrigger.end();
	  i++)
		if (*i == oldDeferrableTrigger)
		{
			_deferrableTrigger.erase(i);
			return;
		}
}

void UML::StateMachines::State::clearDeferrableTrigger(void)
{
	for (std::vector<std::shared_ptr<UML::CommonBehavior::Trigger>>::iterator i = _deferrableTrigger.begin();
	  i != _deferrableTrigger.end();
	  i++)
	{
		removeOwnedElement(*i);
	}

	_deferrableTrigger.clear();
}

std::shared_ptr<UML::CommonBehavior::Behavior> UML::StateMachines::State::getDoActivity(void) const
{
	return _doActivity;
}

void UML::StateMachines::State::setDoActivity(std::shared_ptr<UML::CommonBehavior::Behavior> newDoActivity)
{
	_doActivity	= newDoActivity;

	addOwnedElement(newDoActivity);
}

void UML::StateMachines::State::clearDoActivity(void)
{
	removeOwnedElement(_doActivity);

	_doActivity.reset();
}

std::shared_ptr<UML::CommonBehavior::Behavior> UML::StateMachines::State::getEntry(void) const
{
	return _entry;
}

void UML::StateMachines::State::setEntry(std::shared_ptr<UML::CommonBehavior::Behavior> newEntry)
{
	_entry	= newEntry;

	addOwnedElement(newEntry);
}

void UML::StateMachines::State::clearEntry(void)
{
	removeOwnedElement(_entry);

	_entry.reset();
}

std::shared_ptr<UML::CommonBehavior::Behavior> UML::StateMachines::State::getExit(void) const
{
	return _exit;
}

void UML::StateMachines::State::setExit(std::shared_ptr<UML::CommonBehavior::Behavior> newExit)
{
	_exit	= newExit;

	addOwnedElement(newExit);
}

void UML::StateMachines::State::clearExit(void)
{
	removeOwnedElement(_exit);

	_exit.reset();
}

bool UML::StateMachines::State::getIsComposite(void) const
{
	return _isComposite;
}

void UML::StateMachines::State::setIsComposite(bool newIsComposite)
{
	_isComposite	= newIsComposite;
}

void UML::StateMachines::State::clearIsComposite(void)
{
	_isComposite	= false;
}

bool UML::StateMachines::State::getIsOrthogonal(void) const
{
	return _isOrthogonal;
}

void UML::StateMachines::State::setIsOrthogonal(bool newIsOrthogonal)
{
	_isOrthogonal	= newIsOrthogonal;
}

void UML::StateMachines::State::clearIsOrthogonal(void)
{
	_isOrthogonal	= false;
}

bool UML::StateMachines::State::getIsSimple(void) const
{
	return _isSimple;
}

void UML::StateMachines::State::setIsSimple(bool newIsSimple)
{
	_isSimple	= newIsSimple;
}

void UML::StateMachines::State::clearIsSimple(void)
{
	_isSimple	= false;
}

bool UML::StateMachines::State::getIsSubmachineState(void) const
{
	return _isSubmachineState;
}

void UML::StateMachines::State::setIsSubmachineState(bool newIsSubmachineState)
{
	_isSubmachineState	= newIsSubmachineState;
}

void UML::StateMachines::State::clearIsSubmachineState(void)
{
	_isSubmachineState	= false;
}

const std::vector<std::shared_ptr<UML::StateMachines::Region>> & UML::StateMachines::State::getRegion(void) const
{
	return _region;
}

void UML::StateMachines::State::addRegion(std::shared_ptr<UML::StateMachines::Region> newRegion)
{
	for (std::vector<std::shared_ptr<UML::StateMachines::Region>>::iterator i = _region.begin();
	  i != _region.end();
	  i++)
		if (*i == newRegion)
			return;

	_region.push_back(newRegion);

	addOwnedMember(newRegion);
}

void UML::StateMachines::State::removeRegion(std::shared_ptr<UML::StateMachines::Region> oldRegion)
{
	removeOwnedMember(oldRegion);

	for (std::vector<std::shared_ptr<UML::StateMachines::Region>>::iterator i = _region.begin();
	  i != _region.end();
	  i++)
		if (*i == oldRegion)
		{
			_region.erase(i);
			return;
		}
}

void UML::StateMachines::State::clearRegion(void)
{
	for (std::vector<std::shared_ptr<UML::StateMachines::Region>>::iterator i = _region.begin();
	  i != _region.end();
	  i++)
	{
		removeOwnedMember(*i);
	}

	_region.clear();
}

std::shared_ptr<UML::CommonStructure::Constraint> UML::StateMachines::State::getStateInvariant(void) const
{
	return _stateInvariant;
}

void UML::StateMachines::State::setStateInvariant(std::shared_ptr<UML::CommonStructure::Constraint> newStateInvariant)
{
	_stateInvariant	= newStateInvariant;

	addOwnedRule(newStateInvariant);
}

void UML::StateMachines::State::clearStateInvariant(void)
{
	removeOwnedRule(_stateInvariant);

	_stateInvariant.reset();
}

std::shared_ptr<UML::StateMachines::StateMachine> UML::StateMachines::State::getSubmachine(void) const
{
	return _submachine;
}

void UML::StateMachines::State::setSubmachine(std::shared_ptr<UML::StateMachines::StateMachine> newSubmachine)
{
	_submachine	= newSubmachine;
}

void UML::StateMachines::State::clearSubmachine(void)
{
	_submachine.reset();
}

std::shared_ptr<UML::StateMachines::StateMachine> UML::StateMachines::State::containingStateMachine(void)
{
	//
	// Behavior:
	//	result = (container.containingStateMachine())
	//
	return std::shared_ptr<UML::StateMachines::StateMachine>();
}

bool UML::StateMachines::State::isComposite(void)
{
	//
	// Behavior:
	//	result = (region->notEmpty())
	//
	return 0;
}

bool UML::StateMachines::State::isConsistentWith(const std::shared_ptr<UML::Classification::RedefinableElement> & redefiningElement)
{
	//
	// Precondition:
	//	redefiningElement.isRedefinitionContextValid(self)
	//
	//
	// Behavior:
	//	result = (redefiningElement.oclIsTypeOf(State) and 
	//	    let redefiningState : State = redefiningElement.oclAsType(State) in
	//	      submachine <> null implies (redefiningState.submachine <> null and
	//	        redefiningState.submachine.extendedStateMachine->includes(submachine)))
	//
	//
	// Behavior:
	//	redefiningElement.isRedefinitionContextValid(self)
	//
	return 0;
}

bool UML::StateMachines::State::isOrthogonal(void)
{
	//
	// Behavior:
	//	result = (region->size () > 1)
	//
	return 0;
}

bool UML::StateMachines::State::isSimple(void)
{
	//
	// Behavior:
	//	result = ((region->isEmpty()) and not isSubmachineState())
	//
	return 0;
}

bool UML::StateMachines::State::isSubmachineState(void)
{
	//
	// Behavior:
	//	result = (submachine <> null)
	//
	return 0;
}
