///
/// @header UML::Activities::ForkNode
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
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

#include <ForkNode.h>


UML::Activities::ForkNode::ForkNode(void)
{
}
