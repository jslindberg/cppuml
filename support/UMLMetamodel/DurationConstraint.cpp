///
/// @header UML::Values::DurationConstraint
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
/// @class DurationConstraint
///
/// @description
///
/// A DurationConstraint is a Constraint that refers to a DurationInterval.
///
/// Rule:  first_event_multiplicity
/// Description:
///	The multiplicity of firstEvent must be 2 if the multiplicity of constrainedElement is 2. Otherwise the multiplicity of firstEvent is 0.
/// Body:
///	if (constrainedElement->size() = 2)
///	  then (firstEvent->size() = 2) else (firstEvent->size() = 0) 
///	endif
///
/// Rule:  has_one_or_two_constrainedElements
/// Description:
///	A DurationConstraint has either one or two constrainedElements.
/// Body:
///	constrainedElement->size() = 1 or constrainedElement->size()=2
///

#include <DurationConstraint.h>

#include <DurationInterval.h>

UML::Values::DurationConstraint::DurationConstraint(void)
{
}

const std::array<bool, 2> & UML::Values::DurationConstraint::getFirstEvent(void) const
{
	return _firstEvent;
}

void UML::Values::DurationConstraint::setFirstEvent(bool newFirstEvent, std::array<bool, 2>::size_type idx)
{
	if (idx < _firstEvent.size())
		_firstEvent[idx]	= newFirstEvent;
	else
		;// TODO:  throw exception
}

void UML::Values::DurationConstraint::removeFirstEvent(std::array<bool, 2>::size_type idx)
{
	if (idx < _firstEvent.size())
		_firstEvent[idx]	= false;
}

void UML::Values::DurationConstraint::clearFirstEvent(void)
{
	for (std::array<bool, 2>::size_type i = 0;
	  i < _firstEvent.size();
	  i++)
		_firstEvent[i]	= false;
}

std::shared_ptr<UML::Values::DurationInterval> UML::Values::DurationConstraint::getSpecificationRedefined1(void) const
{
	return std::dynamic_pointer_cast<UML::Values::DurationInterval>(getSpecification());
}

void UML::Values::DurationConstraint::setSpecificationRedefined1(std::shared_ptr<UML::Values::DurationInterval> newSpecification)
{
	UML::Values::IntervalConstraint::setSpecification(newSpecification);
}

void UML::Values::DurationConstraint::clearSpecificationRedefined1(void)
{
	UML::Values::IntervalConstraint::clearSpecification();
}
