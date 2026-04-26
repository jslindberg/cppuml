///
/// @header UML::Actions::TestIdentityAction
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class TestIdentityAction
///
/// @description
///
/// A TestIdentityAction is an Action that tests if two values are identical objects.
///
/// Rule:  multiplicity
/// Description:
///	The multiplicity of the InputPins is 1..1.
/// Body:
///	first.is(1,1) and second.is(1,1)
///
/// Rule:  no_type
/// Description:
///	The InputPins have no type.
/// Body:
///	first.type= null and second.type = null
///
/// Rule:  result_is_boolean
/// Description:
///	The type of the result OutputPin is Boolean. 
/// Body:
///	result.type=Boolean
///

#include <TestIdentityAction.h>

#include <InputPin.h>
#include <OutputPin.h>

UML::Actions::TestIdentityAction::TestIdentityAction(void)
{
}

std::shared_ptr<UML::Actions::InputPin> UML::Actions::TestIdentityAction::getFirst(void) const
{
	return _first;
}

void UML::Actions::TestIdentityAction::setFirst(std::shared_ptr<UML::Actions::InputPin> newFirst)
{
	_first	= newFirst;

	addInput(newFirst);
}

void UML::Actions::TestIdentityAction::clearFirst(void)
{
	removeInput(_first);

	_first.reset();
}

std::shared_ptr<UML::Actions::OutputPin> UML::Actions::TestIdentityAction::getResult(void) const
{
	return _result;
}

void UML::Actions::TestIdentityAction::setResult(std::shared_ptr<UML::Actions::OutputPin> newResult)
{
	_result	= newResult;

	addOutput(newResult);
}

void UML::Actions::TestIdentityAction::clearResult(void)
{
	removeOutput(_result);

	_result.reset();
}

std::shared_ptr<UML::Actions::InputPin> UML::Actions::TestIdentityAction::getSecond(void) const
{
	return _second;
}

void UML::Actions::TestIdentityAction::setSecond(std::shared_ptr<UML::Actions::InputPin> newSecond)
{
	_second	= newSecond;

	addInput(newSecond);
}

void UML::Actions::TestIdentityAction::clearSecond(void)
{
	removeInput(_second);

	_second.reset();
}
