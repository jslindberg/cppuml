///
/// @header UML::Activities::ControlFlow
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
/// @class ControlFlow
///
/// @description
///
/// A ControlFlow is an ActivityEdge traversed by control tokens or object tokens of control type, which are use to control the execution of ExecutableNodes.
///
/// Rule:  object_nodes
/// Description:
///	ControlFlows may not have ObjectNodes at either end, except for ObjectNodes with control type.
/// Body:
///	(source.oclIsKindOf(ObjectNode) implies source.oclAsType(ObjectNode).isControlType) and 
///	(target.oclIsKindOf(ObjectNode) implies target.oclAsType(ObjectNode).isControlType)
///

#ifndef UML_ACTIVITIES_CONTROLFLOW
#define UML_ACTIVITIES_CONTROLFLOW

#include <ActivityEdge.h>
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

class ControlFlow :
  public virtual ActivityEdge
{
protected:
public:
	ControlFlow(void);
};

} // Activities
} // UML

#endif // UML_ACTIVITIES_CONTROLFLOW
