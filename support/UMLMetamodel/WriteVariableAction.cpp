///
/// @header UML::Actions::WriteVariableAction
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class WriteVariableAction
///
/// @description
///
/// WriteVariableAction is an abstract class for VariableActions that change Variable values.
///
/// Rule:  value_type
/// Description:
///	The type of the value InputPin must conform to the type of the variable.
/// Body:
///	value <> null implies value.type.conformsTo(variable.type)
///
/// Rule:  multiplicity
/// Description:
///	The multiplicity of the value InputPin is 1..1.
/// Body:
///	value<>null implies value.is(1,1)
///

#include <WriteVariableAction.h>

#include <InputPin.h>

UML::Actions::WriteVariableAction::WriteVariableAction(void)
{
}

std::shared_ptr<UML::Actions::InputPin> UML::Actions::WriteVariableAction::getValue(void) const
{
	return _value;
}

void UML::Actions::WriteVariableAction::setValue(std::shared_ptr<UML::Actions::InputPin> newValue)
{
	_value	= newValue;

	addInput(newValue);
}

void UML::Actions::WriteVariableAction::clearValue(void)
{
	removeInput(_value);

	_value.reset();
}
