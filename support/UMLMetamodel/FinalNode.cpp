///
/// @header UML::Activities::FinalNode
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
