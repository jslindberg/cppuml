///
/// @header UML::Values::IntervalConstraint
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
