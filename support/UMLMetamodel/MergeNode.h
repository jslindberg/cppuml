///
/// @header UML::Activities::MergeNode
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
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