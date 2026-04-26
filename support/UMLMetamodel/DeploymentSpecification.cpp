///
/// @header UML::Deployments::DeploymentSpecification
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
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
