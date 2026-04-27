///
/// @header UML::Actions::VariableAction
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
