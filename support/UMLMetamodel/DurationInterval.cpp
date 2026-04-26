///
/// @header UML::Values::DurationInterval
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class DurationInterval
///
/// @description
///
/// A DurationInterval defines the range between two Durations.
///

#include <DurationInterval.h>

#include <Duration.h>

UML::Values::DurationInterval::DurationInterval(void)
{
}

std::shared_ptr<UML::Values::Duration> UML::Values::DurationInterval::getMaxRedefined(void) const
{
	return std::dynamic_pointer_cast<UML::Values::Duration>(getMax());
}

void UML::Values::DurationInterval::setMaxRedefined(std::shared_ptr<UML::Values::Duration> newMax)
{
	UML::Values::Interval::setMax(newMax);
}

void UML::Values::DurationInterval::clearMaxRedefined(void)
{
	UML::Values::Interval::clearMax();
}

std::shared_ptr<UML::Values::Duration> UML::Values::DurationInterval::getMinRedefined(void) const
{
	return std::dynamic_pointer_cast<UML::Values::Duration>(getMin());
}

void UML::Values::DurationInterval::setMinRedefined(std::shared_ptr<UML::Values::Duration> newMin)
{
	UML::Values::Interval::setMin(newMin);
}

void UML::Values::DurationInterval::clearMinRedefined(void)
{
	UML::Values::Interval::clearMin();
}
