///
/// @header UML::StateMachines::Pseudostate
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
/// @class Pseudostate
///
/// @description
///
/// A Pseudostate is an abstraction that encompasses different types of transient Vertices in the StateMachine graph. A StateMachine instance never comes to rest in a Pseudostate, instead, it will exit and enter the Pseudostate within a single run-to-completion step.
///
/// Rule:  transitions_outgoing
/// Description:
///	All transitions outgoing a fork vertex must target states in different regions of an orthogonal state.
/// Body:
///	(kind = PseudostateKind::fork) implies
///	-- for any pair of outgoing transitions there exists an orthogonal state which contains the targets of these transitions 
///	-- such that these targets belong to different regions of that orthogonal state 
///	outgoing->forAll(t1:Transition, t2:Transition | let contState:State = containingStateMachine().LCAState(t1.target, t2.target) in
///		((contState <> null) and (contState.region
///			->exists(r1:Region, r2: Region | (r1 <> r2) and t1.target.isContainedInRegion(r1) and t2.target.isContainedInRegion(r2)))))
///		
///
/// Rule:  choice_vertex
/// Description:
///	In a complete statemachine, a choice Vertex must have at least one incoming and one outgoing Transition.
/// Body:
///	(kind = PseudostateKind::choice) implies (incoming->size() >= 1 and outgoing->size() >= 1)
///
/// Rule:  outgoing_from_initial
/// Description:
///	The outgoing Transition from an initial vertex may have a behavior, but not a trigger or a guard.
/// Body:
///	(kind = PseudostateKind::initial) implies (outgoing.guard = null and outgoing.trigger->isEmpty())
///
/// Rule:  join_vertex
/// Description:
///	In a complete StateMachine, a join Vertex must have at least two incoming Transitions and exactly one outgoing Transition.
/// Body:
///	(kind = PseudostateKind::join) implies (outgoing->size() = 1 and incoming->size() >= 2)
///
/// Rule:  junction_vertex
/// Description:
///	In a complete StateMachine, a junction Vertex must have at least one incoming and one outgoing Transition.
/// Body:
///	(kind = PseudostateKind::junction) implies (incoming->size() >= 1 and outgoing->size() >= 1)
///
/// Rule:  history_vertices
/// Description:
///	History Vertices can have at most one outgoing Transition.
/// Body:
///	((kind = PseudostateKind::deepHistory) or (kind = PseudostateKind::shallowHistory)) implies (outgoing->size() <= 1)
///
/// Rule:  initial_vertex
/// Description:
///	An initial Vertex can have at most one outgoing Transition.
/// Body:
///	(kind = PseudostateKind::initial) implies (outgoing->size() <= 1)
///
/// Rule:  fork_vertex
/// Description:
///	In a complete StateMachine, a fork Vertex must have at least two outgoing Transitions and exactly one incoming Transition.
/// Body:
///	(kind = PseudostateKind::fork) implies (incoming->size() = 1 and outgoing->size() >= 2)
///
/// Rule:  transitions_incoming
/// Description:
///	All Transitions incoming a join Vertex must originate in different Regions of an orthogonal State.
/// Body:
///	(kind = PseudostateKind::join) implies
///	-- for any pair of incoming transitions there exists an orthogonal state which contains the source vetices of these transitions 
///	-- such that these source vertices belong to different regions of that orthogonal state 
///	incoming->forAll(t1:Transition, t2:Transition | let contState:State = containingStateMachine().LCAState(t1.source, t2.source) in
///		((contState <> null) and (contState.region
///			->exists(r1:Region, r2: Region | (r1 <> r2) and t1.source.isContainedInRegion(r1) and t2.source.isContainedInRegion(r2)))))
///

#include <Pseudostate.h>

#include <State.h>
#include <StateMachine.h>
#include <RedefinableElement.h>

UML::StateMachines::Pseudostate::Pseudostate(void) :
  _kind(INITIAL)
{
}

UML::StateMachines::PseudostateKind UML::StateMachines::Pseudostate::getKind(void) const
{
	return _kind;
}

void UML::StateMachines::Pseudostate::setKind(PseudostateKind newKind)
{
	_kind	= newKind;
}

std::shared_ptr<UML::StateMachines::State> UML::StateMachines::Pseudostate::getState(void) const
{
	return _state;
}

void UML::StateMachines::Pseudostate::setState(std::shared_ptr<UML::StateMachines::State> newState)
{
	_state	= newState;

	setNamespaceKW(newState);
}

void UML::StateMachines::Pseudostate::clearState(void)
{
	clearNamespaceKW();

	_state.reset();
}

std::shared_ptr<UML::StateMachines::StateMachine> UML::StateMachines::Pseudostate::getStateMachine(void) const
{
	return _stateMachine;
}

void UML::StateMachines::Pseudostate::setStateMachine(std::shared_ptr<UML::StateMachines::StateMachine> newStateMachine)
{
	_stateMachine	= newStateMachine;

	setNamespaceKW(newStateMachine);
}

void UML::StateMachines::Pseudostate::clearStateMachine(void)
{
	clearNamespaceKW();

	_stateMachine.reset();
}

bool UML::StateMachines::Pseudostate::isConsistentWith(const std::shared_ptr<UML::Classification::RedefinableElement> & redefiningElement)
{
	//
	// Precondition:
	//	redefiningElement.isRedefinitionContextValid(self)
	//
	//
	// Behavior:
	//	redefiningElement.isRedefinitionContextValid(self)
	//
	//
	// Behavior:
	//	result = (redefiningElement.oclIsKindOf(Pseudostate) and
	//	  redefiningElement.oclAsType(Pseudostate).kind = kind)
	//
	return 0;
}
