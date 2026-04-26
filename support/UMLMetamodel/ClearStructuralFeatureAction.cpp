///
/// @header UML::Actions::ClearStructuralFeatureAction
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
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
