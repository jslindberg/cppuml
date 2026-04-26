///
/// @header UML::CommonStructure::Comment
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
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
