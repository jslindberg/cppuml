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

#ifndef UML_DEPLOYMENTS_DEPLOYMENTTARGET
#define UML_DEPLOYMENTS_DEPLOYMENTTARGET

#include <NamedElement.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace CommonStructure
	{
		class PackageableElement;
	}
	namespace Deployments
	{
		class Deployment;
	}
}

namespace UML
{
namespace Deployments
{

class DeploymentTarget :
  public virtual UML::CommonStructure::NamedElement
{
protected:
	mutable std::vector<std::shared_ptr<UML::CommonStructure::PackageableElement>>	_deployedElement;
	///
	/// @var deployedElement
	/// @description
	/// Attribute deployedElement has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///
	/// The set of elements that are manifested in an Artifact that is involved in Deployment to a DeploymentTarget.
	///

	mutable std::vector<std::shared_ptr<UML::Deployments::Deployment>>	_deployment;
	///
	/// @var deployment
	/// @description
	/// Attribute deployment has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///   Subsets attribute UML::CommonStructure::NamedElement::clientDependency
	///
	/// The set of Deployments for a DeploymentTarget.
	///

public:
	DeploymentTarget(void);
	///
	/// @var deployedElement
	/// @description
	/// Attribute deployedElement has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///
	/// The set of elements that are manifested in an Artifact that is involved in Deployment to a DeploymentTarget.
	///
	virtual const std::vector<std::shared_ptr<UML::CommonStructure::PackageableElement>> & 	getDeployedElement(void) const;

protected:
	virtual void	addDeployedElement(std::shared_ptr<UML::CommonStructure::PackageableElement> newDeployedElement);
	virtual void	removeDeployedElement(std::shared_ptr<UML::CommonStructure::PackageableElement> oldDeployedElement);
	virtual void	clearDeployedElement(void);
public:
	///
	/// @var deployment
	/// @description
	/// Attribute deployment has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///   Subsets attribute UML::CommonStructure::NamedElement::clientDependency
	///
	/// The set of Deployments for a DeploymentTarget.
	///
	virtual const std::vector<std::shared_ptr<UML::Deployments::Deployment>> & 	getDeployment(void) const;

	virtual void	addDeployment(std::shared_ptr<UML::Deployments::Deployment> newDeployment);
	virtual void	removeDeployment(std::shared_ptr<UML::Deployments::Deployment> oldDeployment);
	virtual void	clearDeployment(void);


	///
	/// @method deployedElement
	/// @return std::vector<std::shared_ptr<UML::CommonStructure::PackageableElement>>
	/// @description
	///
	/// Derivation for DeploymentTarget::/deployedElement
	///
	virtual std::vector<std::shared_ptr<UML::CommonStructure::PackageableElement>>	deployedElement(void);
};

} // Deployments
} // UML

#endif // UML_DEPLOYMENTS_DEPLOYMENTTARGET
