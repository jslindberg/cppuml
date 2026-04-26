///
/// @header UML::Deployments::Device
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class Device
///
/// @description
///
/// A device is a physical computational resource with processing capability upon which artifacts may be deployed for execution. Devices may be complex (i.e., they may consist of other devices).
///

#ifndef UML_DEPLOYMENTS_DEVICE
#define UML_DEPLOYMENTS_DEVICE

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

class Device :
  public virtual Node
{
protected:
public:
	Device(void);
};

} // Deployments
} // UML

#endif // UML_DEPLOYMENTS_DEVICE