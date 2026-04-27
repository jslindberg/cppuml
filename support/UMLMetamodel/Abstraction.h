///
/// @header UML::CommonStructure::Abstraction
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
/// @class Abstraction
///
/// @description
///
/// An Abstraction is a Relationship that relates two Elements or sets of Elements that represent the same concept at different levels of abstraction or from different viewpoints.
///

#ifndef UML_COMMONSTRUCTURE_ABSTRACTION
#define UML_COMMONSTRUCTURE_ABSTRACTION

#include <Dependency.h>
#include <CommonStructureEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

template <typename T> class Temp { T t; float u; };

namespace UML
{
	namespace Values
	{
		class OpaqueExpression;
	}
}

// A comment
namespace UML
{
namespace CommonStructure // Another comment
{

class Abstraction :
  public virtual Dependency
{
template <typename T> class Temp2 { T t; int u; };
int a;
double b;
char c;
protected:
	mutable std::shared_ptr<UML::Values::OpaqueExpression>	_mapping;
	///
	/// @var mapping
	/// @description
	/// Attribute mapping has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// An OpaqueExpression that states the abstraction relationship between the supplier(s) and the client(s). In some cases, such as derivation, it is usually formal and unidirectional; in other cases, such as trace, it is usually informal and bidirectional. The mapping expression is optional and may be omitted if the precise relationship between the Elements is not specified.
	///

public:
	Abstraction(void);
	///
	/// @var mapping
	/// @description
	/// Attribute mapping has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// An OpaqueExpression that states the abstraction relationship between the supplier(s) and the client(s). In some cases, such as derivation, it is usually formal and unidirectional; in other cases, such as trace, it is usually informal and bidirectional. The mapping expression is optional and may be omitted if the precise relationship between the Elements is not specified.
	///
	virtual std::shared_ptr<UML::Values::OpaqueExpression> 	getMapping(void) const;

	virtual void	setMapping(std::shared_ptr<UML::Values::OpaqueExpression> newMapping);
	virtual void	clearMapping(void);

};

} // CommonStructure
} // UML

#endif // UML_COMMONSTRUCTURE_ABSTRACTION
