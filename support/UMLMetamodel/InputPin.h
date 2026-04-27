///
/// @header UML::Actions::InputPin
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

#ifndef UML_ACTIONS_INPUTPIN
#define UML_ACTIONS_INPUTPIN

#include <Pin.h>
#include <ActionsEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>


namespace UML
{
namespace Actions
{

class InputPin :
  public virtual Pin
{
protected:
public:
	InputPin(void);
};

} // Actions
} // UML

#endif // UML_ACTIONS_INPUTPIN
