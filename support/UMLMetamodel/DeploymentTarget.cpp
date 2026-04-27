///
/// @header UML::Deployments::DeploymentTarget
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
/// @class DeploymentTarget
///
/// @description
///
/// A deployment target is the location for a deployed artifact.
///

#include <DeploymentTarget.h>

#include <PackageableElement.h>
#include <Deployment.h>

UML::Deployments::DeploymentTarget::DeploymentTarget(void)
{
}

const std::vector<std::shared_ptr<UML::CommonStructure::PackageableElement>> & UML::Deployments::DeploymentTarget::getDeployedElement(void) const
{
	return _deployedElement;
}

void UML::Deployments::DeploymentTarget::addDeployedElement(std::shared_ptr<UML::CommonStructure::PackageableElement> newDeployedElement)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::PackageableElement>>::iterator i = _deployedElement.begin();
	  i != _deployedElement.end();
	  i++)
		if (*i == newDeployedElement)
			return;

	_deployedElement.push_back(newDeployedElement);
}

void UML::Deployments::DeploymentTarget::removeDeployedElement(std::shared_ptr<UML::CommonStructure::PackageableElement> oldDeployedElement)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::PackageableElement>>::iterator i = _deployedElement.begin();
	  i != _deployedElement.end();
	  i++)
		if (*i == oldDeployedElement)
		{
			_deployedElement.erase(i);
			return;
		}
}

void UML::Deployments::DeploymentTarget::clearDeployedElement(void)
{
	_deployedElement.clear();
}

const std::vector<std::shared_ptr<UML::Deployments::Deployment>> & UML::Deployments::DeploymentTarget::getDeployment(void) const
{
	return _deployment;
}

void UML::Deployments::DeploymentTarget::addDeployment(std::shared_ptr<UML::Deployments::Deployment> newDeployment)
{
	for (std::vector<std::shared_ptr<UML::Deployments::Deployment>>::iterator i = _deployment.begin();
	  i != _deployment.end();
	  i++)
		if (*i == newDeployment)
			return;

	_deployment.push_back(newDeployment);

	addOwnedElement(newDeployment);
	addClientDependency(newDeployment);
}

void UML::Deployments::DeploymentTarget::removeDeployment(std::shared_ptr<UML::Deployments::Deployment> oldDeployment)
{
	removeOwnedElement(oldDeployment);
	removeClientDependency(oldDeployment);

	for (std::vector<std::shared_ptr<UML::Deployments::Deployment>>::iterator i = _deployment.begin();
	  i != _deployment.end();
	  i++)
		if (*i == oldDeployment)
		{
			_deployment.erase(i);
			return;
		}
}

void UML::Deployments::DeploymentTarget::clearDeployment(void)
{
	for (std::vector<std::shared_ptr<UML::Deployments::Deployment>>::iterator i = _deployment.begin();
	  i != _deployment.end();
	  i++)
	{
		removeOwnedElement(*i);
		removeClientDependency(*i);
	}

	_deployment.clear();
}

std::vector<std::shared_ptr<UML::CommonStructure::PackageableElement>> UML::Deployments::DeploymentTarget::deployedElement(void)
{
	//
	// Behavior:
	//	result = (deployment.deployedArtifact->select(oclIsKindOf(Artifact))->collect(oclAsType(Artifact).manifestation)->collect(utilizedElement)->asSet())
	//
	return std::vector<std::shared_ptr<UML::CommonStructure::PackageableElement>>();
}
