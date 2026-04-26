///
/// @header UML::Classification::RedefinableElement
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class RedefinableElement
///
/// @description
///
/// A RedefinableElement is an element that, when defined in the context of a Classifier, can be redefined more specifically or differently in the context of another Classifier that specializes (directly or indirectly) the context Classifier.
///
/// Rule:  redefinition_consistent
/// Description:
///	A redefining element must be consistent with each redefined element.
/// Body:
///	redefinedElement->forAll(re | re.isConsistentWith(self))
///
/// Rule:  non_leaf_redefinition
/// Description:
///	A RedefinableElement can only redefine non-leaf RedefinableElements.
/// Body:
///	redefinedElement->forAll(re | not re.isLeaf)
///
/// Rule:  redefinition_context_valid
/// Description:
///	At least one of the redefinition contexts of the redefining element must be a specialization of at least one of the redefinition contexts for each redefined element.
/// Body:
///	redefinedElement->forAll(re | self.isRedefinitionContextValid(re))
///

#include <RedefinableElement.h>

#include <RedefinableElement.h>
#include <Classifier.h>

UML::Classification::RedefinableElement::RedefinableElement(void) :
  _isLeaf(false)
{
}

bool UML::Classification::RedefinableElement::getIsLeaf(void) const
{
	return _isLeaf;
}

void UML::Classification::RedefinableElement::setIsLeaf(bool newIsLeaf)
{
	_isLeaf	= newIsLeaf;
}

void UML::Classification::RedefinableElement::clearIsLeaf(void)
{
	_isLeaf	= false;
}

const std::vector<std::shared_ptr<UML::Classification::RedefinableElement>> & UML::Classification::RedefinableElement::getRedefinedElement(void) const
{
	return _redefinedElement;
}

void UML::Classification::RedefinableElement::addRedefinedElement(std::shared_ptr<UML::Classification::RedefinableElement> newRedefinedElement)
{
	for (std::vector<std::shared_ptr<UML::Classification::RedefinableElement>>::iterator i = _redefinedElement.begin();
	  i != _redefinedElement.end();
	  i++)
		if (*i == newRedefinedElement)
			return;

	_redefinedElement.push_back(newRedefinedElement);
}

void UML::Classification::RedefinableElement::removeRedefinedElement(std::shared_ptr<UML::Classification::RedefinableElement> oldRedefinedElement)
{
	for (std::vector<std::shared_ptr<UML::Classification::RedefinableElement>>::iterator i = _redefinedElement.begin();
	  i != _redefinedElement.end();
	  i++)
		if (*i == oldRedefinedElement)
		{
			_redefinedElement.erase(i);
			return;
		}
}

void UML::Classification::RedefinableElement::clearRedefinedElement(void)
{
	_redefinedElement.clear();
}

const std::vector<std::shared_ptr<UML::Classification::Classifier>> & UML::Classification::RedefinableElement::getRedefinitionContext(void) const
{
	return _redefinitionContext;
}

void UML::Classification::RedefinableElement::addRedefinitionContext(std::shared_ptr<UML::Classification::Classifier> newRedefinitionContext)
{
	for (std::vector<std::shared_ptr<UML::Classification::Classifier>>::iterator i = _redefinitionContext.begin();
	  i != _redefinitionContext.end();
	  i++)
		if (*i == newRedefinitionContext)
			return;

	_redefinitionContext.push_back(newRedefinitionContext);
}

void UML::Classification::RedefinableElement::removeRedefinitionContext(std::shared_ptr<UML::Classification::Classifier> oldRedefinitionContext)
{
	for (std::vector<std::shared_ptr<UML::Classification::Classifier>>::iterator i = _redefinitionContext.begin();
	  i != _redefinitionContext.end();
	  i++)
		if (*i == oldRedefinitionContext)
		{
			_redefinitionContext.erase(i);
			return;
		}
}

void UML::Classification::RedefinableElement::clearRedefinitionContext(void)
{
	_redefinitionContext.clear();
}

bool UML::Classification::RedefinableElement::isConsistentWith(const std::shared_ptr<UML::Classification::RedefinableElement> & redefiningElement)
{
	//
	// Precondition:
	//	redefiningElement.isRedefinitionContextValid(self)
	//
	//
	// Behavior:
	//	result = (false)
	//
	//
	// Behavior:
	//	redefiningElement.isRedefinitionContextValid(self)
	//
	return 0;
}

bool UML::Classification::RedefinableElement::isRedefinitionContextValid(const std::shared_ptr<UML::Classification::RedefinableElement> & redefinedElement)
{
	//
	// Behavior:
	//	result = (redefinitionContext->exists(c | c.allParents()->includesAll(redefinedElement.redefinitionContext)))
	//
	return 0;
}
