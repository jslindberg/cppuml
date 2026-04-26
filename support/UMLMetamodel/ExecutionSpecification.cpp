///
/// @header UML::Interactions::ExecutionSpecification
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class ExecutionSpecification
///
/// @description
///
/// An ExecutionSpecification is a specification of the execution of a unit of Behavior or Action within the Lifeline. The duration of an ExecutionSpecification is represented by two OccurrenceSpecifications, the start OccurrenceSpecification and the finish OccurrenceSpecification.
///
/// Rule:  same_lifeline
/// Description:
///	The startEvent and the finishEvent must be on the same Lifeline.
/// Body:
///	start.covered = finish.covered
///

#include <ExecutionSpecification.h>

#include <OccurrenceSpecification.h>

UML::Interactions::ExecutionSpecification::ExecutionSpecification(void)
{
}

std::shared_ptr<UML::Interactions::OccurrenceSpecification> UML::Interactions::ExecutionSpecification::getFinish(void) const
{
	return _finish;
}

void UML::Interactions::ExecutionSpecification::setFinish(std::shared_ptr<UML::Interactions::OccurrenceSpecification> newFinish)
{
	_finish	= newFinish;
}

void UML::Interactions::ExecutionSpecification::clearFinish(void)
{
	_finish.reset();
}

std::shared_ptr<UML::Interactions::OccurrenceSpecification> UML::Interactions::ExecutionSpecification::getStart(void) const
{
	return _start;
}

void UML::Interactions::ExecutionSpecification::setStart(std::shared_ptr<UML::Interactions::OccurrenceSpecification> newStart)
{
	_start	= newStart;
}

void UML::Interactions::ExecutionSpecification::clearStart(void)
{
	_start.reset();
}
