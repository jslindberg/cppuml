///
/// @header UML::Deployments::DeployedArtifact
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
/// @class DeployedArtifact
///
/// @description
///
/// A deployed artifact is an artifact or artifact instance that has been deployed to a deployment target.
///

#ifndef UML_DEPLOYMENTS_DEPLOYEDARTIFACT
#define UML_DEPLOYMENTS_DEPLOYEDARTIFACT

#include <NamedElement.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>


namespace UML
{
namespace Deployments
{

class DeployedArtifact :
  public virtual UML::CommonStructure::NamedElement
{
protected:
public:
	DeployedArtifact(void);
};

} // Deployments
} // UML

#endif // UML_DEPLOYMENTS_DEPLOYEDARTIFACT
