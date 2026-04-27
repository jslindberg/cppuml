///
/// @header UML::Actions::RemoveVariableValueAction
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
/// @class RemoveVariableValueAction
///
/// @description
///
/// A RemoveVariableValueAction is a WriteVariableAction that removes values from a Variables.
///
/// Rule:  removeAt_and_value
/// Description:
///	ReadVariableActions removing a value from ordered, non-unique Variables must have a single removeAt InputPin and no value InputPin, if isRemoveDuplicates is false. The removeAt InputPin must be of type Unlimited Natural with multiplicity 1..1. Otherwise, the Action has a value InputPin and no removeAt InputPin.
/// Body:
///	if  variable.isOrdered and not variable.isUnique and not isRemoveDuplicates then 
///	  value = null and
///	  removeAt <> null and
///	  removeAt.type = UnlimitedNatural and
///	  removeAt.is(1,1)
///	else
///	  removeAt = null and value <> null
///	endif
///

#include <RemoveVariableValueAction.h>

#include <InputPin.h>

UML::Actions::RemoveVariableValueAction::RemoveVariableValueAction(void) :
  _isRemoveDuplicates(false)
{
}

bool UML::Actions::RemoveVariableValueAction::getIsRemoveDuplicates(void) const
{
	return _isRemoveDuplicates;
}

void UML::Actions::RemoveVariableValueAction::setIsRemoveDuplicates(bool newIsRemoveDuplicates)
{
	_isRemoveDuplicates	= newIsRemoveDuplicates;
}

void UML::Actions::RemoveVariableValueAction::clearIsRemoveDuplicates(void)
{
	_isRemoveDuplicates	= false;
}

std::shared_ptr<UML::Actions::InputPin> UML::Actions::RemoveVariableValueAction::getRemoveAt(void) const
{
	return _removeAt;
}

void UML::Actions::RemoveVariableValueAction::setRemoveAt(std::shared_ptr<UML::Actions::InputPin> newRemoveAt)
{
	_removeAt	= newRemoveAt;

	addInput(newRemoveAt);
}

void UML::Actions::RemoveVariableValueAction::clearRemoveAt(void)
{
	removeInput(_removeAt);

	_removeAt.reset();
}
