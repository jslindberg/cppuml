///
/// @header UML::Activities::InitialNode
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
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