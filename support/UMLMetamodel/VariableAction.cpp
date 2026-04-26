///
/// @header UML::Actions::VariableAction
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class VariableAction
///
/// @description
///
/// VariableAction is an abstract class for Actions that operate on a specified Variable.
///
/// Rule:  scope_of_variable
/// Description:
///	The VariableAction must be in the scope of the variable.
/// Body:
///	variable.isAccessibleBy(self)
///

#include <VariableAction.h>

#include <Variable.h>

UML::Actions::VariableAction::VariableAction(void)
{
}

std::shared_ptr<UML::Activities::Variable> UML::Actions::VariableAction::getVariable(void) const
{
	return _variable;
}

void UML::Actions::VariableAction::setVariable(std::shared_ptr<UML::Activities::Variable> newVariable)
{
	_variable	= newVariable;
}

void UML::Actions::VariableAction::clearVariable(void)
{
	_variable.reset();
}
