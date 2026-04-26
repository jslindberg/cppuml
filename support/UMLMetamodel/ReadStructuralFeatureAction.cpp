///
/// @header UML::Actions::ReadStructuralFeatureAction
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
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
