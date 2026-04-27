///
/// @header UML::Interactions::ExecutionOccurrenceSpecification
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
/// @class ExecutionOccurrenceSpecification
///
/// @description
///
/// An ExecutionOccurrenceSpecification represents moments in time at which Actions or Behaviors start or finish.
///

#include <ExecutionOccurrenceSpecification.h>

#include <ExecutionSpecification.h>

UML::Interactions::ExecutionOccurrenceSpecification::ExecutionOccurrenceSpecification(void)
{
}

std::shared_ptr<UML::Interactions::ExecutionSpecification> UML::Interactions::ExecutionOccurrenceSpecification::getExecution(void) const
{
	return _execution;
}

void UML::Interactions::ExecutionOccurrenceSpecification::setExecution(std::shared_ptr<UML::Interactions::ExecutionSpecification> newExecution)
{
	_execution	= newExecution;
}

void UML::Interactions::ExecutionOccurrenceSpecification::clearExecution(void)
{
	_execution.reset();
}
