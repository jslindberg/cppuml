///
/// @header UML::Actions::RemoveStructuralFeatureValueAction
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
/// @class RemoveStructuralFeatureValueAction
///
/// @description
///
/// A RemoveStructuralFeatureValueAction is a WriteStructuralFeatureAction that removes values from a StructuralFeature.
///
/// Rule:  removeAt_and_value
/// Description:
///	RemoveStructuralFeatureValueActions removing a value from ordered, non-unique StructuralFeatures must have a single removeAt InputPin and no value InputPin, if isRemoveDuplicates is false. The removeAt InputPin must be of type Unlimited Natural with multiplicity 1..1. Otherwise, the Action has a value InputPin and no removeAt InputPin.
/// Body:
///	if structuralFeature.isOrdered and not structuralFeature.isUnique and  not isRemoveDuplicates then
///	  value = null and
///	  removeAt <> null and
///	  removeAt.type = UnlimitedNatural and
///	  removeAt.is(1,1)
///	else
///	  removeAt = null and value <> null
///	endif
///

#include <RemoveStructuralFeatureValueAction.h>

#include <InputPin.h>

UML::Actions::RemoveStructuralFeatureValueAction::RemoveStructuralFeatureValueAction(void) :
  _isRemoveDuplicates(false)
{
}

bool UML::Actions::RemoveStructuralFeatureValueAction::getIsRemoveDuplicates(void) const
{
	return _isRemoveDuplicates;
}

void UML::Actions::RemoveStructuralFeatureValueAction::setIsRemoveDuplicates(bool newIsRemoveDuplicates)
{
	_isRemoveDuplicates	= newIsRemoveDuplicates;
}

void UML::Actions::RemoveStructuralFeatureValueAction::clearIsRemoveDuplicates(void)
{
	_isRemoveDuplicates	= false;
}

std::shared_ptr<UML::Actions::InputPin> UML::Actions::RemoveStructuralFeatureValueAction::getRemoveAt(void) const
{
	return _removeAt;
}

void UML::Actions::RemoveStructuralFeatureValueAction::setRemoveAt(std::shared_ptr<UML::Actions::InputPin> newRemoveAt)
{
	_removeAt	= newRemoveAt;

	addInput(newRemoveAt);
}

void UML::Actions::RemoveStructuralFeatureValueAction::clearRemoveAt(void)
{
	removeInput(_removeAt);

	_removeAt.reset();
}
