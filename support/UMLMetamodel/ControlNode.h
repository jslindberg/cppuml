///
/// @header UML::Activities::ControlNode
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class ControlNode
///
/// @description
///
/// A ControlNode is an abstract ActivityNode that coordinates flows in an Activity.
///

#ifndef UML_ACTIVITIES_CONTROLNODE
#define UML_ACTIVITIES_CONTROLNODE

#include <ActivityNode.h>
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

class ControlNode :
  public virtual ActivityNode
{
protected:
public:
	ControlNode(void);
};

} // Activities
} // UML

#endif // UML_ACTIVITIES_CONTROLNODE