///
/// @header UML::Values::Interval
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class Interval
///
/// @description
///
/// An Interval defines the range between two ValueSpecifications.
///

#include <Interval.h>

#include <ValueSpecification.h>

UML::Values::Interval::Interval(void)
{
}

std::shared_ptr<UML::Values::ValueSpecification> UML::Values::Interval::getMax(void) const
{
	return _max;
}

void UML::Values::Interval::setMax(std::shared_ptr<UML::Values::ValueSpecification> newMax)
{
	_max	= newMax;
}

void UML::Values::Interval::clearMax(void)
{
	_max.reset();
}

std::shared_ptr<UML::Values::ValueSpecification> UML::Values::Interval::getMin(void) const
{
	return _min;
}

void UML::Values::Interval::setMin(std::shared_ptr<UML::Values::ValueSpecification> newMin)
{
	_min	= newMin;
}

void UML::Values::Interval::clearMin(void)
{
	_min.reset();
}
