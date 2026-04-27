///
/// @header UML::StateMachines::ConnectionPointReference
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
/// @class ConnectionPointReference
///
/// @description
///
/// A ConnectionPointReference represents a usage (as part of a submachine State) of an entry/exit point Pseudostate defined in the StateMachine referenced by the submachine State.
///
/// Rule:  exit_pseudostates
/// Description:
///	The exit Pseudostates must be Pseudostates with kind exitPoint.
/// Body:
///	exit->forAll(kind = PseudostateKind::exitPoint)
///
/// Rule:  entry_pseudostates
/// Description:
///	The entry Pseudostates must be Pseudostates with kind entryPoint.
/// Body:
///	entry->forAll(kind = PseudostateKind::entryPoint)
///

#include <ConnectionPointReference.h>

#include <Pseudostate.h>
#include <State.h>
#include <RedefinableElement.h>

UML::StateMachines::ConnectionPointReference::ConnectionPointReference(void)
{
}

const std::vector<std::shared_ptr<UML::StateMachines::Pseudostate>> & UML::StateMachines::ConnectionPointReference::getEntry(void) const
{
	return _entry;
}

void UML::StateMachines::ConnectionPointReference::addEntry(std::shared_ptr<UML::StateMachines::Pseudostate> newEntry)
{
	for (std::vector<std::shared_ptr<UML::StateMachines::Pseudostate>>::iterator i = _entry.begin();
	  i != _entry.end();
	  i++)
		if (*i == newEntry)
			return;

	_entry.push_back(newEntry);
}

void UML::StateMachines::ConnectionPointReference::removeEntry(std::shared_ptr<UML::StateMachines::Pseudostate> oldEntry)
{
	for (std::vector<std::shared_ptr<UML::StateMachines::Pseudostate>>::iterator i = _entry.begin();
	  i != _entry.end();
	  i++)
		if (*i == oldEntry)
		{
			_entry.erase(i);
			return;
		}
}

void UML::StateMachines::ConnectionPointReference::clearEntry(void)
{
	_entry.clear();
}

const std::vector<std::shared_ptr<UML::StateMachines::Pseudostate>> & UML::StateMachines::ConnectionPointReference::getExit(void) const
{
	return _exit;
}

void UML::StateMachines::ConnectionPointReference::addExit(std::shared_ptr<UML::StateMachines::Pseudostate> newExit)
{
	for (std::vector<std::shared_ptr<UML::StateMachines::Pseudostate>>::iterator i = _exit.begin();
	  i != _exit.end();
	  i++)
		if (*i == newExit)
			return;

	_exit.push_back(newExit);
}

void UML::StateMachines::ConnectionPointReference::removeExit(std::shared_ptr<UML::StateMachines::Pseudostate> oldExit)
{
	for (std::vector<std::shared_ptr<UML::StateMachines::Pseudostate>>::iterator i = _exit.begin();
	  i != _exit.end();
	  i++)
		if (*i == oldExit)
		{
			_exit.erase(i);
			return;
		}
}

void UML::StateMachines::ConnectionPointReference::clearExit(void)
{
	_exit.clear();
}

std::shared_ptr<UML::StateMachines::State> UML::StateMachines::ConnectionPointReference::getState(void) const
{
	return _state;
}

void UML::StateMachines::ConnectionPointReference::setState(std::shared_ptr<UML::StateMachines::State> newState)
{
	_state	= newState;

	setNamespaceKW(newState);
}

void UML::StateMachines::ConnectionPointReference::clearState(void)
{
	clearNamespaceKW();

	_state.reset();
}

bool UML::StateMachines::ConnectionPointReference::isConsistentWith(const std::shared_ptr<UML::Classification::RedefinableElement> & redefiningElement)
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
	//	result = redefiningElement.oclIsKindOf(ConnectionPointReference)
	//
	return 0;
}
