///
/// @header UML::Values::TimeInterval
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class TimeInterval
///
/// @description
///
/// A TimeInterval defines the range between two TimeExpressions.
///

#include <TimeInterval.h>

#include <TimeExpression.h>

UML::Values::TimeInterval::TimeInterval(void)
{
}

std::shared_ptr<UML::Values::TimeExpression> UML::Values::TimeInterval::getMaxRedefined(void) const
{
	return std::dynamic_pointer_cast<UML::Values::TimeExpression>(getMax());
}

void UML::Values::TimeInterval::setMaxRedefined(std::shared_ptr<UML::Values::TimeExpression> newMax)
{
	UML::Values::Interval::setMax(newMax);
}

void UML::Values::TimeInterval::clearMaxRedefined(void)
{
	UML::Values::Interval::clearMax();
}

std::shared_ptr<UML::Values::TimeExpression> UML::Values::TimeInterval::getMinRedefined(void) const
{
	return std::dynamic_pointer_cast<UML::Values::TimeExpression>(getMin());
}

void UML::Values::TimeInterval::setMinRedefined(std::shared_ptr<UML::Values::TimeExpression> newMin)
{
	UML::Values::Interval::setMin(newMin);
}

void UML::Values::TimeInterval::clearMinRedefined(void)
{
	UML::Values::Interval::clearMin();
}
