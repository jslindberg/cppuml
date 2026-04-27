///
/// @header UML::CommonStructure::Relationship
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
/// @class Relationship
///
/// @description
///
/// Relationship is an abstract concept that specifies some kind of relationship between Elements.
///

#ifndef UML_COMMONSTRUCTURE_RELATIONSHIP
#define UML_COMMONSTRUCTURE_RELATIONSHIP

#include <Element.h>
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
		class Element;
	}
}

namespace UML
{
namespace CommonStructure
{

class Relationship :
  public virtual Element
{
protected:
	mutable std::vector<std::shared_ptr<UML::CommonStructure::Element>>	_relatedElement;
	///
	/// @var relatedElement
	/// @description
	/// Attribute relatedElement has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///   Derived Union
	///
	/// Specifies the elements related by the Relationship.
	///

public:
	Relationship(void);
	///
	/// @var relatedElement
	/// @description
	/// Attribute relatedElement has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///   Derived Union
	///
	/// Specifies the elements related by the Relationship.
	///
	virtual const std::vector<std::shared_ptr<UML::CommonStructure::Element>> & 	getRelatedElement(void) const;

protected:
	virtual void	addRelatedElement(std::shared_ptr<UML::CommonStructure::Element> newRelatedElement);
	virtual void	removeRelatedElement(std::shared_ptr<UML::CommonStructure::Element> oldRelatedElement);
	virtual void	clearRelatedElement(void);
public:
};

} // CommonStructure
} // UML

#endif // UML_COMMONSTRUCTURE_RELATIONSHIP
