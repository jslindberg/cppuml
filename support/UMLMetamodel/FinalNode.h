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

#ifndef UML_ACTIVITIES_FINALNODE
#define UML_ACTIVITIES_FINALNODE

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

class FinalNode :
  public virtual ControlNode
{
protected:
public:
	FinalNode(void);
};

} // Activities
} // UML

#endif // UML_ACTIVITIES_FINALNODE