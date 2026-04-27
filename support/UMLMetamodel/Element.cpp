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

#include <Element.h>

#include <Stereotype.h>
#include <Comment.h>
#include <Element.h>

UML::CommonStructure::Element::Element(void)
{
}

const std::vector<std::shared_ptr<UML::Packages::Stereotype>> & UML::CommonStructure::Element::getStereotype(void) const
{
	return _stereotype;
}

void UML::CommonStructure::Element::addStereotype(std::shared_ptr<UML::Packages::Stereotype> newStereotype)
{
	for (std::vector<std::shared_ptr<UML::Packages::Stereotype>>::iterator i = _stereotype.begin();
	  i != _stereotype.end();
	  i++)
		if (*i == newStereotype)
			return;

	_stereotype.push_back(newStereotype);
}

void UML::CommonStructure::Element::removeStereotype(std::shared_ptr<UML::Packages::Stereotype> oldStereotype)
{
	for (std::vector<std::shared_ptr<UML::Packages::Stereotype>>::iterator i = _stereotype.begin();
	  i != _stereotype.end();
	  i++)
		if (*i == oldStereotype)
		{
			_stereotype.erase(i);
			return;
		}
}

void UML::CommonStructure::Element::clearStereotype(void)
{
	_stereotype.clear();
}

const std::vector<std::shared_ptr<UML::CommonStructure::Comment>> & UML::CommonStructure::Element::getOwnedComment(void) const
{
	return _ownedComment;
}

void UML::CommonStructure::Element::addOwnedComment(std::shared_ptr<UML::CommonStructure::Comment> newOwnedComment)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::Comment>>::iterator i = _ownedComment.begin();
	  i != _ownedComment.end();
	  i++)
		if (*i == newOwnedComment)
			return;

	_ownedComment.push_back(newOwnedComment);

	addOwnedElement(newOwnedComment);
}

void UML::CommonStructure::Element::removeOwnedComment(std::shared_ptr<UML::CommonStructure::Comment> oldOwnedComment)
{
	removeOwnedElement(oldOwnedComment);

	for (std::vector<std::shared_ptr<UML::CommonStructure::Comment>>::iterator i = _ownedComment.begin();
	  i != _ownedComment.end();
	  i++)
		if (*i == oldOwnedComment)
		{
			_ownedComment.erase(i);
			return;
		}
}

void UML::CommonStructure::Element::clearOwnedComment(void)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::Comment>>::iterator i = _ownedComment.begin();
	  i != _ownedComment.end();
	  i++)
	{
		removeOwnedElement(*i);
	}

	_ownedComment.clear();
}

const std::vector<std::shared_ptr<UML::CommonStructure::Element>> & UML::CommonStructure::Element::getOwnedElement(void) const
{
	return _ownedElement;
}

void UML::CommonStructure::Element::addOwnedElement(std::shared_ptr<UML::CommonStructure::Element> newOwnedElement)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::Element>>::iterator i = _ownedElement.begin();
	  i != _ownedElement.end();
	  i++)
		if (*i == newOwnedElement)
			return;

	_ownedElement.push_back(newOwnedElement);
}

void UML::CommonStructure::Element::removeOwnedElement(std::shared_ptr<UML::CommonStructure::Element> oldOwnedElement)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::Element>>::iterator i = _ownedElement.begin();
	  i != _ownedElement.end();
	  i++)
		if (*i == oldOwnedElement)
		{
			_ownedElement.erase(i);
			return;
		}
}

void UML::CommonStructure::Element::clearOwnedElement(void)
{
	_ownedElement.clear();
}

std::shared_ptr<UML::CommonStructure::Element> UML::CommonStructure::Element::getOwner(void) const
{
	return _owner;
}

void UML::CommonStructure::Element::setOwner(std::shared_ptr<UML::CommonStructure::Element> newOwner)
{
	_owner	= newOwner;
}

void UML::CommonStructure::Element::clearOwner(void)
{
	_owner.reset();
}

std::vector<std::shared_ptr<UML::CommonStructure::Element>> UML::CommonStructure::Element::allOwnedElements(void)
{
	//
	// Behavior:
	//	result = (ownedElement->union(ownedElement->collect(e | e.allOwnedElements()))->asSet())
	//
	return std::vector<std::shared_ptr<UML::CommonStructure::Element>>();
}

bool UML::CommonStructure::Element::mustBeOwned(void)
{
	//
	// Behavior:
	//	result = (true)
	//
	return 0;
}
