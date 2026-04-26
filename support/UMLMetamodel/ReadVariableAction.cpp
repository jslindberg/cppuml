///
/// @header UML::Actions::ReadVariableAction
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class ReadVariableAction
///
/// @description
///
/// A ReadVariableAction is a VariableAction that retrieves the values of a Variable.
///
/// Rule:  type_and_ordering
/// Description:
///	The type and ordering of the result OutputPin are the same as the type and ordering of the variable.
/// Body:
///	result.type =variable.type and 
///	result.isOrdered = variable.isOrdered
///
/// Rule:  compatible_multiplicity
/// Description:
///	The multiplicity of the variable must be compatible with the multiplicity of the output pin.
/// Body:
///	variable.compatibleWith(result)
///

#include <ReadVariableAction.h>

#include <OutputPin.h>

UML::Actions::ReadVariableAction::ReadVariableAction(void)
{
}

std::shared_ptr<UML::Actions::OutputPin> UML::Actions::ReadVariableAction::getResult(void) const
{
	return _result;
}

void UML::Actions::ReadVariableAction::setResult(std::shared_ptr<UML::Actions::OutputPin> newResult)
{
	_result	= newResult;

	addOutput(newResult);
}

void UML::Actions::ReadVariableAction::clearResult(void)
{
	removeOutput(_result);

	_result.reset();
}
