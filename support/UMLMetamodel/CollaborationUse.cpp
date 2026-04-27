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

#include <CollaborationUse.h>

#include <Dependency.h>
#include <Collaboration.h>

UML::StructuredClassifiers::CollaborationUse::CollaborationUse(void)
{
}

const std::vector<std::shared_ptr<UML::CommonStructure::Dependency>> & UML::StructuredClassifiers::CollaborationUse::getRoleBinding(void) const
{
	return _roleBinding;
}

void UML::StructuredClassifiers::CollaborationUse::addRoleBinding(std::shared_ptr<UML::CommonStructure::Dependency> newRoleBinding)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::Dependency>>::iterator i = _roleBinding.begin();
	  i != _roleBinding.end();
	  i++)
		if (*i == newRoleBinding)
			return;

	_roleBinding.push_back(newRoleBinding);

	addOwnedElement(newRoleBinding);
}

void UML::StructuredClassifiers::CollaborationUse::removeRoleBinding(std::shared_ptr<UML::CommonStructure::Dependency> oldRoleBinding)
{
	removeOwnedElement(oldRoleBinding);

	for (std::vector<std::shared_ptr<UML::CommonStructure::Dependency>>::iterator i = _roleBinding.begin();
	  i != _roleBinding.end();
	  i++)
		if (*i == oldRoleBinding)
		{
			_roleBinding.erase(i);
			return;
		}
}

void UML::StructuredClassifiers::CollaborationUse::clearRoleBinding(void)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::Dependency>>::iterator i = _roleBinding.begin();
	  i != _roleBinding.end();
	  i++)
	{
		removeOwnedElement(*i);
	}

	_roleBinding.clear();
}

std::shared_ptr<UML::StructuredClassifiers::Collaboration> UML::StructuredClassifiers::CollaborationUse::getType(void) const
{
	return _type;
}

void UML::StructuredClassifiers::CollaborationUse::setType(std::shared_ptr<UML::StructuredClassifiers::Collaboration> newType)
{
	_type	= newType;
}

void UML::StructuredClassifiers::CollaborationUse::clearType(void)
{
	_type.reset();
}
