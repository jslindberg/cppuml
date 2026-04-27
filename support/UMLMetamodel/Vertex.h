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

#ifndef UML_STATEMACHINES_VERTEX
#define UML_STATEMACHINES_VERTEX

#include <NamedElement.h>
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
		class State;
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

class Vertex :
  public virtual UML::CommonStructure::NamedElement,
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
	/// The Region that contains this Vertex.
	///

	mutable std::vector<std::shared_ptr<UML::StateMachines::Transition>>	_incoming;
	///
	/// @var incoming
	/// @description
	/// Attribute incoming has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///
	/// Specifies the Transitions entering this Vertex.
	///

	mutable std::vector<std::shared_ptr<UML::StateMachines::Transition>>	_outgoing;
	///
	/// @var outgoing
	/// @description
	/// Attribute outgoing has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///
	/// Specifies the Transitions departing from this Vertex.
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

	mutable std::shared_ptr<UML::StateMachines::Vertex>	_redefinedVertex;
	///
	/// @var redefinedVertex
	/// @description
	/// Attribute redefinedVertex has the following properties:
	///   Subsets attribute UML::Classification::RedefinableElement::redefinedElement
	///
	/// The Vertex of which this Vertex is a redefinition.
	///

public:
	Vertex(void);
	///
	/// @var container
	/// @description
	/// Attribute container has the following properties:
	///   Subsets attribute UML::CommonStructure::NamedElement::namespace
	///
	/// The Region that contains this Vertex.
	///
	virtual std::shared_ptr<UML::StateMachines::Region> 	getContainer(void) const;

	virtual void	setContainer(std::shared_ptr<UML::StateMachines::Region> newContainer);
	virtual void	clearContainer(void);

	///
	/// @var incoming
	/// @description
	/// Attribute incoming has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///
	/// Specifies the Transitions entering this Vertex.
	///
	virtual const std::vector<std::shared_ptr<UML::StateMachines::Transition>> & 	getIncoming(void) const;

protected:
	virtual void	addIncoming(std::shared_ptr<UML::StateMachines::Transition> newIncoming);
	virtual void	removeIncoming(std::shared_ptr<UML::StateMachines::Transition> oldIncoming);
	virtual void	clearIncoming(void);
public:
	///
	/// @var outgoing
	/// @description
	/// Attribute outgoing has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///
	/// Specifies the Transitions departing from this Vertex.
	///
	virtual const std::vector<std::shared_ptr<UML::StateMachines::Transition>> & 	getOutgoing(void) const;

protected:
	virtual void	addOutgoing(std::shared_ptr<UML::StateMachines::Transition> newOutgoing);
	virtual void	removeOutgoing(std::shared_ptr<UML::StateMachines::Transition> oldOutgoing);
	virtual void	clearOutgoing(void);
public:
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
	/// @var redefinedVertex
	/// @description
	/// Attribute redefinedVertex has the following properties:
	///   Subsets attribute UML::Classification::RedefinableElement::redefinedElement
	///
	/// The Vertex of which this Vertex is a redefinition.
	///
	virtual std::shared_ptr<UML::StateMachines::Vertex> 	getRedefinedVertex(void) const;

	virtual void	setRedefinedVertex(std::shared_ptr<UML::StateMachines::Vertex> newRedefinedVertex);
	virtual void	clearRedefinedVertex(void);


	///
	/// @method containingStateMachine
	/// @return std::shared_ptr<UML::StateMachines::StateMachine>
	/// @description
	///
	/// The operation containingStateMachine() returns the StateMachine in which this Vertex is defined.
	///
	virtual std::shared_ptr<UML::StateMachines::StateMachine>	containingStateMachine(void);

	///
	/// @method incoming
	/// @return std::vector<std::shared_ptr<UML::StateMachines::Transition>>
	/// @description
	///
	/// Derivation for Vertex::/incoming.
	///
	virtual std::vector<std::shared_ptr<UML::StateMachines::Transition>>	incoming(void);

	///
	/// @method outgoing
	/// @return std::vector<std::shared_ptr<UML::StateMachines::Transition>>
	/// @description
	///
	/// Derivation for Vertex::/outgoing
	///
	virtual std::vector<std::shared_ptr<UML::StateMachines::Transition>>	outgoing(void);

	///
	/// @method isContainedInState
	/// @return bool
	/// @param s : const std::shared_ptr<UML::StateMachines::State> &
	/// @description
	///
	/// This utility operation returns true if the Vertex is contained in the State s (input argument).
	///
	virtual bool	isContainedInState(const std::shared_ptr<UML::StateMachines::State> & s);

	///
	/// @method isContainedInRegion
	/// @return bool
	/// @param r : const std::shared_ptr<UML::StateMachines::Region> &
	/// @description
	///
	/// This utility query returns true if the Vertex is contained in the Region r (input argument).
	///
	virtual bool	isContainedInRegion(const std::shared_ptr<UML::StateMachines::Region> & r);

	///
	/// @method redefinitionContext
	/// @return std::shared_ptr<UML::Classification::Classifier>
	/// @description
	///
	/// The redefinition context of a Vertex is the nearest containing StateMachine.
	///
	virtual std::shared_ptr<UML::Classification::Classifier>	redefinitionContext(void);

	///
	/// @method isConsistentWith
	/// @return bool
	/// @param redefiningElement : const std::shared_ptr<UML::Classification::RedefinableElement> &
	/// @description
	///
	/// The query isRedefinitionContextValid specifies that the redefinition context of a redefining Vertex is properly related to the redefinition context of the redefined Vertex if the owner of the redefining Vertex is a redefinition of the owner of the redefined Vertex. Note that the owner of a Vertex may be a Region, a StateMachine (for a connectionPoint Pseudostate), or a State (for a connectionPoint Pseudostate or a connection ConnectionPointReference), all of which are RedefinableElements.
	///
	virtual bool	isConsistentWith(const std::shared_ptr<UML::Classification::RedefinableElement> & redefiningElement);
};

} // StateMachines
} // UML

#endif // UML_STATEMACHINES_VERTEX
