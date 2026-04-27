///
/// @header UML::Actions::ClearStructuralFeatureAction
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
/// @class ClearStructuralFeatureAction
///
/// @description
///
/// A ClearStructuralFeatureAction is a StructuralFeatureAction that removes all values of a StructuralFeature.
///
/// Rule:  type_of_result
/// Description:
///	The type of the result OutputPin is the same as the type of the inherited object InputPin.
/// Body:
///	result<>null implies result.type = object.type
///
/// Rule:  multiplicity_of_result
/// Description:
///	The multiplicity of the result OutputPin must be 1..1.
/// Body:
///	result<>null implies result.is(1,1)
///

#include <ClearStructuralFeatureAction.h>

#include <OutputPin.h>

UML::Actions::ClearStructuralFeatureAction::ClearStructuralFeatureAction(void)
{
}

std::shared_ptr<UML::Actions::OutputPin> UML::Actions::ClearStructuralFeatureAction::getResult(void) const
{
	return _result;
}

void UML::Actions::ClearStructuralFeatureAction::setResult(std::shared_ptr<UML::Actions::OutputPin> newResult)
{
	_result	= newResult;

	addOutput(newResult);
}

void UML::Actions::ClearStructuralFeatureAction::clearResult(void)
{
	removeOutput(_result);

	_result.reset();
}
