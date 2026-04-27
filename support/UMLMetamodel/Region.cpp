///
/// @header UML::StateMachines::Region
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
/// @class Region
///
/// @description
///
/// A Region is a top-level part of a StateMachine or a composite State, that serves as a container for the Vertices and Transitions of the StateMachine. A StateMachine or composite State may contain multiple Regions representing behaviors that may occur in parallel.
///
/// Rule:  deep_history_vertex
/// Description:
///	A Region can have at most one deep history Vertex.
/// Body:
///	self.subvertex->select (oclIsKindOf(Pseudostate))->collect(oclAsType(Pseudostate))->
///	   select(kind = PseudostateKind::deepHistory)->size() <= 1
///
/// Rule:  shallow_history_vertex
/// Description:
///	A Region can have at most one shallow history Vertex.
/// Body:
///	subvertex->select(oclIsKindOf(Pseudostate))->collect(oclAsType(Pseudostate))->
///	  select(kind = PseudostateKind::shallowHistory)->size() <= 1
///
/// Rule:  owned
/// Description:
///	If a Region is owned by a StateMachine, then it cannot also be owned by a State and vice versa.
/// Body:
///	(stateMachine <> null implies state = null) and (state <> null implies stateMachine = null)
///
/// Rule:  initial_vertex
/// Description:
///	A Region can have at most one initial Vertex.
/// Body:
///	self.subvertex->select (oclIsKindOf(Pseudostate))->collect(oclAsType(Pseudostate))->
///	  select(kind = PseudostateKind::initial)->size() <= 1
///

#include <Region.h>

#include <Region.h>
#include <State.h>
#include <StateMachine.h>
#include <Vertex.h>
#include <Transition.h>
#include <Classifier.h>
#include <RedefinableElement.h>

UML::StateMachines::Region::Region(void)
{
}

std::shared_ptr<UML::StateMachines::Region> UML::StateMachines::Region::getExtendedRegion(void) const
{
	return _extendedRegion;
}

void UML::StateMachines::Region::setExtendedRegion(std::shared_ptr<UML::StateMachines::Region> newExtendedRegion)
{
	_extendedRegion	= newExtendedRegion;

	addRedefinedElement(newExtendedRegion);
}

void UML::StateMachines::Region::clearExtendedRegion(void)
{
	removeRedefinedElement(_extendedRegion);

	_extendedRegion.reset();
}

std::shared_ptr<UML::Classification::Classifier> UML::StateMachines::Region::getRedefinitionContextRedefined(void) const
{
	return std::dynamic_pointer_cast<UML::Classification::Classifier>(getRedefinitionContext().empty() ?
	  nullptr : getRedefinitionContext()[0]);
}

void UML::StateMachines::Region::setRedefinitionContextRedefined(std::shared_ptr<UML::Classification::Classifier> newRedefinitionContext)
{
	UML::Classification::RedefinableElement::clearRedefinitionContext();
	UML::Classification::RedefinableElement::addRedefinitionContext(newRedefinitionContext);
}

void UML::StateMachines::Region::clearRedefinitionContextRedefined(void)
{
	UML::Classification::RedefinableElement::clearRedefinitionContext();
}

std::shared_ptr<UML::StateMachines::State> UML::StateMachines::Region::getState(void) const
{
	return _state;
}

void UML::StateMachines::Region::setState(std::shared_ptr<UML::StateMachines::State> newState)
{
	_state	= newState;

	setNamespaceKW(newState);
}

void UML::StateMachines::Region::clearState(void)
{
	clearNamespaceKW();

	_state.reset();
}

std::shared_ptr<UML::StateMachines::StateMachine> UML::StateMachines::Region::getStateMachine(void) const
{
	return _stateMachine;
}

void UML::StateMachines::Region::setStateMachine(std::shared_ptr<UML::StateMachines::StateMachine> newStateMachine)
{
	_stateMachine	= newStateMachine;

	setNamespaceKW(newStateMachine);
}

void UML::StateMachines::Region::clearStateMachine(void)
{
	clearNamespaceKW();

	_stateMachine.reset();
}

const std::vector<std::shared_ptr<UML::StateMachines::Vertex>> & UML::StateMachines::Region::getSubvertex(void) const
{
	return _subvertex;
}

void UML::StateMachines::Region::addSubvertex(std::shared_ptr<UML::StateMachines::Vertex> newSubvertex)
{
	for (std::vector<std::shared_ptr<UML::StateMachines::Vertex>>::iterator i = _subvertex.begin();
	  i != _subvertex.end();
	  i++)
		if (*i == newSubvertex)
			return;

	_subvertex.push_back(newSubvertex);

	addOwnedMember(newSubvertex);
}

void UML::StateMachines::Region::removeSubvertex(std::shared_ptr<UML::StateMachines::Vertex> oldSubvertex)
{
	removeOwnedMember(oldSubvertex);

	for (std::vector<std::shared_ptr<UML::StateMachines::Vertex>>::iterator i = _subvertex.begin();
	  i != _subvertex.end();
	  i++)
		if (*i == oldSubvertex)
		{
			_subvertex.erase(i);
			return;
		}
}

void UML::StateMachines::Region::clearSubvertex(void)
{
	for (std::vector<std::shared_ptr<UML::StateMachines::Vertex>>::iterator i = _subvertex.begin();
	  i != _subvertex.end();
	  i++)
	{
		removeOwnedMember(*i);
	}

	_subvertex.clear();
}

const std::vector<std::shared_ptr<UML::StateMachines::Transition>> & UML::StateMachines::Region::getTransition(void) const
{
	return _transition;
}

void UML::StateMachines::Region::addTransition(std::shared_ptr<UML::StateMachines::Transition> newTransition)
{
	for (std::vector<std::shared_ptr<UML::StateMachines::Transition>>::iterator i = _transition.begin();
	  i != _transition.end();
	  i++)
		if (*i == newTransition)
			return;

	_transition.push_back(newTransition);

	addOwnedMember(newTransition);
}

void UML::StateMachines::Region::removeTransition(std::shared_ptr<UML::StateMachines::Transition> oldTransition)
{
	removeOwnedMember(oldTransition);

	for (std::vector<std::shared_ptr<UML::StateMachines::Transition>>::iterator i = _transition.begin();
	  i != _transition.end();
	  i++)
		if (*i == oldTransition)
		{
			_transition.erase(i);
			return;
		}
}

void UML::StateMachines::Region::clearTransition(void)
{
	for (std::vector<std::shared_ptr<UML::StateMachines::Transition>>::iterator i = _transition.begin();
	  i != _transition.end();
	  i++)
	{
		removeOwnedMember(*i);
	}

	_transition.clear();
}

bool UML::StateMachines::Region::belongsToPSM(void)
{
	//
	// Behavior:
	//	result = (if  stateMachine <> null 
	//	  then
	//	    stateMachine.oclIsKindOf(ProtocolStateMachine)
	//	  else 
	//	    state <> null  implies  state.container.belongsToPSM()
	//	  endif )
	//
	return 0;
}

std::shared_ptr<UML::StateMachines::StateMachine> UML::StateMachines::Region::containingStateMachine(void)
{
	//
	// Behavior:
	//	result = (if stateMachine = null 
	//	  then
	//	    state.containingStateMachine()
	//	  else
	//	    stateMachine
	//	  endif)
	//
	return std::shared_ptr<UML::StateMachines::StateMachine>();
}

bool UML::StateMachines::Region::isConsistentWith(const std::shared_ptr<UML::Classification::RedefinableElement> & redefiningElement)
{
	//
	// Precondition:
	//	redefiningElement.isRedefinitionContextValid(self)
	//
	//
	// Behavior:
	//	result = true
	//
	//
	// Behavior:
	//	redefiningElement.isRedefinitionContextValid(self)
	//
	return 0;
}

bool UML::StateMachines::Region::isRedefinitionContextValid(const std::shared_ptr<UML::Classification::RedefinableElement> & redefinedElement)
{
	//
	// Behavior:
	//	result = (if redefinedElement.oclIsKindOf(Region) then
	//	    let redefinedRegion : Region = redefinedElement.oclAsType(Region) in
	//	      if stateMachine->isEmpty() then
	//	      -- the Region is owned by a State
	//	        (state.redefinedState->notEmpty() and state.redefinedState.region->includes(redefinedRegion))
	//	      else -- the region is owned by a StateMachine
	//	        (stateMachine.extendedStateMachine->notEmpty() and
	//	          stateMachine.extendedStateMachine->exists(sm : StateMachine |
	//	            sm.region->includes(redefinedRegion)))
	//	      endif
	//	  else
	//	    false
	//	  endif)
	//
	return 0;
}

std::shared_ptr<UML::Classification::Classifier> UML::StateMachines::Region::redefinitionContext(void)
{
	//
	// Behavior:
	//	result = containingStateMachine()
	//
	return std::shared_ptr<UML::Classification::Classifier>();
}
