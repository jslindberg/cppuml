///
/// @header UML::CommonStructure::Comment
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
/// @class Comment
///
/// @description
///
/// A Comment is a textual annotation that can be attached to a set of Elements.
///

#include <Comment.h>

#include <Element.h>

UML::CommonStructure::Comment::Comment(void)
{
}

const std::vector<std::shared_ptr<UML::CommonStructure::Element>> & UML::CommonStructure::Comment::getAnnotatedElement(void) const
{
	return _annotatedElement;
}

void UML::CommonStructure::Comment::addAnnotatedElement(std::shared_ptr<UML::CommonStructure::Element> newAnnotatedElement)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::Element>>::iterator i = _annotatedElement.begin();
	  i != _annotatedElement.end();
	  i++)
		if (*i == newAnnotatedElement)
			return;

	_annotatedElement.push_back(newAnnotatedElement);
}

void UML::CommonStructure::Comment::removeAnnotatedElement(std::shared_ptr<UML::CommonStructure::Element> oldAnnotatedElement)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::Element>>::iterator i = _annotatedElement.begin();
	  i != _annotatedElement.end();
	  i++)
		if (*i == oldAnnotatedElement)
		{
			_annotatedElement.erase(i);
			return;
		}
}

void UML::CommonStructure::Comment::clearAnnotatedElement(void)
{
	_annotatedElement.clear();
}

const std::string & UML::CommonStructure::Comment::getBody(void) const
{
	return _body;
}

void UML::CommonStructure::Comment::setBody(const std::string & newBody)
{
	_body	= newBody;
}

void UML::CommonStructure::Comment::clearBody(void)
{
	_body.clear();
}
