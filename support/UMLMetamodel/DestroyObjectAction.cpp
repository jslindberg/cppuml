///
/// @header UML::Actions::DestroyObjectAction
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
