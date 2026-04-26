///
/// @header UML::Actions::OutputPin
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class OutputPin
///
/// @description
///
/// An OutputPin is a Pin that holds output values produced by an Action.
///
/// Rule:  incoming_edges_structured_only
/// Description:
///	An OutputPin may have incoming ActivityEdges only when it is owned by a StructuredActivityNode, and these edges must have sources contained (directly or indirectly) in the owning StructuredActivityNode.
/// Body:
///	incoming->notEmpty() implies
///		action<>null and
///		action.oclIsKindOf(StructuredActivityNode) and
///		action.oclAsType(StructuredActivityNode).allOwnedNodes()->includesAll(incoming.source)
///

#include <OutputPin.h>


UML::Actions::OutputPin::OutputPin(void)
{
}
