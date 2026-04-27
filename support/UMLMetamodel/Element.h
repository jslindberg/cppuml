///
/// @header UML::CommonStructure::Element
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
/// @class Element
///
/// @description
///
/// An Element is a constituent of a model. As such, it has the capability of owning other Elements.
///
/// Rule:  has_owner
/// Description:
///	Elements that must be owned must have an owner.
/// Body:
///	mustBeOwned() implies owner->notEmpty()
///
/// Rule:  not_own_self
/// Description:
///	An element may not directly or indirectly own itself.
/// Body:
///	not allOwnedElements()->includes(self)
///

#ifndef UML_COMMONSTRUCTURE_ELEMENT
#define UML_COMMONSTRUCTURE_ELEMENT

#include <CommonStructureEnumerations.h>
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
	namespace CommonStructure
	{
		class Comment;
		class Element;
	}
}

namespace UML
{
namespace CommonStructure
{

class Element
{
protected:
	mutable std::vector<std::shared_ptr<UML::Packages::Stereotype>>	_stereotype;
	///
	/// @var stereotype
	/// @description
	/// Attribute stereotype has no special properties.
	///
	/// Metamodel extension of this element.  Currently implemented ad-hoc, with no formal profile description.
	///

	mutable std::vector<std::shared_ptr<UML::CommonStructure::Comment>>	_ownedComment;
	///
	/// @var ownedComment
	/// @description
	/// Attribute ownedComment has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// The Comments owned by this Element.
	///

	mutable std::vector<std::shared_ptr<UML::CommonStructure::Element>>	_ownedElement;
	///
	/// @var ownedElement
	/// @description
	/// Attribute ownedElement has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///   Derived Union
	///
	/// The Elements owned by this Element.
	///

	mutable std::shared_ptr<UML::CommonStructure::Element>	_owner;
	///
	/// @var owner
	/// @description
	/// Attribute owner has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///   Derived Union
	///
	/// The Element that owns this Element.
	///

public:
	Element(void);
	///
	/// @var stereotype
	/// @description
	/// Attribute stereotype has no special properties.
	///
	/// Metamodel extension of this element.  Currently implemented ad-hoc, with no formal profile description.
	///
	virtual const std::vector<std::shared_ptr<UML::Packages::Stereotype>> & 	getStereotype(void) const;

	virtual void	addStereotype(std::shared_ptr<UML::Packages::Stereotype> newStereotype);
	virtual void	removeStereotype(std::shared_ptr<UML::Packages::Stereotype> oldStereotype);
	virtual void	clearStereotype(void);

	///
	/// @var ownedComment
	/// @description
	/// Attribute ownedComment has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// The Comments owned by this Element.
	///
	virtual const std::vector<std::shared_ptr<UML::CommonStructure::Comment>> & 	getOwnedComment(void) const;

	virtual void	addOwnedComment(std::shared_ptr<UML::CommonStructure::Comment> newOwnedComment);
	virtual void	removeOwnedComment(std::shared_ptr<UML::CommonStructure::Comment> oldOwnedComment);
	virtual void	clearOwnedComment(void);

	///
	/// @var ownedElement
	/// @description
	/// Attribute ownedElement has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///   Derived Union
	///
	/// The Elements owned by this Element.
	///
	virtual const std::vector<std::shared_ptr<UML::CommonStructure::Element>> & 	getOwnedElement(void) const;

protected:
	virtual void	addOwnedElement(std::shared_ptr<UML::CommonStructure::Element> newOwnedElement);
	virtual void	removeOwnedElement(std::shared_ptr<UML::CommonStructure::Element> oldOwnedElement);
	virtual void	clearOwnedElement(void);
public:
	///
	/// @var owner
	/// @description
	/// Attribute owner has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///   Derived Union
	///
	/// The Element that owns this Element.
	///
	virtual std::shared_ptr<UML::CommonStructure::Element> 	getOwner(void) const;

protected:
	virtual void	setOwner(std::shared_ptr<UML::CommonStructure::Element> newOwner);
	virtual void	clearOwner(void);
public:

	///
	/// @method allOwnedElements
	/// @return std::vector<std::shared_ptr<UML::CommonStructure::Element>>
	/// @description
	///
	/// The query allOwnedElements() gives all of the direct and indirect ownedElements of an Element.
	///
	virtual std::vector<std::shared_ptr<UML::CommonStructure::Element>>	allOwnedElements(void);

	///
	/// @method mustBeOwned
	/// @return bool
	/// @description
	///
	/// The query mustBeOwned() indicates whether Elements of this type must have an owner. Subclasses of Element that do not require an owner must override this operation.
	///
	virtual bool	mustBeOwned(void);
};

} // CommonStructure
} // UML

#endif // UML_COMMONSTRUCTURE_ELEMENT
