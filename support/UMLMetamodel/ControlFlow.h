///
/// @header UML::Activities::ControlFlow
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class ControlFlow
///
/// @description
///
/// A ControlFlow is an ActivityEdge traversed by control tokens or object tokens of control type, which are use to control the execution of ExecutableNodes.
///
/// Rule:  object_nodes
/// Description:
///	ControlFlows may not have ObjectNodes at either end, except for ObjectNodes with control type.
/// Body:
///	(source.oclIsKindOf(ObjectNode) implies source.oclAsType(ObjectNode).isControlType) and 
///	(target.oclIsKindOf(ObjectNode) implies target.oclAsType(ObjectNode).isControlType)
///

#ifndef UML_ACTIVITIES_CONTROLFLOW
#define UML_ACTIVITIES_CONTROLFLOW

#include <ActivityEdge.h>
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

class ControlFlow :
  public virtual ActivityEdge
{
protected:
public:
	ControlFlow(void);
};

} // Activities
} // UML

#endif // UML_ACTIVITIES_CONTROLFLOW