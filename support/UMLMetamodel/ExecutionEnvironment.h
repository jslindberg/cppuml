///
/// @header UML::Deployments::ExecutionEnvironment
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class ExecutionEnvironment
///
/// @description
///
/// An execution environment is a node that offers an execution environment for specific types of components that are deployed on it in the form of executable artifacts.
///

#ifndef UML_DEPLOYMENTS_EXECUTIONENVIRONMENT
#define UML_DEPLOYMENTS_EXECUTIONENVIRONMENT

#include <Node.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>


namespace UML
{
namespace Deployments
{

class ExecutionEnvironment :
  public virtual Node
{
protected:
public:
	ExecutionEnvironment(void);
};

} // Deployments
} // UML

#endif // UML_DEPLOYMENTS_EXECUTIONENVIRONMENT