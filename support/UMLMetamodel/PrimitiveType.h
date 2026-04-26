///
/// @header UML::SimpleClassifiers::PrimitiveType
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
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