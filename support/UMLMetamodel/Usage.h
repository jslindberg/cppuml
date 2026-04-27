///
/// @header UML::CommonStructure::Usage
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
/// @class Usage
///
/// @description
///
/// A Usage is a Dependency in which the client Element requires the supplier Element (or set of Elements) for its full implementation or operation.
///

#ifndef UML_COMMONSTRUCTURE_USAGE
#define UML_COMMONSTRUCTURE_USAGE

#include <Dependency.h>
#include <CommonStructureEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>


namespace UML
{
namespace CommonStructure
{

class Usage :
  public virtual Dependency
{
protected:
public:
	Usage(void);
};

} // CommonStructure
} // UML

#endif // UML_COMMONSTRUCTURE_USAGE
