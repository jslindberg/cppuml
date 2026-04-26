///
/// @header UML::Deployments::DeployedArtifact
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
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