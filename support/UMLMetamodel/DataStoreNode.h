///
/// @header UML::Activities::DataStoreNode
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class DataStoreNode
///
/// @description
///
/// A DataStoreNode is a CentralBufferNode for persistent data.
///

#ifndef UML_ACTIVITIES_DATASTORENODE
#define UML_ACTIVITIES_DATASTORENODE

#include <CentralBufferNode.h>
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

class DataStoreNode :
  public virtual CentralBufferNode
{
protected:
public:
	DataStoreNode(void);
};

} // Activities
} // UML

#endif // UML_ACTIVITIES_DATASTORENODE