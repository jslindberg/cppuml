///
/// @header UML::Deployments::Artifact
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
/// @class Artifact
///
/// @description
///
/// An artifact is the specification of a physical piece of information that is used or produced by a software development process, or by deployment and operation of a system. Examples of artifacts include model files, source files, scripts, and binary executable files, a table in a database system, a development deliverable, or a word-processing document, a mail message.
/// An artifact is the source of a deployment to a node.
///

#include <Artifact.h>

#include <Manifestation.h>
#include <Artifact.h>
#include <Property.h>
#include <Operation.h>

UML::Deployments::Artifact::Artifact(void)
{
}

const std::string & UML::Deployments::Artifact::getFileName(void) const
{
	return _fileName;
}

void UML::Deployments::Artifact::setFileName(const std::string & newFileName)
{
	_fileName	= newFileName;
}

void UML::Deployments::Artifact::clearFileName(void)
{
	_fileName.clear();
}

const std::vector<std::shared_ptr<UML::Deployments::Manifestation>> & UML::Deployments::Artifact::getManifestation(void) const
{
	return _manifestation;
}

void UML::Deployments::Artifact::addManifestation(std::shared_ptr<UML::Deployments::Manifestation> newManifestation)
{
	for (std::vector<std::shared_ptr<UML::Deployments::Manifestation>>::iterator i = _manifestation.begin();
	  i != _manifestation.end();
	  i++)
		if (*i == newManifestation)
			return;

	_manifestation.push_back(newManifestation);

	addOwnedElement(newManifestation);
	addClientDependency(newManifestation);
}

void UML::Deployments::Artifact::removeManifestation(std::shared_ptr<UML::Deployments::Manifestation> oldManifestation)
{
	removeOwnedElement(oldManifestation);
	removeClientDependency(oldManifestation);

	for (std::vector<std::shared_ptr<UML::Deployments::Manifestation>>::iterator i = _manifestation.begin();
	  i != _manifestation.end();
	  i++)
		if (*i == oldManifestation)
		{
			_manifestation.erase(i);
			return;
		}
}

void UML::Deployments::Artifact::clearManifestation(void)
{
	for (std::vector<std::shared_ptr<UML::Deployments::Manifestation>>::iterator i = _manifestation.begin();
	  i != _manifestation.end();
	  i++)
	{
		removeOwnedElement(*i);
		removeClientDependency(*i);
	}

	_manifestation.clear();
}

const std::vector<std::shared_ptr<UML::Deployments::Artifact>> & UML::Deployments::Artifact::getNestedArtifact(void) const
{
	return _nestedArtifact;
}

void UML::Deployments::Artifact::addNestedArtifact(std::shared_ptr<UML::Deployments::Artifact> newNestedArtifact)
{
	for (std::vector<std::shared_ptr<UML::Deployments::Artifact>>::iterator i = _nestedArtifact.begin();
	  i != _nestedArtifact.end();
	  i++)
		if (*i == newNestedArtifact)
			return;

	_nestedArtifact.push_back(newNestedArtifact);

	addOwnedMember(newNestedArtifact);
}

void UML::Deployments::Artifact::removeNestedArtifact(std::shared_ptr<UML::Deployments::Artifact> oldNestedArtifact)
{
	removeOwnedMember(oldNestedArtifact);

	for (std::vector<std::shared_ptr<UML::Deployments::Artifact>>::iterator i = _nestedArtifact.begin();
	  i != _nestedArtifact.end();
	  i++)
		if (*i == oldNestedArtifact)
		{
			_nestedArtifact.erase(i);
			return;
		}
}

void UML::Deployments::Artifact::clearNestedArtifact(void)
{
	for (std::vector<std::shared_ptr<UML::Deployments::Artifact>>::iterator i = _nestedArtifact.begin();
	  i != _nestedArtifact.end();
	  i++)
	{
		removeOwnedMember(*i);
	}

	_nestedArtifact.clear();
}

const std::vector<std::shared_ptr<UML::Classification::Property>> & UML::Deployments::Artifact::getOwnedAttribute(void) const
{
	return _ownedAttribute;
}

void UML::Deployments::Artifact::addOwnedAttribute(std::shared_ptr<UML::Classification::Property> newOwnedAttribute)
{
	for (std::vector<std::shared_ptr<UML::Classification::Property>>::iterator i = _ownedAttribute.begin();
	  i != _ownedAttribute.end();
	  i++)
		if (*i == newOwnedAttribute)
			return;

	_ownedAttribute.push_back(newOwnedAttribute);

	addAttribute(newOwnedAttribute);
	addOwnedMember(newOwnedAttribute);
}

void UML::Deployments::Artifact::removeOwnedAttribute(std::shared_ptr<UML::Classification::Property> oldOwnedAttribute)
{
	removeAttribute(oldOwnedAttribute);
	removeOwnedMember(oldOwnedAttribute);

	for (std::vector<std::shared_ptr<UML::Classification::Property>>::iterator i = _ownedAttribute.begin();
	  i != _ownedAttribute.end();
	  i++)
		if (*i == oldOwnedAttribute)
		{
			_ownedAttribute.erase(i);
			return;
		}
}

void UML::Deployments::Artifact::clearOwnedAttribute(void)
{
	for (std::vector<std::shared_ptr<UML::Classification::Property>>::iterator i = _ownedAttribute.begin();
	  i != _ownedAttribute.end();
	  i++)
	{
		removeAttribute(*i);
		removeOwnedMember(*i);
	}

	_ownedAttribute.clear();
}

const std::vector<std::shared_ptr<UML::Classification::Operation>> & UML::Deployments::Artifact::getOwnedOperation(void) const
{
	return _ownedOperation;
}

void UML::Deployments::Artifact::addOwnedOperation(std::shared_ptr<UML::Classification::Operation> newOwnedOperation)
{
	for (std::vector<std::shared_ptr<UML::Classification::Operation>>::iterator i = _ownedOperation.begin();
	  i != _ownedOperation.end();
	  i++)
		if (*i == newOwnedOperation)
			return;

	_ownedOperation.push_back(newOwnedOperation);

	addFeature(newOwnedOperation);
	addOwnedMember(newOwnedOperation);
	// Attribute OwnedOperation subsets the unnavigable association redefinableElement
}

void UML::Deployments::Artifact::removeOwnedOperation(std::shared_ptr<UML::Classification::Operation> oldOwnedOperation)
{
	removeFeature(oldOwnedOperation);
	removeOwnedMember(oldOwnedOperation);
	// Attribute OwnedOperation subsets the unnavigable association redefinableElement

	for (std::vector<std::shared_ptr<UML::Classification::Operation>>::iterator i = _ownedOperation.begin();
	  i != _ownedOperation.end();
	  i++)
		if (*i == oldOwnedOperation)
		{
			_ownedOperation.erase(i);
			return;
		}
}

void UML::Deployments::Artifact::clearOwnedOperation(void)
{
	for (std::vector<std::shared_ptr<UML::Classification::Operation>>::iterator i = _ownedOperation.begin();
	  i != _ownedOperation.end();
	  i++)
	{
		removeFeature(*i);
		removeOwnedMember(*i);
		// Attribute OwnedOperation subsets the unnavigable association redefinableElement
	}

	_ownedOperation.clear();
}
