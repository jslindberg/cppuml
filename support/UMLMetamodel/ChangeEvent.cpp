///
/// @header UML::CommonBehavior::ChangeEvent
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class ChangeEvent
///
/// @description
///
/// A ChangeEvent models a change in the system configuration that makes a condition true.
///

#include <ChangeEvent.h>

#include <ValueSpecification.h>

UML::CommonBehavior::ChangeEvent::ChangeEvent(void)
{
}

std::shared_ptr<UML::Values::ValueSpecification> UML::CommonBehavior::ChangeEvent::getChangeExpression(void) const
{
	return _changeExpression;
}

void UML::CommonBehavior::ChangeEvent::setChangeExpression(std::shared_ptr<UML::Values::ValueSpecification> newChangeExpression)
{
	_changeExpression	= newChangeExpression;

	addOwnedElement(newChangeExpression);
}

void UML::CommonBehavior::ChangeEvent::clearChangeExpression(void)
{
	removeOwnedElement(_changeExpression);

	_changeExpression.reset();
}
