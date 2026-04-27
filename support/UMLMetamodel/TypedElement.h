///
/// @header UML::CommonStructure::TypedElement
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
/// @class TypedElement
///
/// @description
///
/// A TypedElement is a NamedElement that may have a Type specified for it.
///

#ifndef UML_COMMONSTRUCTURE_TYPEDELEMENT
#define UML_COMMONSTRUCTURE_TYPEDELEMENT

#include <NamedElement.h>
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
		class Type;
	}
}

namespace UML
{
namespace CommonStructure
{

class TypedElement :
  public virtual NamedElement
{
protected:
	mutable std::shared_ptr<UML::CommonStructure::Type>	_type;
	///
	/// @var type
	/// @description
	/// Attribute type has no special properties.
	///
	/// The type of the TypedElement.
	///

public:
	TypedElement(void);
	///
	/// @var type
	/// @description
	/// Attribute type has no special properties.
	///
	/// The type of the TypedElement.
	///
	virtual std::shared_ptr<UML::CommonStructure::Type> 	getType(void) const;

	virtual void	setType(std::shared_ptr<UML::CommonStructure::Type> newType);
	virtual void	clearType(void);

};

} // CommonStructure
} // UML

#endif // UML_COMMONSTRUCTURE_TYPEDELEMENT
