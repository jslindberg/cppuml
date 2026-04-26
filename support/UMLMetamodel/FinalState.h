///
/// @header UML::StateMachines::FinalState
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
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

#ifndef UML_STATEMACHINES_FINALSTATE
#define UML_STATEMACHINES_FINALSTATE

#include <State.h>
#include <StateMachinesEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace Classification
	{
		class RedefinableElement;
	}
}

namespace UML
{
namespace StateMachines
{

class FinalState :
  public virtual State
{
protected:
public:
	FinalState(void);

	///
	/// @method isConsistentWith
	/// @return bool
	/// @param redefiningElement : const std::shared_ptr<UML::Classification::RedefinableElement> &
	/// @description
	///
	/// The query isConsistentWith() specifies a FinalState can only be redefined by a FinalState.
	///
	virtual bool	isConsistentWith(const std::shared_ptr<UML::Classification::RedefinableElement> & redefiningElement);
};

} // StateMachines
} // UML

#endif // UML_STATEMACHINES_FINALSTATE