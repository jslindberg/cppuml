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

#include <Relationship.h>

#include <Element.h>

UML::CommonStructure::Relationship::Relationship(void)
{
}

const std::vector<std::shared_ptr<UML::CommonStructure::Element>> & UML::CommonStructure::Relationship::getRelatedElement(void) const
{
	return _relatedElement;
}

void UML::CommonStructure::Relationship::addRelatedElement(std::shared_ptr<UML::CommonStructure::Element> newRelatedElement)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::Element>>::iterator i = _relatedElement.begin();
	  i != _relatedElement.end();
	  i++)
		if (*i == newRelatedElement)
			return;

	_relatedElement.push_back(newRelatedElement);
}

void UML::CommonStructure::Relationship::removeRelatedElement(std::shared_ptr<UML::CommonStructure::Element> oldRelatedElement)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::Element>>::iterator i = _relatedElement.begin();
	  i != _relatedElement.end();
	  i++)
		if (*i == oldRelatedElement)
		{
			_relatedElement.erase(i);
			return;
		}
}

void UML::CommonStructure::Relationship::clearRelatedElement(void)
{
	_relatedElement.clear();
}
