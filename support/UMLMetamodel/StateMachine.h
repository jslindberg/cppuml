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

#ifndef UML_STATEMACHINES_STATEMACHINE
#define UML_STATEMACHINES_STATEMACHINE

#include <Behavior.h>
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
		class Pseudostate;
		class StateMachine;
		class Region;
		class State;
		class Vertex;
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

class StateMachine :
  public virtual UML::CommonBehavior::Behavior
{
protected:
	mutable std::vector<std::shared_ptr<UML::StateMachines::Pseudostate>>	_connectionPoint;
	///
	/// @var connectionPoint
	/// @description
	/// Attribute connectionPoint has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///
	/// The connection points defined for this StateMachine. They represent the interface of the StateMachine when used as part of submachine State
	///

	mutable std::vector<std::shared_ptr<UML::StateMachines::StateMachine>>	_extendedStateMachine;
	///
	/// @var extendedStateMachine
	/// @description
	/// Attribute extendedStateMachine has the following properties:
	///   Redefines attribute UML::CommonBehavior::Behavior::_redefinedBehavior
	///
	/// The StateMachines of which this is an extension.
	///

	mutable std::vector<std::shared_ptr<UML::StateMachines::Region>>	_region;
	///
	/// @var region
	/// @description
	/// Attribute region has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///
	/// The Regions owned directly by the StateMachine.
	///

	mutable std::vector<std::shared_ptr<UML::StateMachines::State>>	_submachineState;
	///
	/// @var submachineState
	/// @description
	/// Attribute submachineState has no special properties.
	///
	/// References the submachine(s) in case of a submachine State. Multiple machines are referenced in case of a concurrent State.
	///

public:
	StateMachine(void);
	///
	/// @var connectionPoint
	/// @description
	/// Attribute connectionPoint has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///
	/// The connection points defined for this StateMachine. They represent the interface of the StateMachine when used as part of submachine State
	///
	virtual const std::vector<std::shared_ptr<UML::StateMachines::Pseudostate>> & 	getConnectionPoint(void) const;

	virtual void	addConnectionPoint(std::shared_ptr<UML::StateMachines::Pseudostate> newConnectionPoint);
	virtual void	removeConnectionPoint(std::shared_ptr<UML::StateMachines::Pseudostate> oldConnectionPoint);
	virtual void	clearConnectionPoint(void);

	///
	/// @var extendedStateMachine
	/// @description
	/// Attribute extendedStateMachine has the following properties:
	///   Redefines attribute UML::CommonBehavior::Behavior::_redefinedBehavior
	///
	/// The StateMachines of which this is an extension.
	///
	virtual const std::vector<std::shared_ptr<UML::StateMachines::StateMachine>> & 	getExtendedStateMachine(void) const;

	virtual void	addExtendedStateMachine(std::shared_ptr<UML::StateMachines::StateMachine> newExtendedStateMachine);
	virtual void	removeExtendedStateMachine(std::shared_ptr<UML::StateMachines::StateMachine> oldExtendedStateMachine);
	virtual void	clearExtendedStateMachine(void);

	///
	/// @var region
	/// @description
	/// Attribute region has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///
	/// The Regions owned directly by the StateMachine.
	///
	virtual const std::vector<std::shared_ptr<UML::StateMachines::Region>> & 	getRegion(void) const;

	virtual void	addRegion(std::shared_ptr<UML::StateMachines::Region> newRegion);
	virtual void	removeRegion(std::shared_ptr<UML::StateMachines::Region> oldRegion);
	virtual void	clearRegion(void);

	///
	/// @var submachineState
	/// @description
	/// Attribute submachineState has no special properties.
	///
	/// References the submachine(s) in case of a submachine State. Multiple machines are referenced in case of a concurrent State.
	///
	virtual const std::vector<std::shared_ptr<UML::StateMachines::State>> & 	getSubmachineState(void) const;

	virtual void	addSubmachineState(std::shared_ptr<UML::StateMachines::State> newSubmachineState);
	virtual void	removeSubmachineState(std::shared_ptr<UML::StateMachines::State> oldSubmachineState);
	virtual void	clearSubmachineState(void);


	///
	/// @method LCA
	/// @return std::shared_ptr<UML::StateMachines::Region>
	/// @param s1 : const std::shared_ptr<UML::StateMachines::Vertex> &
	/// @param s2 : const std::shared_ptr<UML::StateMachines::Vertex> &
	/// @description
	///
	/// The operation LCA(s1,s2) returns the Region that is the least common ancestor of Vertices s1 and s2, based on the StateMachine containment hierarchy.
	///
	virtual std::shared_ptr<UML::StateMachines::Region>	LCA(const std::shared_ptr<UML::StateMachines::Vertex> & s1,
	  const std::shared_ptr<UML::StateMachines::Vertex> & s2);

	///
	/// @method ancestor
	/// @return bool
	/// @param s1 : const std::shared_ptr<UML::StateMachines::Vertex> &
	/// @param s2 : const std::shared_ptr<UML::StateMachines::Vertex> &
	/// @description
	///
	/// The query ancestor(s1, s2) checks whether Vertex s2 is an ancestor of Vertex s1.
	///
	virtual bool	ancestor(const std::shared_ptr<UML::StateMachines::Vertex> & s1,
	  const std::shared_ptr<UML::StateMachines::Vertex> & s2);

	///
	/// @method isConsistentWith
	/// @return bool
	/// @param redefiningElement : const std::shared_ptr<UML::Classification::RedefinableElement> &
	/// @description
	///
	/// The query isConsistentWith specifies that a StateMachine can be redefined by any other StateMachine for which the redefinition context is valid (see the isRedefinitionContextValid operation). Note that consistency requirements for the redefinition of Regions and connectionPoint Pseudostates owned by a StateMachine are specified by the isConsistentWith and isRedefinitionContextValid operations for Region and Vertex (and its subclass Pseudostate).
	///
	virtual bool	isConsistentWith(const std::shared_ptr<UML::Classification::RedefinableElement> & redefiningElement);

	///
	/// @method isRedefinitionContextValid
	/// @return bool
	/// @param redefinedElement : const std::shared_ptr<UML::Classification::RedefinableElement> &
	/// @description
	///
	/// The query isRedefinitionContextValid specifies whether the redefinition context of a StateMachine is properly related to the redefinition contexts of a StateMachine it redefines. The requirement is that the context BehavioredClassifier of a redefining StateMachine must specialize the context Classifier of the redefined StateMachine. If the redefining StateMachine does not have a context BehavioredClassifier, then then the redefining StateMachine also must not have a context BehavioredClassifier but must, instead, specialize the redefining StateMachine.
	///
	virtual bool	isRedefinitionContextValid(const std::shared_ptr<UML::Classification::RedefinableElement> & redefinedElement);

	///
	/// @method LCAState
	/// @return std::shared_ptr<UML::StateMachines::State>
	/// @param v1 : const std::shared_ptr<UML::StateMachines::Vertex> &
	/// @param v2 : const std::shared_ptr<UML::StateMachines::Vertex> &
	/// @description
	///
	/// This utility funciton is like the LCA, except that it returns the nearest composite State that contains both input Vertices.
	///
	virtual std::shared_ptr<UML::StateMachines::State>	LCAState(const std::shared_ptr<UML::StateMachines::Vertex> & v1,
	  const std::shared_ptr<UML::StateMachines::Vertex> & v2);
};

} // StateMachines
} // UML

#endif // UML_STATEMACHINES_STATEMACHINE
