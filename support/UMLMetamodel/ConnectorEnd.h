///
/// @header UML::StructuredClassifiers::ConnectorEnd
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
/// @class ConnectorEnd
///
/// @description
///
/// A ConnectorEnd is an endpoint of a Connector, which attaches the Connector to a ConnectableElement.
///
/// Rule:  role_and_part_with_port
/// Description:
///	If a ConnectorEnd references a partWithPort, then the role must be a Port that is defined or inherited by the type of the partWithPort.
/// Body:
///	partWithPort->notEmpty() implies 
///	  (role.oclIsKindOf(Port) and partWithPort.type.oclAsType(Namespace).member->includes(role))
///
/// Rule:  part_with_port_empty
/// Description:
///	If a ConnectorEnd is attached to a Port of the containing Classifier, partWithPort will be empty.
/// Body:
///	(role.oclIsKindOf(Port) and role.owner = connector.owner) implies partWithPort->isEmpty()
///
/// Rule:  multiplicity
/// Description:
///	The multiplicity of the ConnectorEnd may not be more general than the multiplicity of the corresponding end of the Association typing the owning Connector, if any.
/// Body:
///	self.compatibleWith(definingEnd)
///
/// Rule:  self_part_with_port
/// Description:
///	The Property held in self.partWithPort must not be a Port.
/// Body:
///	partWithPort->notEmpty() implies not partWithPort.oclIsKindOf(Port)
///

#ifndef UML_STRUCTUREDCLASSIFIERS_CONNECTOREND
#define UML_STRUCTUREDCLASSIFIERS_CONNECTOREND

#include <MultiplicityElement.h>
#include <StructuredClassifiersEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace Classification
	{
		class Property;
	}
	namespace StructuredClassifiers
	{
		class ConnectableElement;
	}
}

namespace UML
{
namespace StructuredClassifiers
{

class ConnectorEnd :
  public virtual UML::CommonStructure::MultiplicityElement
{
protected:
	mutable std::shared_ptr<UML::Classification::Property>	_definingEnd;
	///
	/// @var definingEnd
	/// @description
	/// Attribute definingEnd has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///
	/// A derived property referencing the corresponding end on the Association which types the Connector owing this ConnectorEnd, if any. It is derived by selecting the end at the same place in the ordering of Association ends as this ConnectorEnd.
	///

	mutable std::shared_ptr<UML::Classification::Property>	_partWithPort;
	///
	/// @var partWithPort
	/// @description
	/// Attribute partWithPort has no special properties.
	///
	/// Indicates the role of the internal structure of a Classifier with the Port to which the ConnectorEnd is attached.
	///

	mutable std::shared_ptr<UML::StructuredClassifiers::ConnectableElement>	_role;
	///
	/// @var role
	/// @description
	/// Attribute role has no special properties.
	///
	/// The ConnectableElement attached at this ConnectorEnd. When an instance of the containing Classifier is created, a link may (depending on the multiplicities) be created to an instance of the Classifier that types this ConnectableElement.
	///

public:
	ConnectorEnd(void);
	///
	/// @var definingEnd
	/// @description
	/// Attribute definingEnd has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///
	/// A derived property referencing the corresponding end on the Association which types the Connector owing this ConnectorEnd, if any. It is derived by selecting the end at the same place in the ordering of Association ends as this ConnectorEnd.
	///
	virtual std::shared_ptr<UML::Classification::Property> 	getDefiningEnd(void) const;

protected:
	virtual void	setDefiningEnd(std::shared_ptr<UML::Classification::Property> newDefiningEnd);
	virtual void	clearDefiningEnd(void);
public:
	///
	/// @var partWithPort
	/// @description
	/// Attribute partWithPort has no special properties.
	///
	/// Indicates the role of the internal structure of a Classifier with the Port to which the ConnectorEnd is attached.
	///
	virtual std::shared_ptr<UML::Classification::Property> 	getPartWithPort(void) const;

	virtual void	setPartWithPort(std::shared_ptr<UML::Classification::Property> newPartWithPort);
	virtual void	clearPartWithPort(void);

	///
	/// @var role
	/// @description
	/// Attribute role has no special properties.
	///
	/// The ConnectableElement attached at this ConnectorEnd. When an instance of the containing Classifier is created, a link may (depending on the multiplicities) be created to an instance of the Classifier that types this ConnectableElement.
	///
	virtual std::shared_ptr<UML::StructuredClassifiers::ConnectableElement> 	getRole(void) const;

	virtual void	setRole(std::shared_ptr<UML::StructuredClassifiers::ConnectableElement> newRole);
	virtual void	clearRole(void);


	///
	/// @method definingEnd
	/// @return std::shared_ptr<UML::Classification::Property>
	/// @description
	///
	/// Derivation for ConnectorEnd::/definingEnd : Property
	///
	virtual std::shared_ptr<UML::Classification::Property>	definingEnd(void);
};

} // StructuredClassifiers
} // UML

#endif // UML_STRUCTUREDCLASSIFIERS_CONNECTOREND
