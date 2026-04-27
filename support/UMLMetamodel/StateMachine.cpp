///
/// @header UML::StateMachines::StateMachine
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
/// @class StateMachine
///
/// @description
///
/// StateMachines can be used to express event-driven behaviors of parts of a system. Behavior is modeled as a traversal of a graph of Vertices interconnected by one or more joined Transition arcs that are triggered by the dispatching of successive Event occurrences. During this traversal, the StateMachine may execute a sequence of Behaviors associated with various elements of the StateMachine.
///
/// Rule:  connection_points
/// Description:
///	The connection points of a StateMachine are Pseudostates of kind entry point or exit point.
/// Body:
///	connectionPoint->forAll (kind = PseudostateKind::entryPoint or kind = PseudostateKind::exitPoint)
///
/// Rule:  classifier_context
/// Description:
///	The Classifier context of a StateMachine cannot be an Interface.
/// Body:
///	_'context' <> null implies not _'context'.oclIsKindOf(Interface)
///
/// Rule:  method
/// Description:
///	A StateMachine as the method for a BehavioralFeature cannot have entry/exit connection points.
/// Body:
///	specification <> null implies connectionPoint->isEmpty()
///
/// Rule:  context_classifier
/// Description:
///	The context Classifier of the method StateMachine of a BehavioralFeature must be the Classifier that owns the BehavioralFeature.
/// Body:
///	specification <> null implies ( _'context' <> null and specification.featuringClassifier->exists(c | c = _'context'))
///

#include <StateMachine.h>

#include <Pseudostate.h>
#include <StateMachine.h>
#include <Region.h>
#include <State.h>
#include <Vertex.h>
#include <RedefinableElement.h>

UML::StateMachines::StateMachine::StateMachine(void)
{
}

const std::vector<std::shared_ptr<UML::StateMachines::Pseudostate>> & UML::StateMachines::StateMachine::getConnectionPoint(void) const
{
	return _connectionPoint;
}

void UML::StateMachines::StateMachine::addConnectionPoint(std::shared_ptr<UML::StateMachines::Pseudostate> newConnectionPoint)
{
	for (std::vector<std::shared_ptr<UML::StateMachines::Pseudostate>>::iterator i = _connectionPoint.begin();
	  i != _connectionPoint.end();
	  i++)
		if (*i == newConnectionPoint)
			return;

	_connectionPoint.push_back(newConnectionPoint);

	addOwnedMember(newConnectionPoint);
}

void UML::StateMachines::StateMachine::removeConnectionPoint(std::shared_ptr<UML::StateMachines::Pseudostate> oldConnectionPoint)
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

void UML::StateMachines::StateMachine::clearConnectionPoint(void)
{
	for (std::vector<std::shared_ptr<UML::StateMachines::Pseudostate>>::iterator i = _connectionPoint.begin();
	  i != _connectionPoint.end();
	  i++)
	{
		removeOwnedMember(*i);
	}

	_connectionPoint.clear();
}

const std::vector<std::shared_ptr<UML::StateMachines::StateMachine>> & UML::StateMachines::StateMachine::getExtendedStateMachine(void) const
{
	std::vector<std::shared_ptr<UML::StateMachines::StateMachine>>::size_type maxI(getRedefinedBehavior().size());
	_extendedStateMachine.resize(maxI);
	auto & tempAntecedent(getRedefinedBehavior());

	for (std::vector<std::shared_ptr<UML::StateMachines::StateMachine>>::size_type i = 0; i < maxI; i++)
		if (auto t = std::dynamic_pointer_cast<UML::StateMachines::StateMachine>(tempAntecedent[i]))
			_extendedStateMachine[i] = t;

	return _extendedStateMachine;
}

void UML::StateMachines::StateMachine::addExtendedStateMachine(std::shared_ptr<UML::StateMachines::StateMachine> newExtendedStateMachine)
{
	addRedefinedBehavior(newExtendedStateMachine);
}

void UML::StateMachines::StateMachine::removeExtendedStateMachine(std::shared_ptr<UML::StateMachines::StateMachine> oldExtendedStateMachine)
{
	removeRedefinedBehavior(oldExtendedStateMachine);
}

void UML::StateMachines::StateMachine::clearExtendedStateMachine(void)
{
	clearRedefinedBehavior();
}

const std::vector<std::shared_ptr<UML::StateMachines::Region>> & UML::StateMachines::StateMachine::getRegion(void) const
{
	return _region;
}

void UML::StateMachines::StateMachine::addRegion(std::shared_ptr<UML::StateMachines::Region> newRegion)
{
	for (std::vector<std::shared_ptr<UML::StateMachines::Region>>::iterator i = _region.begin();
	  i != _region.end();
	  i++)
		if (*i == newRegion)
			return;

	_region.push_back(newRegion);

	addOwnedMember(newRegion);
}

void UML::StateMachines::StateMachine::removeRegion(std::shared_ptr<UML::StateMachines::Region> oldRegion)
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

void UML::StateMachines::StateMachine::clearRegion(void)
{
	for (std::vector<std::shared_ptr<UML::StateMachines::Region>>::iterator i = _region.begin();
	  i != _region.end();
	  i++)
	{
		removeOwnedMember(*i);
	}

	_region.clear();
}

const std::vector<std::shared_ptr<UML::StateMachines::State>> & UML::StateMachines::StateMachine::getSubmachineState(void) const
{
	return _submachineState;
}

void UML::StateMachines::StateMachine::addSubmachineState(std::shared_ptr<UML::StateMachines::State> newSubmachineState)
{
	for (std::vector<std::shared_ptr<UML::StateMachines::State>>::iterator i = _submachineState.begin();
	  i != _submachineState.end();
	  i++)
		if (*i == newSubmachineState)
			return;

	_submachineState.push_back(newSubmachineState);
}

void UML::StateMachines::StateMachine::removeSubmachineState(std::shared_ptr<UML::StateMachines::State> oldSubmachineState)
{
	for (std::vector<std::shared_ptr<UML::StateMachines::State>>::iterator i = _submachineState.begin();
	  i != _submachineState.end();
	  i++)
		if (*i == oldSubmachineState)
		{
			_submachineState.erase(i);
			return;
		}
}

void UML::StateMachines::StateMachine::clearSubmachineState(void)
{
	_submachineState.clear();
}

std::shared_ptr<UML::StateMachines::Region> UML::StateMachines::StateMachine::LCA(const std::shared_ptr<UML::StateMachines::Vertex> & s1,
	  const std::shared_ptr<UML::StateMachines::Vertex> & s2)
{
	//
	// Behavior:
	//	result = (if ancestor(s1, s2) then 
	//	      s2.container
	//	  else
	//	  	if ancestor(s2, s1) then
	//	  	    s1.container 
	//	  	else 
	//	  	    LCA(s1.container.state, s2.container.state)
	//	  	endif
	//	  endif)
	//
	return std::shared_ptr<UML::StateMachines::Region>();
}

bool UML::StateMachines::StateMachine::ancestor(const std::shared_ptr<UML::StateMachines::Vertex> & s1,
	  const std::shared_ptr<UML::StateMachines::Vertex> & s2)
{
	//
	// Behavior:
	//	result = (if (s2 = s1) then 
	//	  	true 
	//	  else 
	//	  	if s1.container.stateMachine->notEmpty() then 
	//	  	    true
	//	  	else 
	//	  	    if s2.container.stateMachine->notEmpty() then 
	//	  	        false
	//	  	    else
	//	  	        ancestor(s1, s2.container.state)
	//	  	     endif
	//	  	 endif
	//	  endif  )
	//
	return 0;
}

bool UML::StateMachines::StateMachine::isConsistentWith(const std::shared_ptr<UML::Classification::RedefinableElement> & redefiningElement)
{
	//
	// Behavior:
	//	result = true
	//
	return 0;
}

bool UML::StateMachines::StateMachine::isRedefinitionContextValid(const std::shared_ptr<UML::Classification::RedefinableElement> & redefinedElement)
{
	//
	// Behavior:
	//	result = (redefinedElement.oclIsKindOf(StateMachine) and
	//	    let parentContext : BehavioredClassifier =
	//	      redefinedElement.oclAsType(StateMachine).context in
	//	    if context = null then
	//	      parentContext = null and self.allParents()→includes(redefinedElement)
	//	    else
	//	      parentContext <> null and context.allParents()->includes(parentContext)
	//	    endif)
	//
	return 0;
}

std::shared_ptr<UML::StateMachines::State> UML::StateMachines::StateMachine::LCAState(const std::shared_ptr<UML::StateMachines::Vertex> & v1,
	  const std::shared_ptr<UML::StateMachines::Vertex> & v2)
{
	//
	// Behavior:
	//	result = (if v2.oclIsTypeOf(State) and ancestor(v1, v2) then
	//	  	v2.oclAsType(State)
	//	  else if v1.oclIsTypeOf(State) and ancestor(v2, v1) then
	//	  	v1.oclAsType(State)
	//	  else if (v1.container.state->isEmpty() or v2.container.state->isEmpty()) then 
	//	  	null.oclAsType(State)
	//	  else LCAState(v1.container.state, v2.container.state)
	//	  endif endif endif)
	//
	return std::shared_ptr<UML::StateMachines::State>();
}
