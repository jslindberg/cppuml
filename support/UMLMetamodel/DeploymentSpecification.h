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

#ifndef UML_DEPLOYMENTS_DEPLOYMENTSPECIFICATION
#define UML_DEPLOYMENTS_DEPLOYMENTSPECIFICATION

#include <Artifact.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace Deployments
	{
		class Deployment;
	}
}

namespace UML
{
namespace Deployments
{

class DeploymentSpecification :
  public virtual Artifact
{
protected:
	mutable std::shared_ptr<UML::Deployments::Deployment>	_deployment;
	///
	/// @var deployment
	/// @description
	/// Attribute deployment has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::owner
	///
	/// The deployment with which the DeploymentSpecification is associated.
	///

	std::string	_deploymentLocation;
	///
	/// @var deploymentLocation
	/// @description
	/// Attribute deploymentLocation has no special properties.
	///
	/// The location where an Artifact is deployed onto a Node. This is typically a 'directory' or 'memory address.'
	///

	std::string	_executionLocation;
	///
	/// @var executionLocation
	/// @description
	/// Attribute executionLocation has no special properties.
	///
	/// The location where a component Artifact executes. This may be a local or remote location.
	///

public:
	DeploymentSpecification(void);
	///
	/// @var deployment
	/// @description
	/// Attribute deployment has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::owner
	///
	/// The deployment with which the DeploymentSpecification is associated.
	///
	virtual std::shared_ptr<UML::Deployments::Deployment> 	getDeployment(void) const;

	virtual void	setDeployment(std::shared_ptr<UML::Deployments::Deployment> newDeployment);
	virtual void	clearDeployment(void);

	///
	/// @var deploymentLocation
	/// @description
	/// Attribute deploymentLocation has no special properties.
	///
	/// The location where an Artifact is deployed onto a Node. This is typically a 'directory' or 'memory address.'
	///
	virtual const std::string & 	getDeploymentLocation(void) const;

	virtual void	setDeploymentLocation(const std::string & newDeploymentLocation);
	virtual void	clearDeploymentLocation(void);

	///
	/// @var executionLocation
	/// @description
	/// Attribute executionLocation has no special properties.
	///
	/// The location where a component Artifact executes. This may be a local or remote location.
	///
	virtual const std::string & 	getExecutionLocation(void) const;

	virtual void	setExecutionLocation(const std::string & newExecutionLocation);
	virtual void	clearExecutionLocation(void);

};

} // Deployments
} // UML

#endif // UML_DEPLOYMENTS_DEPLOYMENTSPECIFICATION
