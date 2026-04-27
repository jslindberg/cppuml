///
/// @header UML::StructuredClassifiers::CollaborationUse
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
/// @class CollaborationUse
///
/// @description
///
/// A CollaborationUse is used to specify the application of a pattern specified by a Collaboration to a specific situation.
///
/// Rule:  client_elements
/// Description:
///	All the client elements of a roleBinding are in one Classifier and all supplier elements of a roleBinding are in one Collaboration.
/// Body:
///	roleBinding->collect(client)->forAll(ne1, ne2 |
///	  ne1.oclIsKindOf(ConnectableElement) and ne2.oclIsKindOf(ConnectableElement) and
///	    let ce1 : ConnectableElement = ne1.oclAsType(ConnectableElement), ce2 : ConnectableElement = ne2.oclAsType(ConnectableElement) in
///	      ce1.structuredClassifier = ce2.structuredClassifier)
///	and
///	  roleBinding->collect(supplier)->forAll(ne1, ne2 |
///	  ne1.oclIsKindOf(ConnectableElement) and ne2.oclIsKindOf(ConnectableElement) and
///	    let ce1 : ConnectableElement = ne1.oclAsType(ConnectableElement), ce2 : ConnectableElement = ne2.oclAsType(ConnectableElement) in
///	      ce1.collaboration = ce2.collaboration)
///
/// Rule:  every_role
/// Description:
///	Every collaborationRole in the Collaboration is bound within the CollaborationUse.
/// Body:
///	type.collaborationRole->forAll(role | roleBinding->exists(rb | rb.supplier->includes(role)))
///
/// Rule:  connectors
/// Description:
///	Connectors in a Collaboration typing a CollaborationUse must have corresponding Connectors between elements bound in the context Classifier, and these corresponding Connectors must have the same or more general type than the Collaboration Connectors.
/// Body:
///	type.ownedConnector->forAll(connector |
///	  let rolesConnectedInCollab : Set(ConnectableElement) = connector.end.role->asSet(),
///	        relevantBindings : Set(Dependency) = roleBinding->select(rb | rb.supplier->intersection(rolesConnectedInCollab)->notEmpty()),
///	        boundRoles : Set(ConnectableElement) = relevantBindings->collect(client.oclAsType(ConnectableElement))->asSet(),
///	        contextClassifier : StructuredClassifier = boundRoles->any(true).structuredClassifier->any(true) in
///	          contextClassifier.ownedConnector->exists( correspondingConnector | 
///	              correspondingConnector.end.role->forAll( role | boundRoles->includes(role) )
///	              and (connector.type->notEmpty() and correspondingConnector.type->notEmpty()) implies connector.type->forAll(conformsTo(correspondingConnector.type)) )
///	)
///

#ifndef UML_STRUCTUREDCLASSIFIERS_COLLABORATIONUSE
#define UML_STRUCTUREDCLASSIFIERS_COLLABORATIONUSE

#include <NamedElement.h>
#include <StructuredClassifiersEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace CommonStructure
	{
		class Dependency;
	}
	namespace StructuredClassifiers
	{
		class Collaboration;
	}
}

namespace UML
{
namespace StructuredClassifiers
{

class CollaborationUse :
  public virtual UML::CommonStructure::NamedElement
{
protected:
	mutable std::vector<std::shared_ptr<UML::CommonStructure::Dependency>>	_roleBinding;
	///
	/// @var roleBinding
	/// @description
	/// Attribute roleBinding has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// A mapping between features of the Collaboration and features of the owning Classifier. This mapping indicates which ConnectableElement of the Classifier plays which role(s) in the Collaboration. A ConnectableElement may be bound to multiple roles in the same CollaborationUse (that is, it may play multiple roles).
	///

	mutable std::shared_ptr<UML::StructuredClassifiers::Collaboration>	_type;
	///
	/// @var type
	/// @description
	/// Attribute type has no special properties.
	///
	/// The Collaboration which is used in this CollaborationUse. The Collaboration defines the cooperation between its roles which are mapped to ConnectableElements relating to the Classifier owning the CollaborationUse.
	///

public:
	CollaborationUse(void);
	///
	/// @var roleBinding
	/// @description
	/// Attribute roleBinding has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// A mapping between features of the Collaboration and features of the owning Classifier. This mapping indicates which ConnectableElement of the Classifier plays which role(s) in the Collaboration. A ConnectableElement may be bound to multiple roles in the same CollaborationUse (that is, it may play multiple roles).
	///
	virtual const std::vector<std::shared_ptr<UML::CommonStructure::Dependency>> & 	getRoleBinding(void) const;

	virtual void	addRoleBinding(std::shared_ptr<UML::CommonStructure::Dependency> newRoleBinding);
	virtual void	removeRoleBinding(std::shared_ptr<UML::CommonStructure::Dependency> oldRoleBinding);
	virtual void	clearRoleBinding(void);

	///
	/// @var type
	/// @description
	/// Attribute type has no special properties.
	///
	/// The Collaboration which is used in this CollaborationUse. The Collaboration defines the cooperation between its roles which are mapped to ConnectableElements relating to the Classifier owning the CollaborationUse.
	///
	virtual std::shared_ptr<UML::StructuredClassifiers::Collaboration> 	getType(void) const;

	virtual void	setType(std::shared_ptr<UML::StructuredClassifiers::Collaboration> newType);
	virtual void	clearType(void);

};

} // StructuredClassifiers
} // UML

#endif // UML_STRUCTUREDCLASSIFIERS_COLLABORATIONUSE
