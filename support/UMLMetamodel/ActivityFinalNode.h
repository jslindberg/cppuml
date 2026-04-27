///
/// @header UML::Activities::ActivityFinalNode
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
/// @class ActivityFinalNode
///
/// @description
///
/// An ActivityFinalNode is a FinalNode that terminates the execution of its owning Activity or StructuredActivityNode.
///

#ifndef UML_ACTIVITIES_ACTIVITYFINALNODE
#define UML_ACTIVITIES_ACTIVITYFINALNODE

#include <FinalNode.h>
#include <ActivitiesEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>


namespace UML
{
namespace Activities
{

class ActivityFinalNode :
  public virtual FinalNode
{
protected:
public:
	ActivityFinalNode(void);
};

} // Activities
} // UML

#endif // UML_ACTIVITIES_ACTIVITYFINALNODE
