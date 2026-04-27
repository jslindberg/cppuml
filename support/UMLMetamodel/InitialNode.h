///
/// @header UML::Activities::InitialNode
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
/// @class InitialNode
///
/// @description
///
/// An InitialNode is a ControlNode that offers a single control token when initially enabled.
///
/// Rule:  no_incoming_edges
/// Description:
///	An InitialNode has no incoming ActivityEdges.
/// Body:
///	incoming->isEmpty()
///
/// Rule:  control_edges
/// Description:
///	All the outgoing ActivityEdges from an InitialNode must be ControlFlows.
/// Body:
///	outgoing->forAll(oclIsKindOf(ControlFlow))
///

#ifndef UML_ACTIVITIES_INITIALNODE
#define UML_ACTIVITIES_INITIALNODE

#include <ControlNode.h>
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

class InitialNode :
  public virtual ControlNode
{
protected:
public:
	InitialNode(void);
};

} // Activities
} // UML

#endif // UML_ACTIVITIES_INITIALNODE
