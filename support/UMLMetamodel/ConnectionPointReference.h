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

#ifndef UML_STATEMACHINES_CONNECTIONPOINTREFERENCE
#define UML_STATEMACHINES_CONNECTIONPOINTREFERENCE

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
		class Pseudostate;
		class State;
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

class ConnectionPointReference :
  public virtual Vertex
{
protected:
	mutable std::vector<std::shared_ptr<UML::StateMachines::Pseudostate>>	_entry;
	///
	/// @var entry
	/// @description
	/// Attribute entry has no special properties.
	///
	/// The entryPoint Pseudostates corresponding to this connection point.
	///

	mutable std::vector<std::shared_ptr<UML::StateMachines::Pseudostate>>	_exit;
	///
	/// @var exit
	/// @description
	/// Attribute exit has no special properties.
	///
	/// The exitPoints kind Pseudostates corresponding to this connection point.
	///

	mutable std::shared_ptr<UML::StateMachines::State>	_state;
	///
	/// @var state
	/// @description
	/// Attribute state has the following properties:
	///   Subsets attribute UML::CommonStructure::NamedElement::namespace
	///
	/// The State in which the ConnectionPointReference is defined.
	///

public:
	ConnectionPointReference(void);
	///
	/// @var entry
	/// @description
	/// Attribute entry has no special properties.
	///
	/// The entryPoint Pseudostates corresponding to this connection point.
	///
	virtual const std::vector<std::shared_ptr<UML::StateMachines::Pseudostate>> & 	getEntry(void) const;

	virtual void	addEntry(std::shared_ptr<UML::StateMachines::Pseudostate> newEntry);
	virtual void	removeEntry(std::shared_ptr<UML::StateMachines::Pseudostate> oldEntry);
	virtual void	clearEntry(void);

	///
	/// @var exit
	/// @description
	/// Attribute exit has no special properties.
	///
	/// The exitPoints kind Pseudostates corresponding to this connection point.
	///
	virtual const std::vector<std::shared_ptr<UML::StateMachines::Pseudostate>> & 	getExit(void) const;

	virtual void	addExit(std::shared_ptr<UML::StateMachines::Pseudostate> newExit);
	virtual void	removeExit(std::shared_ptr<UML::StateMachines::Pseudostate> oldExit);
	virtual void	clearExit(void);

	///
	/// @var state
	/// @description
	/// Attribute state has the following properties:
	///   Subsets attribute UML::CommonStructure::NamedElement::namespace
	///
	/// The State in which the ConnectionPointReference is defined.
	///
	virtual std::shared_ptr<UML::StateMachines::State> 	getState(void) const;

	virtual void	setState(std::shared_ptr<UML::StateMachines::State> newState);
	virtual void	clearState(void);


	///
	/// @method isConsistentWith
	/// @return bool
	/// @param redefiningElement : const std::shared_ptr<UML::Classification::RedefinableElement> &
	/// @description
	///
	/// The query isConsistentWith() specifies a ConnectionPointReference can only be redefined by a ConnectionPointReference.
	///
	virtual bool	isConsistentWith(const std::shared_ptr<UML::Classification::RedefinableElement> & redefiningElement);
};

} // StateMachines
} // UML

#endif // UML_STATEMACHINES_CONNECTIONPOINTREFERENCE
