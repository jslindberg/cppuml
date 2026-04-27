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

#ifndef UML_STATEMACHINES_TRANSITION
#define UML_STATEMACHINES_TRANSITION

#include <Namespace.h>
#include <RedefinableElement.h>
#include <StateMachinesEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace StateMachines
	{
		class Region;
		class Transition;
		class Vertex;
		class StateMachine;
	}
	namespace CommonBehavior
	{
		class Behavior;
		class Trigger;
	}
	namespace CommonStructure
	{
		class Constraint;
	}
	namespace Classification
	{
		class Classifier;
		class RedefinableElement;
	}
}

namespace UML
{
namespace StateMachines
{

class Transition :
  public virtual UML::CommonStructure::Namespace,
  public virtual UML::Classification::RedefinableElement
{
protected:
	mutable std::shared_ptr<UML::StateMachines::Region>	_container;
	///
	/// @var container
	/// @description
	/// Attribute container has the following properties:
	///   Subsets attribute UML::CommonStructure::NamedElement::namespace
	///
	/// Designates the Region that owns this Transition.
	///

	mutable std::shared_ptr<UML::CommonBehavior::Behavior>	_effect;
	///
	/// @var effect
	/// @description
	/// Attribute effect has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// Specifies an optional behavior to be performed when the Transition fires.
	///

	mutable std::shared_ptr<UML::CommonStructure::Constraint>	_guard;
	///
	/// @var guard
	/// @description
	/// Attribute guard has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedRule
	///
	/// A guard is a Constraint that provides a fine-grained control over the firing of the Transition. The guard is evaluated when an Event occurrence is dispatched by the StateMachine. If the guard is true at that time, the Transition may be enabled, otherwise, it is disabled. Guards should be pure expressions without side effects. Guard expressions with side effects are ill formed.
	///

	TransitionKind	_kind;
	///
	/// @var kind
	/// @description
	/// Attribute kind has no special properties.
	///
	/// Indicates the precise type of the Transition.
	///

	mutable std::shared_ptr<UML::StateMachines::Transition>	_redefinedTransition;
	///
	/// @var redefinedTransition
	/// @description
	/// Attribute redefinedTransition has the following properties:
	///   Subsets attribute UML::Classification::RedefinableElement::redefinedElement
	///
	/// The Transition that is redefined by this Transition.
	///

	mutable std::shared_ptr<UML::Classification::Classifier>	_redefinitionContext;
	///
	/// @var redefinitionContext
	/// @description
	/// Attribute redefinitionContext has the following properties:
	///   Redefines attribute UML::Classification::RedefinableElement::_redefinitionContext
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///
	/// References the Classifier in which context this element may be redefined.
	///

	mutable std::shared_ptr<UML::StateMachines::Vertex>	_source;
	///
	/// @var source
	/// @description
	/// Attribute source has no special properties.
	///
	/// Designates the originating Vertex (State or Pseudostate) of the Transition.
	///

	mutable std::shared_ptr<UML::StateMachines::Vertex>	_target;
	///
	/// @var target
	/// @description
	/// Attribute target has no special properties.
	///
	/// Designates the target Vertex that is reached when the Transition is taken.
	///

	mutable std::vector<std::shared_ptr<UML::CommonBehavior::Trigger>>	_trigger;
	///
	/// @var trigger
	/// @description
	/// Attribute trigger has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// Specifies the Triggers that may fire the transition.
	///

public:
	Transition(void);
	///
	/// @var container
	/// @description
	/// Attribute container has the following properties:
	///   Subsets attribute UML::CommonStructure::NamedElement::namespace
	///
	/// Designates the Region that owns this Transition.
	///
	virtual std::shared_ptr<UML::StateMachines::Region> 	getContainer(void) const;

	virtual void	setContainer(std::shared_ptr<UML::StateMachines::Region> newContainer);
	virtual void	clearContainer(void);

	///
	/// @var effect
	/// @description
	/// Attribute effect has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// Specifies an optional behavior to be performed when the Transition fires.
	///
	virtual std::shared_ptr<UML::CommonBehavior::Behavior> 	getEffect(void) const;

	virtual void	setEffect(std::shared_ptr<UML::CommonBehavior::Behavior> newEffect);
	virtual void	clearEffect(void);

	///
	/// @var guard
	/// @description
	/// Attribute guard has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedRule
	///
	/// A guard is a Constraint that provides a fine-grained control over the firing of the Transition. The guard is evaluated when an Event occurrence is dispatched by the StateMachine. If the guard is true at that time, the Transition may be enabled, otherwise, it is disabled. Guards should be pure expressions without side effects. Guard expressions with side effects are ill formed.
	///
	virtual std::shared_ptr<UML::CommonStructure::Constraint> 	getGuard(void) const;

	virtual void	setGuard(std::shared_ptr<UML::CommonStructure::Constraint> newGuard);
	virtual void	clearGuard(void);

	///
	/// @var kind
	/// @description
	/// Attribute kind has no special properties.
	///
	/// Indicates the precise type of the Transition.
	///
	virtual TransitionKind 	getKind(void) const;

	virtual void	setKind(TransitionKind newKind);

	///
	/// @var redefinedTransition
	/// @description
	/// Attribute redefinedTransition has the following properties:
	///   Subsets attribute UML::Classification::RedefinableElement::redefinedElement
	///
	/// The Transition that is redefined by this Transition.
	///
	virtual std::shared_ptr<UML::StateMachines::Transition> 	getRedefinedTransition(void) const;

	virtual void	setRedefinedTransition(std::shared_ptr<UML::StateMachines::Transition> newRedefinedTransition);
	virtual void	clearRedefinedTransition(void);

	///
	/// @var redefinitionContext
	/// @description
	/// Attribute redefinitionContext has the following properties:
	///   Redefines attribute UML::Classification::RedefinableElement::_redefinitionContext
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///
	/// References the Classifier in which context this element may be redefined.
	///
	virtual std::shared_ptr<UML::Classification::Classifier> 	getRedefinitionContextRedefined(void) const;

protected:
	virtual void	setRedefinitionContextRedefined(std::shared_ptr<UML::Classification::Classifier> newRedefinitionContext);
	virtual void	clearRedefinitionContextRedefined(void);
public:
	///
	/// @var source
	/// @description
	/// Attribute source has no special properties.
	///
	/// Designates the originating Vertex (State or Pseudostate) of the Transition.
	///
	virtual std::shared_ptr<UML::StateMachines::Vertex> 	getSource(void) const;

	virtual void	setSource(std::shared_ptr<UML::StateMachines::Vertex> newSource);
	virtual void	clearSource(void);

	///
	/// @var target
	/// @description
	/// Attribute target has no special properties.
	///
	/// Designates the target Vertex that is reached when the Transition is taken.
	///
	virtual std::shared_ptr<UML::StateMachines::Vertex> 	getTarget(void) const;

	virtual void	setTarget(std::shared_ptr<UML::StateMachines::Vertex> newTarget);
	virtual void	clearTarget(void);

	///
	/// @var trigger
	/// @description
	/// Attribute trigger has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// Specifies the Triggers that may fire the transition.
	///
	virtual const std::vector<std::shared_ptr<UML::CommonBehavior::Trigger>> & 	getTrigger(void) const;

	virtual void	addTrigger(std::shared_ptr<UML::CommonBehavior::Trigger> newTrigger);
	virtual void	removeTrigger(std::shared_ptr<UML::CommonBehavior::Trigger> oldTrigger);
	virtual void	clearTrigger(void);


	///
	/// @method containingStateMachine
	/// @return std::shared_ptr<UML::StateMachines::StateMachine>
	/// @description
	///
	/// The query containingStateMachine() returns the StateMachine that contains the Transition either directly or transitively.
	///
	virtual std::shared_ptr<UML::StateMachines::StateMachine>	containingStateMachine(void);

	///
	/// @method isConsistentWith
	/// @return bool
	/// @param redefiningElement : const std::shared_ptr<UML::Classification::RedefinableElement> &
	/// @description
	///
	/// The query isConsistentWith specifies that a redefining Transition is consistent with a redefined Transition provided that the source Vertex of the redefining Transition redefines the source Vertex of the redefined Transition.
	///
	virtual bool	isConsistentWith(const std::shared_ptr<UML::Classification::RedefinableElement> & redefiningElement);

	///
	/// @method redefinitionContext
	/// @return std::shared_ptr<UML::Classification::Classifier>
	/// @description
	///
	/// The redefinition context of a Transition is the nearest containing StateMachine.
	///
	virtual std::shared_ptr<UML::Classification::Classifier>	redefinitionContext(void);
};

} // StateMachines
} // UML

#endif // UML_STATEMACHINES_TRANSITION
