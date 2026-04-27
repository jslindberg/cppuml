///
/// @header UML::Actions::AddStructuralFeatureValueAction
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
/// @class AddStructuralFeatureValueAction
///
/// @description
///
/// An AddStructuralFeatureValueAction is a WriteStructuralFeatureAction for adding values to a StructuralFeature.
///
/// Rule:  required_value
/// Description:
///	A value InputPin is required.
/// Body:
///	value<>null
///
/// Rule:  insertAt_pin
/// Description:
///	AddStructuralFeatureActions adding a value to ordered StructuralFeatures must have a single InputPin for the insertion point with type UnlimitedNatural and multiplicity of 1..1 if isReplaceAll=false, and must have no Input Pin for the insertion point when the StructuralFeature is unordered.
/// Body:
///	if not structuralFeature.isOrdered then insertAt = null
///	else 
///	  not isReplaceAll implies
///	  	insertAt<>null and 
///	  	insertAt->forAll(type=UnlimitedNatural and is(1,1.oclAsType(UnlimitedNatural)))
///	endif
///

#include <AddStructuralFeatureValueAction.h>

#include <InputPin.h>

UML::Actions::AddStructuralFeatureValueAction::AddStructuralFeatureValueAction(void) :
  _isReplaceAll(false)
{
}

std::shared_ptr<UML::Actions::InputPin> UML::Actions::AddStructuralFeatureValueAction::getInsertAt(void) const
{
	return _insertAt;
}

void UML::Actions::AddStructuralFeatureValueAction::setInsertAt(std::shared_ptr<UML::Actions::InputPin> newInsertAt)
{
	_insertAt	= newInsertAt;

	addInput(newInsertAt);
}

void UML::Actions::AddStructuralFeatureValueAction::clearInsertAt(void)
{
	removeInput(_insertAt);

	_insertAt.reset();
}

bool UML::Actions::AddStructuralFeatureValueAction::getIsReplaceAll(void) const
{
	return _isReplaceAll;
}

void UML::Actions::AddStructuralFeatureValueAction::setIsReplaceAll(bool newIsReplaceAll)
{
	_isReplaceAll	= newIsReplaceAll;
}

void UML::Actions::AddStructuralFeatureValueAction::clearIsReplaceAll(void)
{
	_isReplaceAll	= false;
}
