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

#ifndef UML_STATEMACHINES_STATE
#define UML_STATEMACHINES_STATE

#include <Namespace.h>
#include <Vertex.h>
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
		class ConnectionPointReference;
		class Pseudostate;
		class Region;
		class StateMachine;
	}
	namespace CommonBehavior
	{
		class Trigger;
		class Behavior;
	}
	namespace CommonStructure
	{
		class Constraint;
	}
	namespace Classification
	{
		class RedefinableElement;
	}
}

namespace UML
{
namespace StateMachines
{

class State :
  public virtual UML::CommonStructure::Namespace,
  public virtual Vertex
{
protected:
	mutable std::vector<std::shared_ptr<UML::StateMachines::ConnectionPointReference>>	_connection;
	///
	/// @var connection
	/// @description
	/// Attribute connection has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///
	/// The entry and exit connection points used in conjunction with this (submachine) State, i.e., as targets and sources, respectively, in the Region with the submachine State. A connection point reference references the corresponding definition of a connection point Pseudostate in the StateMachine referenced by the submachine State.
	///

	mutable std::vector<std::shared_ptr<UML::StateMachines::Pseudostate>>	_connectionPoint;
	///
	/// @var connectionPoint
	/// @description
	/// Attribute connectionPoint has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///
	/// The entry and exit Pseudostates of a composite State. These can only be entry or exit Pseudostates, and they must have different names. They can only be defined for composite States.
	///

	mutable std::vector<std::shared_ptr<UML::CommonBehavior::Trigger>>	_deferrableTrigger;
	///
	/// @var deferrableTrigger
	/// @description
	/// Attribute deferrableTrigger has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// A list of Triggers that are candidates to be retained by the StateMachine if they trigger no Transitions out of the State (not consumed). A deferred Trigger is retained until the StateMachine reaches a State configuration where it is no longer deferred.
	///

	mutable std::shared_ptr<UML::CommonBehavior::Behavior>	_doActivity;
	///
	/// @var doActivity
	/// @description
	/// Attribute doActivity has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// An optional Behavior that is executed while being in the State. The execution starts when this State is entered, and ceases either by itself when done, or when the State is exited, whichever comes first.
	///

	mutable std::shared_ptr<UML::CommonBehavior::Behavior>	_entry;
	///
	/// @var entry
	/// @description
	/// Attribute entry has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// An optional Behavior that is executed whenever this State is entered regardless of the Transition taken to reach the State. If defined, entry Behaviors are always executed to completion prior to any internal Behavior or Transitions performed within the State.
	///

	mutable std::shared_ptr<UML::CommonBehavior::Behavior>	_exit;
	///
	/// @var exit
	/// @description
	/// Attribute exit has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// An optional Behavior that is executed whenever this State is exited regardless of which Transition was taken out of the State. If defined, exit Behaviors are always executed to completion only after all internal and transition Behaviors have completed execution.
	///

	bool	_isComposite;
	///
	/// @var isComposite
	/// @description
	/// Attribute isComposite has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///
	/// A state with isComposite=true is said to be a composite State. A composite State is a State that contains at least one Region.
	///

	bool	_isOrthogonal;
	///
	/// @var isOrthogonal
	/// @description
	/// Attribute isOrthogonal has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///
	/// A State with isOrthogonal=true is said to be an orthogonal composite State An orthogonal composite State contains two or more Regions.
	///

	bool	_isSimple;
	///
	/// @var isSimple
	/// @description
	/// Attribute isSimple has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///
	/// A State with isSimple=true is said to be a simple State A simple State does not have any Regions and it does not refer to any submachine StateMachine.
	///

	bool	_isSubmachineState;
	///
	/// @var isSubmachineState
	/// @description
	/// Attribute isSubmachineState has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///
	/// A State with isSubmachineState=true is said to be a submachine State Such a State refers to another StateMachine(submachine).
	///

	mutable std::vector<std::shared_ptr<UML::StateMachines::Region>>	_region;
	///
	/// @var region
	/// @description
	/// Attribute region has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///
	/// The Regions owned directly by the State.
	///

	mutable std::shared_ptr<UML::CommonStructure::Constraint>	_stateInvariant;
	///
	/// @var stateInvariant
	/// @description
	/// Attribute stateInvariant has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedRule
	///
	/// Specifies conditions that are always true when this State is the current State. In ProtocolStateMachines state invariants are additional conditions to the preconditions of the outgoing Transitions, and to the postcondition of the incoming Transitions.
	///

	mutable std::shared_ptr<UML::StateMachines::StateMachine>	_submachine;
	///
	/// @var submachine
	/// @description
	/// Attribute submachine has no special properties.
	///
	/// The StateMachine that is to be inserted in place of the (submachine) State.
	///

public:
	State(void);
	///
	/// @var connection
	/// @description
	/// Attribute connection has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///
	/// The entry and exit connection points used in conjunction with this (submachine) State, i.e., as targets and sources, respectively, in the Region with the submachine State. A connection point reference references the corresponding definition of a connection point Pseudostate in the StateMachine referenced by the submachine State.
	///
	virtual const std::vector<std::shared_ptr<UML::StateMachines::ConnectionPointReference>> & 	getConnection(void) const;

	virtual void	addConnection(std::shared_ptr<UML::StateMachines::ConnectionPointReference> newConnection);
	virtual void	removeConnection(std::shared_ptr<UML::StateMachines::ConnectionPointReference> oldConnection);
	virtual void	clearConnection(void);

	///
	/// @var connectionPoint
	/// @description
	/// Attribute connectionPoint has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///
	/// The entry and exit Pseudostates of a composite State. These can only be entry or exit Pseudostates, and they must have different names. They can only be defined for composite States.
	///
	virtual const std::vector<std::shared_ptr<UML::StateMachines::Pseudostate>> & 	getConnectionPoint(void) const;

	virtual void	addConnectionPoint(std::shared_ptr<UML::StateMachines::Pseudostate> newConnectionPoint);
	virtual void	removeConnectionPoint(std::shared_ptr<UML::StateMachines::Pseudostate> oldConnectionPoint);
	virtual void	clearConnectionPoint(void);

	///
	/// @var deferrableTrigger
	/// @description
	/// Attribute deferrableTrigger has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// A list of Triggers that are candidates to be retained by the StateMachine if they trigger no Transitions out of the State (not consumed). A deferred Trigger is retained until the StateMachine reaches a State configuration where it is no longer deferred.
	///
	virtual const std::vector<std::shared_ptr<UML::CommonBehavior::Trigger>> & 	getDeferrableTrigger(void) const;

	virtual void	addDeferrableTrigger(std::shared_ptr<UML::CommonBehavior::Trigger> newDeferrableTrigger);
	virtual void	removeDeferrableTrigger(std::shared_ptr<UML::CommonBehavior::Trigger> oldDeferrableTrigger);
	virtual void	clearDeferrableTrigger(void);

	///
	/// @var doActivity
	/// @description
	/// Attribute doActivity has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// An optional Behavior that is executed while being in the State. The execution starts when this State is entered, and ceases either by itself when done, or when the State is exited, whichever comes first.
	///
	virtual std::shared_ptr<UML::CommonBehavior::Behavior> 	getDoActivity(void) const;

	virtual void	setDoActivity(std::shared_ptr<UML::CommonBehavior::Behavior> newDoActivity);
	virtual void	clearDoActivity(void);

	///
	/// @var entry
	/// @description
	/// Attribute entry has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// An optional Behavior that is executed whenever this State is entered regardless of the Transition taken to reach the State. If defined, entry Behaviors are always executed to completion prior to any internal Behavior or Transitions performed within the State.
	///
	virtual std::shared_ptr<UML::CommonBehavior::Behavior> 	getEntry(void) const;

	virtual void	setEntry(std::shared_ptr<UML::CommonBehavior::Behavior> newEntry);
	virtual void	clearEntry(void);

	///
	/// @var exit
	/// @description
	/// Attribute exit has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// An optional Behavior that is executed whenever this State is exited regardless of which Transition was taken out of the State. If defined, exit Behaviors are always executed to completion only after all internal and transition Behaviors have completed execution.
	///
	virtual std::shared_ptr<UML::CommonBehavior::Behavior> 	getExit(void) const;

	virtual void	setExit(std::shared_ptr<UML::CommonBehavior::Behavior> newExit);
	virtual void	clearExit(void);

	///
	/// @var isComposite
	/// @description
	/// Attribute isComposite has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///
	/// A state with isComposite=true is said to be a composite State. A composite State is a State that contains at least one Region.
	///
	virtual bool 	getIsComposite(void) const;

protected:
	virtual void	setIsComposite(bool newIsComposite);
	virtual void	clearIsComposite(void);
public:
	///
	/// @var isOrthogonal
	/// @description
	/// Attribute isOrthogonal has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///
	/// A State with isOrthogonal=true is said to be an orthogonal composite State An orthogonal composite State contains two or more Regions.
	///
	virtual bool 	getIsOrthogonal(void) const;

protected:
	virtual void	setIsOrthogonal(bool newIsOrthogonal);
	virtual void	clearIsOrthogonal(void);
public:
	///
	/// @var isSimple
	/// @description
	/// Attribute isSimple has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///
	/// A State with isSimple=true is said to be a simple State A simple State does not have any Regions and it does not refer to any submachine StateMachine.
	///
	virtual bool 	getIsSimple(void) const;

protected:
	virtual void	setIsSimple(bool newIsSimple);
	virtual void	clearIsSimple(void);
public:
	///
	/// @var isSubmachineState
	/// @description
	/// Attribute isSubmachineState has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///
	/// A State with isSubmachineState=true is said to be a submachine State Such a State refers to another StateMachine(submachine).
	///
	virtual bool 	getIsSubmachineState(void) const;

protected:
	virtual void	setIsSubmachineState(bool newIsSubmachineState);
	virtual void	clearIsSubmachineState(void);
public:
	///
	/// @var region
	/// @description
	/// Attribute region has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///
	/// The Regions owned directly by the State.
	///
	virtual const std::vector<std::shared_ptr<UML::StateMachines::Region>> & 	getRegion(void) const;

	virtual void	addRegion(std::shared_ptr<UML::StateMachines::Region> newRegion);
	virtual void	removeRegion(std::shared_ptr<UML::StateMachines::Region> oldRegion);
	virtual void	clearRegion(void);

	///
	/// @var stateInvariant
	/// @description
	/// Attribute stateInvariant has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedRule
	///
	/// Specifies conditions that are always true when this State is the current State. In ProtocolStateMachines state invariants are additional conditions to the preconditions of the outgoing Transitions, and to the postcondition of the incoming Transitions.
	///
	virtual std::shared_ptr<UML::CommonStructure::Constraint> 	getStateInvariant(void) const;

	virtual void	setStateInvariant(std::shared_ptr<UML::CommonStructure::Constraint> newStateInvariant);
	virtual void	clearStateInvariant(void);

	///
	/// @var submachine
	/// @description
	/// Attribute submachine has no special properties.
	///
	/// The StateMachine that is to be inserted in place of the (submachine) State.
	///
	virtual std::shared_ptr<UML::StateMachines::StateMachine> 	getSubmachine(void) const;

	virtual void	setSubmachine(std::shared_ptr<UML::StateMachines::StateMachine> newSubmachine);
	virtual void	clearSubmachine(void);


	///
	/// @method containingStateMachine
	/// @return std::shared_ptr<UML::StateMachines::StateMachine>
	/// @description
	///
	/// The query containingStateMachine() returns the StateMachine that contains the State either directly or transitively.
	///
	virtual std::shared_ptr<UML::StateMachines::StateMachine>	containingStateMachine(void);

	///
	/// @method isComposite
	/// @return bool
	/// @description
	///
	/// A composite State is a State with at least one Region.
	///
	virtual bool	isComposite(void);

	///
	/// @method isConsistentWith
	/// @return bool
	/// @param redefiningElement : const std::shared_ptr<UML::Classification::RedefinableElement> &
	/// @description
	///
	/// The query isConsistentWith specifies that a non-final State can only be redefined by a non-final State (this is overridden by FinalState to allow a FinalState to be redefined by a FinalState) and, if the redefined State is a submachine State, then the redefining State must be a submachine state whose submachine is a redefinition of the submachine of the redefined State. Note that consistency requirements for the redefinition of Regions and connectionPoint Pseudostates within a composite State and connection ConnectionPoints of a submachine State are specified by the isConsistentWith and isRedefinitionContextValid operations for Region and Vertex (and its subclasses, Pseudostate and ConnectionPointReference).
	///
	virtual bool	isConsistentWith(const std::shared_ptr<UML::Classification::RedefinableElement> & redefiningElement);

	///
	/// @method isOrthogonal
	/// @return bool
	/// @description
	///
	/// An orthogonal State is a composite state with at least 2 regions.
	///
	virtual bool	isOrthogonal(void);

	///
	/// @method isSimple
	/// @return bool
	/// @description
	///
	/// A simple State is a State without any regions.
	///
	virtual bool	isSimple(void);

	///
	/// @method isSubmachineState
	/// @return bool
	/// @description
	///
	/// Only submachine State references another StateMachine.
	///
	virtual bool	isSubmachineState(void);
};

} // StateMachines
} // UML

#endif // UML_STATEMACHINES_STATE
