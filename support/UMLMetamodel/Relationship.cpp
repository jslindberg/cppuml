///
/// @header UML::CommonStructure::Relationship
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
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
