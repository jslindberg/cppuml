///
/// @header UML::Activities::FinalNode
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class FinalNode
///
/// @description
///
/// A FinalNode is an abstract ControlNode at which a flow in an Activity stops.
///
/// Rule:  no_outgoing_edges
/// Description:
///	A FinalNode has no outgoing ActivityEdges.
/// Body:
///	outgoing->isEmpty()
///

#include <FinalNode.h>


UML::Activities::FinalNode::FinalNode(void)
{
}
