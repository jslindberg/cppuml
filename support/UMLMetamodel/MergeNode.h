///
/// @header UML::Activities::MergeNode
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
/// @class MergeNode
///
/// @description
///
/// A merge node is a control node that brings together multiple alternate flows. It is not used to synchronize concurrent flows but to accept one among several alternate flows.
///
/// Rule:  one_outgoing_edge
/// Description:
///	A MergeNode has one outgoing ActivityEdge.
/// Body:
///	outgoing->size()=1
///
/// Rule:  edges
/// Description:
///	The ActivityEdges incoming to and outgoing from a MergeNode must be either all ObjectFlows or all ControlFlows.
/// Body:
///	let allEdges : Set(ActivityEdge) = incoming->union(outgoing) in
///	allEdges->forAll(oclIsKindOf(ControlFlow)) or allEdges->forAll(oclIsKindOf(ObjectFlow))
///

#ifndef UML_ACTIVITIES_MERGENODE
#define UML_ACTIVITIES_MERGENODE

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

class MergeNode :
  public virtual ControlNode
{
protected:
public:
	MergeNode(void);
};

} // Activities
} // UML

#endif // UML_ACTIVITIES_MERGENODE
