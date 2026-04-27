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

#ifndef UML_DEPLOYMENTS_DEPLOYMENT
#define UML_DEPLOYMENTS_DEPLOYMENT

#include <Dependency.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace Deployments
	{
		class DeploymentSpecification;
		class DeployedArtifact;
		class DeploymentTarget;
	}
}

namespace UML
{
namespace Deployments
{

class Deployment :
  public virtual UML::CommonStructure::Dependency
{
protected:
	mutable std::vector<std::shared_ptr<UML::Deployments::DeploymentSpecification>>	_configuration;
	///
	/// @var configuration
	/// @description
	/// Attribute configuration has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// The specification of properties that parameterize the deployment and execution of one or more Artifacts.
	///

	mutable std::vector<std::shared_ptr<UML::Deployments::DeployedArtifact>>	_deployedArtifact;
	///
	/// @var deployedArtifact
	/// @description
	/// Attribute deployedArtifact has the following properties:
	///   Subsets attribute UML::CommonStructure::Dependency::supplier
	///
	/// The Artifacts that are deployed onto a Node. This association specializes the supplier association.
	///

	mutable std::shared_ptr<UML::Deployments::DeploymentTarget>	_location;
	///
	/// @var location
	/// @description
	/// Attribute location has the following properties:
	///   Subsets attribute UML::CommonStructure::Dependency::client
	///   Subsets attribute UML::CommonStructure::Element::owner
	///
	/// The DeployedTarget which is the target of a Deployment.
	///

public:
	Deployment(void);
	///
	/// @var configuration
	/// @description
	/// Attribute configuration has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// The specification of properties that parameterize the deployment and execution of one or more Artifacts.
	///
	virtual const std::vector<std::shared_ptr<UML::Deployments::DeploymentSpecification>> & 	getConfiguration(void) const;

	virtual void	addConfiguration(std::shared_ptr<UML::Deployments::DeploymentSpecification> newConfiguration);
	virtual void	removeConfiguration(std::shared_ptr<UML::Deployments::DeploymentSpecification> oldConfiguration);
	virtual void	clearConfiguration(void);

	///
	/// @var deployedArtifact
	/// @description
	/// Attribute deployedArtifact has the following properties:
	///   Subsets attribute UML::CommonStructure::Dependency::supplier
	///
	/// The Artifacts that are deployed onto a Node. This association specializes the supplier association.
	///
	virtual const std::vector<std::shared_ptr<UML::Deployments::DeployedArtifact>> & 	getDeployedArtifact(void) const;

	virtual void	addDeployedArtifact(std::shared_ptr<UML::Deployments::DeployedArtifact> newDeployedArtifact);
	virtual void	removeDeployedArtifact(std::shared_ptr<UML::Deployments::DeployedArtifact> oldDeployedArtifact);
	virtual void	clearDeployedArtifact(void);

	///
	/// @var location
	/// @description
	/// Attribute location has the following properties:
	///   Subsets attribute UML::CommonStructure::Dependency::client
	///   Subsets attribute UML::CommonStructure::Element::owner
	///
	/// The DeployedTarget which is the target of a Deployment.
	///
	virtual std::shared_ptr<UML::Deployments::DeploymentTarget> 	getLocation(void) const;

	virtual void	setLocation(std::shared_ptr<UML::Deployments::DeploymentTarget> newLocation);
	virtual void	clearLocation(void);

};

} // Deployments
} // UML

#endif // UML_DEPLOYMENTS_DEPLOYMENT
