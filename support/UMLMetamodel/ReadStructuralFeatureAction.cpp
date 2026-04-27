///
/// @header UML::Actions::ReadStructuralFeatureAction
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
/// @class ReadStructuralFeatureAction
///
/// @description
///
/// A ReadStructuralFeatureAction is a StructuralFeatureAction that retrieves the values of a StructuralFeature.
///
/// Rule:  multiplicity
/// Description:
///	The multiplicity of the StructuralFeature must be compatible with the multiplicity of the result OutputPin.
/// Body:
///	structuralFeature.compatibleWith(result)
///
/// Rule:  type_and_ordering
/// Description:
///	The type and ordering of the result OutputPin are the same as the type and ordering of the StructuralFeature.
/// Body:
///	result.type =structuralFeature.type and 
///	result.isOrdered = structuralFeature.isOrdered
///

#include <ReadStructuralFeatureAction.h>

#include <OutputPin.h>

UML::Actions::ReadStructuralFeatureAction::ReadStructuralFeatureAction(void)
{
}

std::shared_ptr<UML::Actions::OutputPin> UML::Actions::ReadStructuralFeatureAction::getResult(void) const
{
	return _result;
}

void UML::Actions::ReadStructuralFeatureAction::setResult(std::shared_ptr<UML::Actions::OutputPin> newResult)
{
	_result	= newResult;

	addOutput(newResult);
}

void UML::Actions::ReadStructuralFeatureAction::clearResult(void)
{
	removeOutput(_result);

	_result.reset();
}
