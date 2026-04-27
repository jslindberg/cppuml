///
/// @header UML::StructuredClassifiers::Connector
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
/// @class Connector
///
/// @description
///
/// A Connector specifies links that enables communication between two or more instances. In contrast to Associations, which specify links between any instance of the associated Classifiers, Connectors specify links between instances playing the connected parts only.
///
/// Rule:  types
/// Description:
///	The types of the ConnectableElements that the ends of a Connector are attached to must conform to the types of the ends of the Association that types the Connector, if any.
/// Body:
///	type<>null implies 
///	  let noOfEnds : Integer = end->size() in 
///	  (type.memberEnd->size() = noOfEnds) and Sequence{1..noOfEnds}->forAll(i | end->at(i).role.type.conformsTo(type.memberEnd->at(i).type))
///
/// Rule:  roles
/// Description:
///	The ConnectableElements attached as roles to each ConnectorEnd owned by a Connector must be owned or inherited roles of the Classifier that owned the Connector, or they must be Ports of such roles.
/// Body:
///	structuredClassifier <> null
///	and
///	  end->forAll( e | structuredClassifier.allRoles()->includes(e.role)
///	or
///	  e.role.oclIsKindOf(Port) and structuredClassifier.allRoles()->includes(e.partWithPort))
///

#ifndef UML_STRUCTUREDCLASSIFIERS_CONNECTOR
#define UML_STRUCTUREDCLASSIFIERS_CONNECTOR

#include <Feature.h>
#include <StructuredClassifiersEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace CommonBehavior
	{
		class Behavior;
	}
	namespace StructuredClassifiers
	{
		class ConnectorEnd;
		class Connector;
		class Association;
	}
}

namespace UML
{
namespace StructuredClassifiers
{

class Connector :
  public virtual UML::Classification::Feature
{
protected:
	mutable std::vector<std::shared_ptr<UML::CommonBehavior::Behavior>>	_contract;
	///
	/// @var contract
	/// @description
	/// Attribute contract has no special properties.
	///
	/// The set of Behaviors that specify the valid interaction patterns across the Connector.
	///

	mutable std::vector<std::shared_ptr<UML::StructuredClassifiers::ConnectorEnd>>	_end;
	///
	/// @var end
	/// @description
	/// Attribute end has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///   Ordered
	///
	/// A Connector has at least two ConnectorEnds, each representing the participation of instances of the Classifiers typing the ConnectableElements attached to the end. The set of ConnectorEnds is ordered.
	///

	ConnectorKind	_kind;
	///
	/// @var kind
	/// @description
	/// Attribute kind has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///
	/// Indicates the kind of Connector. This is derived: a Connector with one or more ends connected to a Port which is not on a Part and which is not a behavior port is a delegation; otherwise it is an assembly.
	///

	mutable std::vector<std::shared_ptr<UML::StructuredClassifiers::Connector>>	_redefinedConnector;
	///
	/// @var redefinedConnector
	/// @description
	/// Attribute redefinedConnector has the following properties:
	///   Subsets attribute UML::Classification::RedefinableElement::redefinedElement
	///
	/// A Connector may be redefined when its containing Classifier is specialized. The redefining Connector may have a type that specializes the type of the redefined Connector. The types of the ConnectorEnds of the redefining Connector may specialize the types of the ConnectorEnds of the redefined Connector. The properties of the ConnectorEnds of the redefining Connector may be replaced.
	///

	mutable std::shared_ptr<UML::StructuredClassifiers::Association>	_type;
	///
	/// @var type
	/// @description
	/// Attribute type has no special properties.
	///
	/// An optional Association that classifies links corresponding to this Connector.
	///

public:
	Connector(void);
	///
	/// @var contract
	/// @description
	/// Attribute contract has no special properties.
	///
	/// The set of Behaviors that specify the valid interaction patterns across the Connector.
	///
	virtual const std::vector<std::shared_ptr<UML::CommonBehavior::Behavior>> & 	getContract(void) const;

	virtual void	addContract(std::shared_ptr<UML::CommonBehavior::Behavior> newContract);
	virtual void	removeContract(std::shared_ptr<UML::CommonBehavior::Behavior> oldContract);
	virtual void	clearContract(void);

	///
	/// @var end
	/// @description
	/// Attribute end has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///   Ordered
	///
	/// A Connector has at least two ConnectorEnds, each representing the participation of instances of the Classifiers typing the ConnectableElements attached to the end. The set of ConnectorEnds is ordered.
	///
	virtual const std::vector<std::shared_ptr<UML::StructuredClassifiers::ConnectorEnd>> & 	getEnd(void) const;

	virtual void	addEnd(std::shared_ptr<UML::StructuredClassifiers::ConnectorEnd> newEnd);
	virtual void	removeEnd(std::shared_ptr<UML::StructuredClassifiers::ConnectorEnd> oldEnd);
	virtual void	clearEnd(void);

	///
	/// @var kind
	/// @description
	/// Attribute kind has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///
	/// Indicates the kind of Connector. This is derived: a Connector with one or more ends connected to a Port which is not on a Part and which is not a behavior port is a delegation; otherwise it is an assembly.
	///
	virtual ConnectorKind 	getKind(void) const;

protected:
	virtual void	setKind(ConnectorKind newKind);
public:
	///
	/// @var redefinedConnector
	/// @description
	/// Attribute redefinedConnector has the following properties:
	///   Subsets attribute UML::Classification::RedefinableElement::redefinedElement
	///
	/// A Connector may be redefined when its containing Classifier is specialized. The redefining Connector may have a type that specializes the type of the redefined Connector. The types of the ConnectorEnds of the redefining Connector may specialize the types of the ConnectorEnds of the redefined Connector. The properties of the ConnectorEnds of the redefining Connector may be replaced.
	///
	virtual const std::vector<std::shared_ptr<UML::StructuredClassifiers::Connector>> & 	getRedefinedConnector(void) const;

	virtual void	addRedefinedConnector(std::shared_ptr<UML::StructuredClassifiers::Connector> newRedefinedConnector);
	virtual void	removeRedefinedConnector(std::shared_ptr<UML::StructuredClassifiers::Connector> oldRedefinedConnector);
	virtual void	clearRedefinedConnector(void);

	///
	/// @var type
	/// @description
	/// Attribute type has no special properties.
	///
	/// An optional Association that classifies links corresponding to this Connector.
	///
	virtual std::shared_ptr<UML::StructuredClassifiers::Association> 	getType(void) const;

	virtual void	setType(std::shared_ptr<UML::StructuredClassifiers::Association> newType);
	virtual void	clearType(void);


	///
	/// @method kind
	/// @return ConnectorKind
	/// @description
	///
	/// Derivation for Connector::/kind : ConnectorKind
	///
	virtual ConnectorKind	kind(void);
};

} // StructuredClassifiers
} // UML

#endif // UML_STRUCTUREDCLASSIFIERS_CONNECTOR
