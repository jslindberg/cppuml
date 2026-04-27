///
/// @header UML::Values::Observation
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
/// @class Observation
///
/// @description
///
/// Observation specifies a value determined by observing an event or events that occur relative to other model Elements.
///

#ifndef UML_VALUES_OBSERVATION
#define UML_VALUES_OBSERVATION

#include <PackageableElement.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>


namespace UML
{
namespace Values
{

class Observation :
  public virtual UML::CommonStructure::PackageableElement
{
protected:
public:
	Observation(void);
};

} // Values
} // UML

#endif // UML_VALUES_OBSERVATION
