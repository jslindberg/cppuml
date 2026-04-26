///
/// @header UML::Activities::FlowFinalNode
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class FlowFinalNode
///
/// @description
///
/// A FlowFinalNode is a FinalNode that terminates a flow by consuming the tokens offered to it.
///

#ifndef UML_ACTIVITIES_FLOWFINALNODE
#define UML_ACTIVITIES_FLOWFINALNODE

#include <FinalNode.h>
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

class FlowFinalNode :
  public virtual FinalNode
{
protected:
public:
	FlowFinalNode(void);
};

} // Activities
} // UML

#endif // UML_ACTIVITIES_FLOWFINALNODE