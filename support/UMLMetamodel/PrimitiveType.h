///
/// @header UML::SimpleClassifiers::PrimitiveType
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
/// @class PrimitiveType
///
/// @description
///
/// A PrimitiveType defines a predefined DataType, without any substructure. A PrimitiveType may have an algebra and operations defined outside of UML, for example, mathematically.
///

#ifndef UML_SIMPLECLASSIFIERS_PRIMITIVETYPE
#define UML_SIMPLECLASSIFIERS_PRIMITIVETYPE

#include <DataType.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>


namespace UML
{
namespace SimpleClassifiers
{

class PrimitiveType :
  public virtual DataType
{
protected:
public:
	PrimitiveType(void);
};

} // SimpleClassifiers
} // UML

#endif // UML_SIMPLECLASSIFIERS_PRIMITIVETYPE
