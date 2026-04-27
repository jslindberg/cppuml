///
/// @header UML::Deployments::Deployment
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
/// @class Deployment
///
/// @description
///
/// A deployment is the allocation of an artifact or artifact instance to a deployment target.
/// A component deployment is the deployment of one or more artifacts or artifact instances to a deployment target, optionally parameterized by a deployment specification. Examples are executables and configuration files.
///

#include <Deployment.h>

#include <DeploymentSpecification.h>
#include <DeployedArtifact.h>
#include <DeploymentTarget.h>

UML::Deployments::Deployment::Deployment(void)
{
}

const std::vector<std::shared_ptr<UML::Deployments::DeploymentSpecification>> & UML::Deployments::Deployment::getConfiguration(void) const
{
	return _configuration;
}

void UML::Deployments::Deployment::addConfiguration(std::shared_ptr<UML::Deployments::DeploymentSpecification> newConfiguration)
{
	for (std::vector<std::shared_ptr<UML::Deployments::DeploymentSpecification>>::iterator i = _configuration.begin();
	  i != _configuration.end();
	  i++)
		if (*i == newConfiguration)
			return;

	_configuration.push_back(newConfiguration);

	addOwnedElement(newConfiguration);
}

void UML::Deployments::Deployment::removeConfiguration(std::shared_ptr<UML::Deployments::DeploymentSpecification> oldConfiguration)
{
	removeOwnedElement(oldConfiguration);

	for (std::vector<std::shared_ptr<UML::Deployments::DeploymentSpecification>>::iterator i = _configuration.begin();
	  i != _configuration.end();
	  i++)
		if (*i == oldConfiguration)
		{
			_configuration.erase(i);
			return;
		}
}

void UML::Deployments::Deployment::clearConfiguration(void)
{
	for (std::vector<std::shared_ptr<UML::Deployments::DeploymentSpecification>>::iterator i = _configuration.begin();
	  i != _configuration.end();
	  i++)
	{
		removeOwnedElement(*i);
	}

	_configuration.clear();
}

const std::vector<std::shared_ptr<UML::Deployments::DeployedArtifact>> & UML::Deployments::Deployment::getDeployedArtifact(void) const
{
	return _deployedArtifact;
}

void UML::Deployments::Deployment::addDeployedArtifact(std::shared_ptr<UML::Deployments::DeployedArtifact> newDeployedArtifact)
{
	for (std::vector<std::shared_ptr<UML::Deployments::DeployedArtifact>>::iterator i = _deployedArtifact.begin();
	  i != _deployedArtifact.end();
	  i++)
		if (*i == newDeployedArtifact)
			return;

	_deployedArtifact.push_back(newDeployedArtifact);

	addSupplier(newDeployedArtifact);
}

void UML::Deployments::Deployment::removeDeployedArtifact(std::shared_ptr<UML::Deployments::DeployedArtifact> oldDeployedArtifact)
{
	removeSupplier(oldDeployedArtifact);

	for (std::vector<std::shared_ptr<UML::Deployments::DeployedArtifact>>::iterator i = _deployedArtifact.begin();
	  i != _deployedArtifact.end();
	  i++)
		if (*i == oldDeployedArtifact)
		{
			_deployedArtifact.erase(i);
			return;
		}
}

void UML::Deployments::Deployment::clearDeployedArtifact(void)
{
	for (std::vector<std::shared_ptr<UML::Deployments::DeployedArtifact>>::iterator i = _deployedArtifact.begin();
	  i != _deployedArtifact.end();
	  i++)
	{
		removeSupplier(*i);
	}

	_deployedArtifact.clear();
}

std::shared_ptr<UML::Deployments::DeploymentTarget> UML::Deployments::Deployment::getLocation(void) const
{
	return _location;
}

void UML::Deployments::Deployment::setLocation(std::shared_ptr<UML::Deployments::DeploymentTarget> newLocation)
{
	_location	= newLocation;

	addClient(newLocation);
	setOwner(newLocation);
}

void UML::Deployments::Deployment::clearLocation(void)
{
	removeClient(_location);

	_location.reset();
}
