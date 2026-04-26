///
/// @header UML::Actions::ValueSpecificationAction
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class ValueSpecificationAction
///
/// @description
///
/// A ValueSpecificationAction is an Action that evaluates a ValueSpecification and provides a result.
///
/// Rule:  multiplicity
/// Description:
///	The multiplicity of the result OutputPin is 1..1
/// Body:
///	result.is(1,1)
///
/// Rule:  compatible_type
/// Description:
///	The type of the value ValueSpecification must conform to the type of the result OutputPin.
/// Body:
///	value.type.conformsTo(result.type)
///

#include <ValueSpecificationAction.h>

#include <OutputPin.h>
#include <ValueSpecification.h>

UML::Actions::ValueSpecificationAction::ValueSpecificationAction(void)
{
}

std::shared_ptr<UML::Actions::OutputPin> UML::Actions::ValueSpecificationAction::getResult(void) const
{
	return _result;
}

void UML::Actions::ValueSpecificationAction::setResult(std::shared_ptr<UML::Actions::OutputPin> newResult)
{
	_result	= newResult;

	addOutput(newResult);
}

void UML::Actions::ValueSpecificationAction::clearResult(void)
{
	removeOutput(_result);

	_result.reset();
}

std::shared_ptr<UML::Values::ValueSpecification> UML::Actions::ValueSpecificationAction::getValue(void) const
{
	return _value;
}

void UML::Actions::ValueSpecificationAction::setValue(std::shared_ptr<UML::Values::ValueSpecification> newValue)
{
	_value	= newValue;

	addOwnedElement(newValue);
}

void UML::Actions::ValueSpecificationAction::clearValue(void)
{
	removeOwnedElement(_value);

	_value.reset();
}
