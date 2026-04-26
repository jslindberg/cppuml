///
/// @header UML::Values::IntervalConstraint
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class IntervalConstraint
///
/// @description
///
/// An IntervalConstraint is a Constraint that is specified by an Interval.
///

#include <IntervalConstraint.h>

#include <Interval.h>

UML::Values::IntervalConstraint::IntervalConstraint(void)
{
}

std::shared_ptr<UML::Values::Interval> UML::Values::IntervalConstraint::getSpecificationRedefined(void) const
{
	return std::dynamic_pointer_cast<UML::Values::Interval>(getSpecification());
}

void UML::Values::IntervalConstraint::setSpecificationRedefined(std::shared_ptr<UML::Values::Interval> newSpecification)
{
	UML::CommonStructure::Constraint::setSpecification(newSpecification);
}

void UML::Values::IntervalConstraint::clearSpecificationRedefined(void)
{
	UML::CommonStructure::Constraint::clearSpecification();
}
