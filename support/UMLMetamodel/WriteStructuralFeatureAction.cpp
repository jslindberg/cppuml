///
/// @header UML::Actions::WriteStructuralFeatureAction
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
/// @class WriteStructuralFeatureAction
///
/// @description
///
/// WriteStructuralFeatureAction is an abstract class for StructuralFeatureActions that change StructuralFeature values.
///
/// Rule:  multiplicity_of_result
/// Description:
///	The multiplicity of the result OutputPin must be 1..1.
/// Body:
///	result <> null implies result.is(1,1)
///
/// Rule:  type_of_value
/// Description:
///	The type of the value InputPin must conform to the type of the structuralFeature.
/// Body:
///	value <> null implies value.type.conformsTo(structuralFeature.type)
///
/// Rule:  multiplicity_of_value
/// Description:
///	The multiplicity of the value InputPin is 1..1.
/// Body:
///	value<>null implies value.is(1,1)
///
/// Rule:  type_of_result
/// Description:
///	The type of the result OutputPin is the same as the type of the inherited object InputPin.
/// Body:
///	result <> null implies result.type = object.type
///

#include <WriteStructuralFeatureAction.h>

#include <OutputPin.h>
#include <InputPin.h>

UML::Actions::WriteStructuralFeatureAction::WriteStructuralFeatureAction(void)
{
}

std::shared_ptr<UML::Actions::OutputPin> UML::Actions::WriteStructuralFeatureAction::getResult(void) const
{
	return _result;
}

void UML::Actions::WriteStructuralFeatureAction::setResult(std::shared_ptr<UML::Actions::OutputPin> newResult)
{
	_result	= newResult;

	addOutput(newResult);
}

void UML::Actions::WriteStructuralFeatureAction::clearResult(void)
{
	removeOutput(_result);

	_result.reset();
}

std::shared_ptr<UML::Actions::InputPin> UML::Actions::WriteStructuralFeatureAction::getValue(void) const
{
	return _value;
}

void UML::Actions::WriteStructuralFeatureAction::setValue(std::shared_ptr<UML::Actions::InputPin> newValue)
{
	_value	= newValue;

	addInput(newValue);
}

void UML::Actions::WriteStructuralFeatureAction::clearValue(void)
{
	removeInput(_value);

	_value.reset();
}
