///
/// @header UML::Activities::ForkNode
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
/// @class ForkNode
///
/// @description
///
/// A ForkNode is a ControlNode that splits a flow into multiple concurrent flows.
///
/// Rule:  edges
/// Description:
///	The ActivityEdges incoming to and outgoing from a ForkNode must be either all ObjectFlows or all ControlFlows.
/// Body:
///	let allEdges : Set(ActivityEdge) = incoming->union(outgoing) in
///	allEdges->forAll(oclIsKindOf(ControlFlow)) or allEdges->forAll(oclIsKindOf(ObjectFlow))
///
/// Rule:  one_incoming_edge
/// Description:
///	A ForkNode has one incoming ActivityEdge.
/// Body:
///	incoming->size()=1
///

#ifndef UML_ACTIVITIES_FORKNODE
#define UML_ACTIVITIES_FORKNODE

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

class ForkNode :
  public virtual ControlNode
{
protected:
public:
	ForkNode(void);
};

} // Activities
} // UML

#endif // UML_ACTIVITIES_FORKNODE
