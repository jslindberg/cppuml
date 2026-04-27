///
/// @header UML::Activities::ControlNode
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
/// @class ControlNode
///
/// @description
///
/// A ControlNode is an abstract ActivityNode that coordinates flows in an Activity.
///

#ifndef UML_ACTIVITIES_CONTROLNODE
#define UML_ACTIVITIES_CONTROLNODE

#include <ActivityNode.h>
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

class ControlNode :
  public virtual ActivityNode
{
protected:
public:
	ControlNode(void);
};

} // Activities
} // UML

#endif // UML_ACTIVITIES_CONTROLNODE
