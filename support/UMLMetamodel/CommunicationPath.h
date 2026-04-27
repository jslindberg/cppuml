///
/// @header UML::Deployments::CommunicationPath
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
