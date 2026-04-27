///
/// @header UML::CommonBehavior::Event
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// cppuml is free software: you can redistribute it and/or modify it under the
/// terms of the GNU Lesser General Public License as published by the Free
/// Software Foundation, either version 3 of the License, or (at your option)
/// any later version.
///
/// cppuml is distributed in the hope that it will be useful, but WITHOUT ANY
/// WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR
/// A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more
/// details.
///
/// You should have received a copy of the GNU Lesser General Public License
/// along with cppuml. If not, see <https://www.gnu.org/licenses/>.
///
/// @class Event
///
/// @description
///
/// An Event is the specification of some occurrence that may potentially trigger effects by an object.
///

#ifndef UML_COMMONBEHAVIOR_EVENT
#define UML_COMMONBEHAVIOR_EVENT

#include <PackageableElement.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>


namespace UML
{
namespace CommonBehavior
{

class Event :
  public virtual UML::CommonStructure::PackageableElement
{
protected:
public:
	Event(void);
};

} // CommonBehavior
} // UML

#endif // UML_COMMONBEHAVIOR_EVENT
