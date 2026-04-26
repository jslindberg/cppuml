///
/// @header UML::Interactions::ExecutionOccurrenceSpecification
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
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
