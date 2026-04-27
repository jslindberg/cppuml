///
/// @header UML::StateMachines::ProtocolConformance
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
/// @class ProtocolConformance
///
/// @description
///
/// A ProtocolStateMachine can be redefined into a more specific ProtocolStateMachine or into behavioral StateMachine. ProtocolConformance declares that the specific ProtocolStateMachine specifies a protocol that conforms to the general ProtocolStateMachine or that the specific behavioral StateMachine abides by the protocol of the general ProtocolStateMachine.
///

#ifndef UML_STATEMACHINES_PROTOCOLCONFORMANCE
#define UML_STATEMACHINES_PROTOCOLCONFORMANCE

#include <DirectedRelationship.h>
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
		class ProtocolStateMachine;
	}
}

namespace UML
{
namespace StateMachines
{

class ProtocolConformance :
  public virtual UML::CommonStructure::DirectedRelationship
{
protected:
	mutable std::shared_ptr<UML::StateMachines::ProtocolStateMachine>	_generalMachine;
	///
	/// @var generalMachine
	/// @description
	/// Attribute generalMachine has the following properties:
	///   Subsets attribute UML::CommonStructure::DirectedRelationship::target
	///
	/// Specifies the ProtocolStateMachine to which the specific ProtocolStateMachine conforms.
	///

	mutable std::shared_ptr<UML::StateMachines::ProtocolStateMachine>	_specificMachine;
	///
	/// @var specificMachine
	/// @description
	/// Attribute specificMachine has the following properties:
	///   Subsets attribute UML::CommonStructure::DirectedRelationship::source
	///   Subsets attribute UML::CommonStructure::Element::owner
	///
	/// Specifies the ProtocolStateMachine which conforms to the general ProtocolStateMachine.
	///

public:
	ProtocolConformance(void);
	///
	/// @var generalMachine
	/// @description
	/// Attribute generalMachine has the following properties:
	///   Subsets attribute UML::CommonStructure::DirectedRelationship::target
	///
	/// Specifies the ProtocolStateMachine to which the specific ProtocolStateMachine conforms.
	///
	virtual std::shared_ptr<UML::StateMachines::ProtocolStateMachine> 	getGeneralMachine(void) const;

	virtual void	setGeneralMachine(std::shared_ptr<UML::StateMachines::ProtocolStateMachine> newGeneralMachine);
	virtual void	clearGeneralMachine(void);

	///
	/// @var specificMachine
	/// @description
	/// Attribute specificMachine has the following properties:
	///   Subsets attribute UML::CommonStructure::DirectedRelationship::source
	///   Subsets attribute UML::CommonStructure::Element::owner
	///
	/// Specifies the ProtocolStateMachine which conforms to the general ProtocolStateMachine.
	///
	virtual std::shared_ptr<UML::StateMachines::ProtocolStateMachine> 	getSpecificMachine(void) const;

	virtual void	setSpecificMachine(std::shared_ptr<UML::StateMachines::ProtocolStateMachine> newSpecificMachine);
	virtual void	clearSpecificMachine(void);

};

} // StateMachines
} // UML

#endif // UML_STATEMACHINES_PROTOCOLCONFORMANCE
