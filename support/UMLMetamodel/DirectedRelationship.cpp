///
/// @header UML::CommonStructure::DirectedRelationship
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
/// @class DirectedRelationship
///
/// @description
///
/// A DirectedRelationship represents a relationship between a collection of source model Elements and a collection of target model Elements.
///

#include <DirectedRelationship.h>

#include <Element.h>

UML::CommonStructure::DirectedRelationship::DirectedRelationship(void)
{
}

const std::vector<std::shared_ptr<UML::CommonStructure::Element>> & UML::CommonStructure::DirectedRelationship::getSource(void) const
{
	return _source;
}

void UML::CommonStructure::DirectedRelationship::addSource(std::shared_ptr<UML::CommonStructure::Element> newSource)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::Element>>::iterator i = _source.begin();
	  i != _source.end();
	  i++)
		if (*i == newSource)
			return;

	_source.push_back(newSource);

	addRelatedElement(newSource);
}

void UML::CommonStructure::DirectedRelationship::removeSource(std::shared_ptr<UML::CommonStructure::Element> oldSource)
{
	removeRelatedElement(oldSource);

	for (std::vector<std::shared_ptr<UML::CommonStructure::Element>>::iterator i = _source.begin();
	  i != _source.end();
	  i++)
		if (*i == oldSource)
		{
			_source.erase(i);
			return;
		}
}

void UML::CommonStructure::DirectedRelationship::clearSource(void)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::Element>>::iterator i = _source.begin();
	  i != _source.end();
	  i++)
	{
		removeRelatedElement(*i);
	}

	_source.clear();
}

const std::vector<std::shared_ptr<UML::CommonStructure::Element>> & UML::CommonStructure::DirectedRelationship::getTarget(void) const
{
	return _target;
}

void UML::CommonStructure::DirectedRelationship::addTarget(std::shared_ptr<UML::CommonStructure::Element> newTarget)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::Element>>::iterator i = _target.begin();
	  i != _target.end();
	  i++)
		if (*i == newTarget)
			return;

	_target.push_back(newTarget);

	addRelatedElement(newTarget);
}

void UML::CommonStructure::DirectedRelationship::removeTarget(std::shared_ptr<UML::CommonStructure::Element> oldTarget)
{
	removeRelatedElement(oldTarget);

	for (std::vector<std::shared_ptr<UML::CommonStructure::Element>>::iterator i = _target.begin();
	  i != _target.end();
	  i++)
		if (*i == oldTarget)
		{
			_target.erase(i);
			return;
		}
}

void UML::CommonStructure::DirectedRelationship::clearTarget(void)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::Element>>::iterator i = _target.begin();
	  i != _target.end();
	  i++)
	{
		removeRelatedElement(*i);
	}

	_target.clear();
}
