///
/// @header UML::Values::Interval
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
