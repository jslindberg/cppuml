///
/// @header UML::Deployments::CommunicationPath
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class CommunicationPath
///
/// @description
///
/// A communication path is an association between two deployment targets, through which they are able to exchange signals and messages.
///
/// Rule:  association_ends
/// Description:
///	The association ends of a CommunicationPath are typed by DeploymentTargets.
/// Body:
///	endType->forAll (oclIsKindOf(DeploymentTarget))
///

#ifndef UML_DEPLOYMENTS_COMMUNICATIONPATH
#define UML_DEPLOYMENTS_COMMUNICATIONPATH

#include <Association.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>


namespace UML
{
namespace Deployments
{

class CommunicationPath :
  public virtual UML::StructuredClassifiers::Association
{
protected:
public:
	CommunicationPath(void);
};

} // Deployments
} // UML

#endif // UML_DEPLOYMENTS_COMMUNICATIONPATH