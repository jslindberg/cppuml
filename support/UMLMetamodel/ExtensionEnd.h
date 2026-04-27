///
/// @header UML::Packages::ExtensionEnd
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
/// @class ExtensionEnd
///
/// @description
///
/// An extension end is used to tie an extension to a stereotype when extending a metaclass.
/// The default multiplicity of an extension end is 0..1.
///
/// Rule:  multiplicity
/// Description:
///	The multiplicity of ExtensionEnd is 0..1 or 1.
/// Body:
///	(lowerBound() = 0 or lowerBound() = 1) and upperBound() = 1
///
/// Rule:  aggregation
/// Description:
///	The aggregation of an ExtensionEnd is composite.
/// Body:
///	self.aggregation = AggregationKind::composite
///

#ifndef UML_PACKAGES_EXTENSIONEND
#define UML_PACKAGES_EXTENSIONEND

#include <Property.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace Packages
	{
		class Stereotype;
	}
}

namespace UML
{
namespace Packages
{

class ExtensionEnd :
  public virtual UML::Classification::Property
{
protected:
	// Redefinition:  long	_lower;
	///
	/// @var lower
	/// @description
	/// Attribute lower has the following properties:
	///   Redefines attribute UML::CommonStructure::MultiplicityElement::_lower
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///
	/// This redefinition changes the default multiplicity of association ends, since model elements are usually extended by 0 or 1 instance of the extension stereotype.
	///

	mutable std::shared_ptr<UML::Packages::Stereotype>	_type;
	///
	/// @var type
	/// @description
	/// Attribute type has the following properties:
	///   Redefines attribute UML::CommonStructure::TypedElement::_type
	///
	/// References the type of the ExtensionEnd. Note that this association restricts the possible types of an ExtensionEnd to only be Stereotypes.
	///

public:
	ExtensionEnd(void);
	///
	/// @var type
	/// @description
	/// Attribute type has the following properties:
	///   Redefines attribute UML::CommonStructure::TypedElement::_type
	///
	/// References the type of the ExtensionEnd. Note that this association restricts the possible types of an ExtensionEnd to only be Stereotypes.
	///
	virtual std::shared_ptr<UML::Packages::Stereotype> 	getTypeRedefined(void) const;

	virtual void	setTypeRedefined(std::shared_ptr<UML::Packages::Stereotype> newType);
	virtual void	clearTypeRedefined(void);


	///
	/// @method lowerBound
	/// @return long
	/// @description
	///
	/// The query lowerBound() returns the lower bound of the multiplicity as an Integer. This is a redefinition of the default lower bound, which normally, for MultiplicityElements, evaluates to 1 if empty.
	///
	virtual long	lowerBound(void);
};

} // Packages
} // UML

#endif // UML_PACKAGES_EXTENSIONEND
