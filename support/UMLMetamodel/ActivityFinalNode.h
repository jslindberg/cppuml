///
/// @header UML::Activities::ActivityFinalNode
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class ActivityFinalNode
///
/// @description
///
/// An ActivityFinalNode is a FinalNode that terminates the execution of its owning Activity or StructuredActivityNode.
///

#ifndef UML_ACTIVITIES_ACTIVITYFINALNODE
#define UML_ACTIVITIES_ACTIVITYFINALNODE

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

class ActivityFinalNode :
  public virtual FinalNode
{
protected:
public:
	ActivityFinalNode(void);
};

} // Activities
} // UML

#endif // UML_ACTIVITIES_ACTIVITYFINALNODE