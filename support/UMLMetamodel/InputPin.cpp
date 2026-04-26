///
/// @header UML::Actions::InputPin
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class InputPin
///
/// @description
///
/// An InputPin is a Pin that holds input values to be consumed by an Action.
///
/// Rule:  outgoing_edges_structured_only
/// Description:
///	An InputPin may have outgoing ActivityEdges only when it is owned by a StructuredActivityNode, and these edges must target a node contained (directly or indirectly) in the owning StructuredActivityNode.
/// Body:
///	outgoing->notEmpty() implies
///		action<>null and
///		action.oclIsKindOf(StructuredActivityNode) and
///		action.oclAsType(StructuredActivityNode).allOwnedNodes()->includesAll(outgoing.target)
///

#include <InputPin.h>


UML::Actions::InputPin::InputPin(void)
{
}
