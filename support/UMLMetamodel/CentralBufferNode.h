///
/// @header UML::Activities::CentralBufferNode
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class CentralBufferNode
///
/// @description
///
/// A CentralBufferNode is an ObjectNode for managing flows from multiple sources and targets.
///

#ifndef UML_ACTIVITIES_CENTRALBUFFERNODE
#define UML_ACTIVITIES_CENTRALBUFFERNODE

#include <ObjectNode.h>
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

class CentralBufferNode :
  public virtual ObjectNode
{
protected:
public:
	CentralBufferNode(void);
};

} // Activities
} // UML

#endif // UML_ACTIVITIES_CENTRALBUFFERNODE