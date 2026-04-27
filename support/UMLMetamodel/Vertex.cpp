///
/// @header UML::StateMachines::Vertex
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
/// @class Vertex
///
/// @description
///
/// A Vertex is an abstraction of a node in a StateMachine graph. It can be the source or destination of any number of Transitions.
///

#include <Vertex.h>

#include <Region.h>
#include <Transition.h>
#include <Vertex.h>
#include <StateMachine.h>
#include <State.h>
#include <Classifier.h>
#include <RedefinableElement.h>

UML::StateMachines::Vertex::Vertex(void)
{
}

std::shared_ptr<UML::StateMachines::Region> UML::StateMachines::Vertex::getContainer(void) const
{
	return _container;
}

void UML::StateMachines::Vertex::setContainer(std::shared_ptr<UML::StateMachines::Region> newContainer)
{
	_container	= newContainer;

	setNamespaceKW(newContainer);
}

void UML::StateMachines::Vertex::clearContainer(void)
{
	clearNamespaceKW();

	_container.reset();
}

const std::vector<std::shared_ptr<UML::StateMachines::Transition>> & UML::StateMachines::Vertex::getIncoming(void) const
{
	return _incoming;
}

void UML::StateMachines::Vertex::addIncoming(std::shared_ptr<UML::StateMachines::Transition> newIncoming)
{
	for (std::vector<std::shared_ptr<UML::StateMachines::Transition>>::iterator i = _incoming.begin();
	  i != _incoming.end();
	  i++)
		if (*i == newIncoming)
			return;

	_incoming.push_back(newIncoming);
}

void UML::StateMachines::Vertex::removeIncoming(std::shared_ptr<UML::StateMachines::Transition> oldIncoming)
{
	for (std::vector<std::shared_ptr<UML::StateMachines::Transition>>::iterator i = _incoming.begin();
	  i != _incoming.end();
	  i++)
		if (*i == oldIncoming)
		{
			_incoming.erase(i);
			return;
		}
}

void UML::StateMachines::Vertex::clearIncoming(void)
{
	_incoming.clear();
}

const std::vector<std::shared_ptr<UML::StateMachines::Transition>> & UML::StateMachines::Vertex::getOutgoing(void) const
{
	return _outgoing;
}

void UML::StateMachines::Vertex::addOutgoing(std::shared_ptr<UML::StateMachines::Transition> newOutgoing)
{
	for (std::vector<std::shared_ptr<UML::StateMachines::Transition>>::iterator i = _outgoing.begin();
	  i != _outgoing.end();
	  i++)
		if (*i == newOutgoing)
			return;

	_outgoing.push_back(newOutgoing);
}

void UML::StateMachines::Vertex::removeOutgoing(std::shared_ptr<UML::StateMachines::Transition> oldOutgoing)
{
	for (std::vector<std::shared_ptr<UML::StateMachines::Transition>>::iterator i = _outgoing.begin();
	  i != _outgoing.end();
	  i++)
		if (*i == oldOutgoing)
		{
			_outgoing.erase(i);
			return;
		}
}

void UML::StateMachines::Vertex::clearOutgoing(void)
{
	_outgoing.clear();
}

std::shared_ptr<UML::Classification::Classifier> UML::StateMachines::Vertex::getRedefinitionContextRedefined(void) const
{
	return std::dynamic_pointer_cast<UML::Classification::Classifier>(getRedefinitionContext().empty() ?
	  nullptr : getRedefinitionContext()[0]);
}

void UML::StateMachines::Vertex::setRedefinitionContextRedefined(std::shared_ptr<UML::Classification::Classifier> newRedefinitionContext)
{
	UML::Classification::RedefinableElement::clearRedefinitionContext();
	UML::Classification::RedefinableElement::addRedefinitionContext(newRedefinitionContext);
}

void UML::StateMachines::Vertex::clearRedefinitionContextRedefined(void)
{
	UML::Classification::RedefinableElement::clearRedefinitionContext();
}

std::shared_ptr<UML::StateMachines::Vertex> UML::StateMachines::Vertex::getRedefinedVertex(void) const
{
	return _redefinedVertex;
}

void UML::StateMachines::Vertex::setRedefinedVertex(std::shared_ptr<UML::StateMachines::Vertex> newRedefinedVertex)
{
	_redefinedVertex	= newRedefinedVertex;

	addRedefinedElement(newRedefinedVertex);
}

void UML::StateMachines::Vertex::clearRedefinedVertex(void)
{
	removeRedefinedElement(_redefinedVertex);

	_redefinedVertex.reset();
}

std::shared_ptr<UML::StateMachines::StateMachine> UML::StateMachines::Vertex::containingStateMachine(void)
{
	//
	// Behavior:
	//	result = (if container <> null
	//	  then
	//	  -- the container is a region
	//	     container.containingStateMachine()
	//	  else 
	//	     if (self.oclIsKindOf(Pseudostate)) and ((self.oclAsType(Pseudostate).kind = PseudostateKind::entryPoint) or (self.oclAsType(Pseudostate).kind = PseudostateKind::exitPoint)) then
	//	        self.oclAsType(Pseudostate).stateMachine
	//	     else 
	//	        if (self.oclIsKindOf(ConnectionPointReference)) then
	//	            self.oclAsType(ConnectionPointReference).state.containingStateMachine() -- no other valid cases possible
	//	        else 
	//	            null
	//	        endif
	//	     endif
	//	  endif
	//	  )
	//
	return std::shared_ptr<UML::StateMachines::StateMachine>();
}

std::vector<std::shared_ptr<UML::StateMachines::Transition>> UML::StateMachines::Vertex::incoming(void)
{
	//
	// Behavior:
	//	result = (Transition.allInstances()->select(target=self))
	//
	return std::vector<std::shared_ptr<UML::StateMachines::Transition>>();
}

std::vector<std::shared_ptr<UML::StateMachines::Transition>> UML::StateMachines::Vertex::outgoing(void)
{
	//
	// Behavior:
	//	result = (Transition.allInstances()->select(source=self))
	//
	return std::vector<std::shared_ptr<UML::StateMachines::Transition>>();
}

bool UML::StateMachines::Vertex::isContainedInState(const std::shared_ptr<UML::StateMachines::State> & s)
{
	//
	// Behavior:
	//	result = (if not s.isComposite() or container->isEmpty() then
	//	  	false
	//	  else
	//	  	if container.state = s then 
	//	  		true
	//	  	else
	//	  		container.state.isContainedInState(s)
	//	  	endif
	//	  endif)
	//
	return 0;
}

bool UML::StateMachines::Vertex::isContainedInRegion(const std::shared_ptr<UML::StateMachines::Region> & r)
{
	//
	// Behavior:
	//	result = (if (container = r) then
	//	  	true
	//	  else
	//	  	if (r.state->isEmpty()) then
	//	  		false
	//	  	else
	//	  		container.state.isContainedInRegion(r)
	//	  	endif
	//	  endif)
	//
	return 0;
}

std::shared_ptr<UML::Classification::Classifier> UML::StateMachines::Vertex::redefinitionContext(void)
{
	//
	// Behavior:
	//	result = containingStateMachine()
	//
	return std::shared_ptr<UML::Classification::Classifier>();
}

bool UML::StateMachines::Vertex::isConsistentWith(const std::shared_ptr<UML::Classification::RedefinableElement> & redefiningElement)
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
	//	result = (redefinedElement.oclIsKindOf(Vertex) and
	//	    owner.oclAsType(RedefinableElement).redefinedElement->includes(redefinedElement.owner))
	//
	return 0;
}
