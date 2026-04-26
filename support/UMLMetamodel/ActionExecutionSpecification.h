///
/// @header UML::Interactions::ActionExecutionSpecification
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class ActionExecutionSpecification
///
/// @description
///
/// An ActionExecutionSpecification is a kind of ExecutionSpecification representing the execution of an Action.
///
/// Rule:  action_referenced
/// Description:
///	The Action referenced by the ActionExecutionSpecification must be owned by the Interaction owning that ActionExecutionSpecification.
/// Body:
///	(enclosingInteraction->notEmpty() or enclosingOperand.combinedFragment->notEmpty()) and
///	let parentInteraction : Set(Interaction) = enclosingInteraction.oclAsType(Interaction)->asSet()->union(
///	enclosingOperand.combinedFragment->closure(enclosingOperand.combinedFragment)->
///	collect(enclosingInteraction).oclAsType(Interaction)->asSet()) in
///	(parentInteraction->size() = 1) and self.action.interaction->asSet() = parentInteraction
///

#ifndef UML_INTERACTIONS_ACTIONEXECUTIONSPECIFICATION
#define UML_INTERACTIONS_ACTIONEXECUTIONSPECIFICATION

#include <ExecutionSpecification.h>
#include <InteractionsEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace Actions
	{
		class Action;
	}
}

namespace UML
{
namespace Interactions
{

class ActionExecutionSpecification :
  public virtual ExecutionSpecification
{
protected:
	mutable std::shared_ptr<UML::Actions::Action>	_action;
	///
	/// @var action
	/// @description
	/// Attribute action has no special properties.
	///
	/// Action whose execution is occurring.
	///

public:
	ActionExecutionSpecification(void);
	///
	/// @var action
	/// @description
	/// Attribute action has no special properties.
	///
	/// Action whose execution is occurring.
	///
	virtual std::shared_ptr<UML::Actions::Action> 	getAction(void) const;

	virtual void	setAction(std::shared_ptr<UML::Actions::Action> newAction);
	virtual void	clearAction(void);

};

} // Interactions
} // UML

#endif // UML_INTERACTIONS_ACTIONEXECUTIONSPECIFICATION