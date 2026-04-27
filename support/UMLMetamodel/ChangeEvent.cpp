///
/// @header UML::CommonBehavior::ChangeEvent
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
