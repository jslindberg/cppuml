///
/// @header UML::Actions::DestroyObjectAction
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class DestroyObjectAction
///
/// @description
///
/// A DestroyObjectAction is an Action that destroys objects.
///
/// Rule:  multiplicity
/// Description:
///	The multiplicity of the targe IinputPin is 1..1.
/// Body:
///	target.is(1,1)
///
/// Rule:  no_type
/// Description:
///	The target InputPin has no type.
/// Body:
///	target.type= null
///

#include <DestroyObjectAction.h>

#include <InputPin.h>

UML::Actions::DestroyObjectAction::DestroyObjectAction(void) :
  _isDestroyLinks(false),
  _isDestroyOwnedObjects(false)
{
}

bool UML::Actions::DestroyObjectAction::getIsDestroyLinks(void) const
{
	return _isDestroyLinks;
}

void UML::Actions::DestroyObjectAction::setIsDestroyLinks(bool newIsDestroyLinks)
{
	_isDestroyLinks	= newIsDestroyLinks;
}

void UML::Actions::DestroyObjectAction::clearIsDestroyLinks(void)
{
	_isDestroyLinks	= false;
}

bool UML::Actions::DestroyObjectAction::getIsDestroyOwnedObjects(void) const
{
	return _isDestroyOwnedObjects;
}

void UML::Actions::DestroyObjectAction::setIsDestroyOwnedObjects(bool newIsDestroyOwnedObjects)
{
	_isDestroyOwnedObjects	= newIsDestroyOwnedObjects;
}

void UML::Actions::DestroyObjectAction::clearIsDestroyOwnedObjects(void)
{
	_isDestroyOwnedObjects	= false;
}

std::shared_ptr<UML::Actions::InputPin> UML::Actions::DestroyObjectAction::getTarget(void) const
{
	return _target;
}

void UML::Actions::DestroyObjectAction::setTarget(std::shared_ptr<UML::Actions::InputPin> newTarget)
{
	_target	= newTarget;

	addInput(newTarget);
}

void UML::Actions::DestroyObjectAction::clearTarget(void)
{
	removeInput(_target);

	_target.reset();
}
