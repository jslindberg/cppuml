///
/// @header UML::Deployments::DeploymentSpecification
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
/// @class DeploymentSpecification
///
/// @description
///
/// A deployment specification specifies a set of properties that determine execution parameters of a component artifact that is deployed on a node. A deployment specification can be aimed at a specific type of container. An artifact that reifies or implements deployment specification properties is a deployment descriptor.
///
/// Rule:  deployment_target
/// Description:
///	The DeploymentTarget of a DeploymentSpecification is a kind of ExecutionEnvironment.
/// Body:
///	deployment->forAll (location.oclIsKindOf(ExecutionEnvironment))
///
/// Rule:  deployed_elements
/// Description:
///	The deployedElements of a DeploymentTarget that are involved in a Deployment that has an associated Deployment-Specification is a kind of Component (i.e., the configured components).
/// Body:
///	deployment->forAll (location.deployedElement->forAll (oclIsKindOf(Component)))
///

#include <DeploymentSpecification.h>

#include <Deployment.h>

UML::Deployments::DeploymentSpecification::DeploymentSpecification(void)
{
}

std::shared_ptr<UML::Deployments::Deployment> UML::Deployments::DeploymentSpecification::getDeployment(void) const
{
	return _deployment;
}

void UML::Deployments::DeploymentSpecification::setDeployment(std::shared_ptr<UML::Deployments::Deployment> newDeployment)
{
	_deployment	= newDeployment;

	setOwner(newDeployment);
}

void UML::Deployments::DeploymentSpecification::clearDeployment(void)
{

	_deployment.reset();
}

const std::string & UML::Deployments::DeploymentSpecification::getDeploymentLocation(void) const
{
	return _deploymentLocation;
}

void UML::Deployments::DeploymentSpecification::setDeploymentLocation(const std::string & newDeploymentLocation)
{
	_deploymentLocation	= newDeploymentLocation;
}

void UML::Deployments::DeploymentSpecification::clearDeploymentLocation(void)
{
	_deploymentLocation.clear();
}

const std::string & UML::Deployments::DeploymentSpecification::getExecutionLocation(void) const
{
	return _executionLocation;
}

void UML::Deployments::DeploymentSpecification::setExecutionLocation(const std::string & newExecutionLocation)
{
	_executionLocation	= newExecutionLocation;
}

void UML::Deployments::DeploymentSpecification::clearExecutionLocation(void)
{
	_executionLocation.clear();
}
