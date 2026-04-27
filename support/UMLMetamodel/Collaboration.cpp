///
/// @header UML::StructuredClassifiers::Collaboration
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
/// @class Collaboration
///
/// @description
///
/// A Collaboration describes a structure of collaborating elements (roles), each performing a specialized function, which collectively accomplish some desired functionality. 
///

#include <Collaboration.h>

#include <ConnectableElement.h>

UML::StructuredClassifiers::Collaboration::Collaboration(void)
{
}

const std::vector<std::shared_ptr<UML::StructuredClassifiers::ConnectableElement>> & UML::StructuredClassifiers::Collaboration::getCollaborationRole(void) const
{
	return _collaborationRole;
}

void UML::StructuredClassifiers::Collaboration::addCollaborationRole(std::shared_ptr<UML::StructuredClassifiers::ConnectableElement> newCollaborationRole)
{
	for (std::vector<std::shared_ptr<UML::StructuredClassifiers::ConnectableElement>>::iterator i = _collaborationRole.begin();
	  i != _collaborationRole.end();
	  i++)
		if (*i == newCollaborationRole)
			return;

	_collaborationRole.push_back(newCollaborationRole);

	addRole(newCollaborationRole);
}

void UML::StructuredClassifiers::Collaboration::removeCollaborationRole(std::shared_ptr<UML::StructuredClassifiers::ConnectableElement> oldCollaborationRole)
{
	removeRole(oldCollaborationRole);

	for (std::vector<std::shared_ptr<UML::StructuredClassifiers::ConnectableElement>>::iterator i = _collaborationRole.begin();
	  i != _collaborationRole.end();
	  i++)
		if (*i == oldCollaborationRole)
		{
			_collaborationRole.erase(i);
			return;
		}
}

void UML::StructuredClassifiers::Collaboration::clearCollaborationRole(void)
{
	for (std::vector<std::shared_ptr<UML::StructuredClassifiers::ConnectableElement>>::iterator i = _collaborationRole.begin();
	  i != _collaborationRole.end();
	  i++)
	{
		removeRole(*i);
	}

	_collaborationRole.clear();
}
