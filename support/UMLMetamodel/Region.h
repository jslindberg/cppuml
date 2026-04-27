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

#ifndef UML_STATEMACHINES_REGION
#define UML_STATEMACHINES_REGION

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
		class State;
		class StateMachine;
		class Vertex;
		class Transition;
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

class Region :
  public virtual UML::CommonStructure::Namespace,
  public virtual UML::Classification::RedefinableElement
{
protected:
	mutable std::shared_ptr<UML::StateMachines::Region>	_extendedRegion;
	///
	/// @var extendedRegion
	/// @description
	/// Attribute extendedRegion has the following properties:
	///   Subsets attribute UML::Classification::RedefinableElement::redefinedElement
	///
	/// The region of which this region is an extension.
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

	mutable std::shared_ptr<UML::StateMachines::State>	_state;
	///
	/// @var state
	/// @description
	/// Attribute state has the following properties:
	///   Subsets attribute UML::CommonStructure::NamedElement::namespace
	///
	/// The State that owns the Region. If a Region is owned by a State, then it cannot also be owned by a StateMachine.
	///

	mutable std::shared_ptr<UML::StateMachines::StateMachine>	_stateMachine;
	///
	/// @var stateMachine
	/// @description
	/// Attribute stateMachine has the following properties:
	///   Subsets attribute UML::CommonStructure::NamedElement::namespace
	///
	/// The StateMachine that owns the Region. If a Region is owned by a StateMachine, then it cannot also be owned by a State.
	///

	mutable std::vector<std::shared_ptr<UML::StateMachines::Vertex>>	_subvertex;
	///
	/// @var subvertex
	/// @description
	/// Attribute subvertex has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///
	/// The set of Vertices that are owned by this Region.
	///

	mutable std::vector<std::shared_ptr<UML::StateMachines::Transition>>	_transition;
	///
	/// @var transition
	/// @description
	/// Attribute transition has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///
	/// The set of Transitions owned by the Region.
	///

public:
	Region(void);
	///
	/// @var extendedRegion
	/// @description
	/// Attribute extendedRegion has the following properties:
	///   Subsets attribute UML::Classification::RedefinableElement::redefinedElement
	///
	/// The region of which this region is an extension.
	///
	virtual std::shared_ptr<UML::StateMachines::Region> 	getExtendedRegion(void) const;

	virtual void	setExtendedRegion(std::shared_ptr<UML::StateMachines::Region> newExtendedRegion);
	virtual void	clearExtendedRegion(void);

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
	/// @var state
	/// @description
	/// Attribute state has the following properties:
	///   Subsets attribute UML::CommonStructure::NamedElement::namespace
	///
	/// The State that owns the Region. If a Region is owned by a State, then it cannot also be owned by a StateMachine.
	///
	virtual std::shared_ptr<UML::StateMachines::State> 	getState(void) const;

	virtual void	setState(std::shared_ptr<UML::StateMachines::State> newState);
	virtual void	clearState(void);

	///
	/// @var stateMachine
	/// @description
	/// Attribute stateMachine has the following properties:
	///   Subsets attribute UML::CommonStructure::NamedElement::namespace
	///
	/// The StateMachine that owns the Region. If a Region is owned by a StateMachine, then it cannot also be owned by a State.
	///
	virtual std::shared_ptr<UML::StateMachines::StateMachine> 	getStateMachine(void) const;

	virtual void	setStateMachine(std::shared_ptr<UML::StateMachines::StateMachine> newStateMachine);
	virtual void	clearStateMachine(void);

	///
	/// @var subvertex
	/// @description
	/// Attribute subvertex has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///
	/// The set of Vertices that are owned by this Region.
	///
	virtual const std::vector<std::shared_ptr<UML::StateMachines::Vertex>> & 	getSubvertex(void) const;

	virtual void	addSubvertex(std::shared_ptr<UML::StateMachines::Vertex> newSubvertex);
	virtual void	removeSubvertex(std::shared_ptr<UML::StateMachines::Vertex> oldSubvertex);
	virtual void	clearSubvertex(void);

	///
	/// @var transition
	/// @description
	/// Attribute transition has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///
	/// The set of Transitions owned by the Region.
	///
	virtual const std::vector<std::shared_ptr<UML::StateMachines::Transition>> & 	getTransition(void) const;

	virtual void	addTransition(std::shared_ptr<UML::StateMachines::Transition> newTransition);
	virtual void	removeTransition(std::shared_ptr<UML::StateMachines::Transition> oldTransition);
	virtual void	clearTransition(void);


	///
	/// @method belongsToPSM
	/// @return bool
	/// @description
	///
	/// The operation belongsToPSM () checks if the Region belongs to a ProtocolStateMachine.
	///
	virtual bool	belongsToPSM(void);

	///
	/// @method containingStateMachine
	/// @return std::shared_ptr<UML::StateMachines::StateMachine>
	/// @description
	///
	/// The operation containingStateMachine() returns the StateMachine in which this Region is defined.
	///
	virtual std::shared_ptr<UML::StateMachines::StateMachine>	containingStateMachine(void);

	///
	/// @method isConsistentWith
	/// @return bool
	/// @param redefiningElement : const std::shared_ptr<UML::Classification::RedefinableElement> &
	/// @description
	///
	/// The query isConsistentWith specifies that a Region can be redefined by any Region for which the redefinition context is valid (see the isRedefinitionContextValid operation). Note that consistency requirements for the redefinition of Vertices and Transitions within a redefining Region are specified by the isConsistentWith and isRedefinitionContextValid operations for Vertex (and its subclasses) and Transition.
	///
	virtual bool	isConsistentWith(const std::shared_ptr<UML::Classification::RedefinableElement> & redefiningElement);

	///
	/// @method isRedefinitionContextValid
	/// @return bool
	/// @param redefinedElement : const std::shared_ptr<UML::Classification::RedefinableElement> &
	/// @description
	///
	/// The query isRedefinitionContextValid() specifies whether the redefinition contexts of a Region are properly related to the redefinition contexts of the specified Region to allow this element to redefine the other. The containing StateMachine or State of a redefining Region must Redefine the containing StateMachine or State of the redefined Region.
	///
	virtual bool	isRedefinitionContextValid(const std::shared_ptr<UML::Classification::RedefinableElement> & redefinedElement);

	///
	/// @method redefinitionContext
	/// @return std::shared_ptr<UML::Classification::Classifier>
	/// @description
	///
	/// The redefinition context of a Region is the nearest containing StateMachine.
	///
	virtual std::shared_ptr<UML::Classification::Classifier>	redefinitionContext(void);
};

} // StateMachines
} // UML

#endif // UML_STATEMACHINES_REGION
