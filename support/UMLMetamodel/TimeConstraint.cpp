///
/// @header UML::Values::TimeConstraint
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class TimeConstraint
///
/// @description
///
/// A TimeConstraint is a Constraint that refers to a TimeInterval.
///
/// Rule:  has_one_constrainedElement
/// Description:
///	A TimeConstraint has one constrainedElement.
/// Body:
///	constrainedElement->size() = 1
///

#include <TimeConstraint.h>

#include <TimeInterval.h>

UML::Values::TimeConstraint::TimeConstraint(void) :
  _firstEvent(false)
{
}

bool UML::Values::TimeConstraint::getFirstEvent(void) const
{
	return _firstEvent;
}

void UML::Values::TimeConstraint::setFirstEvent(bool newFirstEvent)
{
	_firstEvent	= newFirstEvent;
}

void UML::Values::TimeConstraint::clearFirstEvent(void)
{
	_firstEvent	= false;
}

std::shared_ptr<UML::Values::TimeInterval> UML::Values::TimeConstraint::getSpecificationRedefined1(void) const
{
	return std::dynamic_pointer_cast<UML::Values::TimeInterval>(getSpecification());
}

void UML::Values::TimeConstraint::setSpecificationRedefined1(std::shared_ptr<UML::Values::TimeInterval> newSpecification)
{
	UML::Values::IntervalConstraint::setSpecification(newSpecification);
}

void UML::Values::TimeConstraint::clearSpecificationRedefined1(void)
{
	UML::Values::IntervalConstraint::clearSpecification();
}
