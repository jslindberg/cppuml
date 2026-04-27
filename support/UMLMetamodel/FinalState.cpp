///
/// @header UML::StateMachines::FinalState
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
/// @class FinalState
///
/// @description
///
/// A special kind of State, which, when entered, signifies that the enclosing Region has completed. If the enclosing Region is directly contained in a StateMachine and all other Regions in that StateMachine also are completed, then it means that the entire StateMachine behavior is completed.
///
/// Rule:  no_exit_behavior
/// Description:
///	A FinalState has no exit Behavior.
/// Body:
///	exit->isEmpty()
///
/// Rule:  no_outgoing_transitions
/// Description:
///	A FinalState cannot have any outgoing Transitions.
/// Body:
///	outgoing->size() = 0
///
/// Rule:  no_regions
/// Description:
///	A FinalState cannot have Regions.
/// Body:
///	region->size() = 0
///
/// Rule:  cannot_reference_submachine
/// Description:
///	A FinalState cannot reference a submachine.
/// Body:
///	submachine->isEmpty()
///
/// Rule:  no_entry_behavior
/// Description:
///	A FinalState has no entry Behavior.
/// Body:
///	entry->isEmpty()
///
/// Rule:  no_state_behavior
/// Description:
///	A FinalState has no state (doActivity) Behavior.
/// Body:
///	doActivity->isEmpty()
///

#include <FinalState.h>

#include <RedefinableElement.h>

UML::StateMachines::FinalState::FinalState(void)
{
}

bool UML::StateMachines::FinalState::isConsistentWith(const std::shared_ptr<UML::Classification::RedefinableElement> & redefiningElement)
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
	//	result = redefiningElement.oclIsKindOf(FinalState)
	//
	return 0;
}
