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

#ifndef UML_VALUES_DURATIONCONSTRAINT
#define UML_VALUES_DURATIONCONSTRAINT

#include <IntervalConstraint.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace Values
	{
		class DurationInterval;
	}
}

namespace UML
{
namespace Values
{

class DurationConstraint :
  public virtual IntervalConstraint
{
protected:
	std::array<bool, 2>	_firstEvent;
	///
	/// @var firstEvent
	/// @description
	/// Attribute firstEvent has no special properties.
	///
	/// The value of firstEvent[i] is related to constrainedElement[i] (where i is 1 or 2). If firstEvent[i] is true, then the corresponding observation event is the first time instant the execution enters constrainedElement[i]. If firstEvent[i] is false, then the corresponding observation event is the last time instant the execution is within constrainedElement[i].
	///

	mutable std::shared_ptr<UML::Values::DurationInterval>	_specification;
	///
	/// @var specification
	/// @description
	/// Attribute specification has the following properties:
	///   Redefines attribute UML::Values::IntervalConstraint::_specification
	///
	/// The DurationInterval constraining the duration.
	///

public:
	DurationConstraint(void);
	///
	/// @var firstEvent
	/// @description
	/// Attribute firstEvent has no special properties.
	///
	/// The value of firstEvent[i] is related to constrainedElement[i] (where i is 1 or 2). If firstEvent[i] is true, then the corresponding observation event is the first time instant the execution enters constrainedElement[i]. If firstEvent[i] is false, then the corresponding observation event is the last time instant the execution is within constrainedElement[i].
	///
	virtual const std::array<bool, 2> & 	getFirstEvent(void) const;

	virtual void	setFirstEvent(bool newFirstEvent, std::array<bool, 2>::size_type idx);
	virtual void	removeFirstEvent(std::array<bool, 2>::size_type idx);
	virtual void	clearFirstEvent(void);

	///
	/// @var specification
	/// @description
	/// Attribute specification has the following properties:
	///   Redefines attribute UML::Values::IntervalConstraint::_specification
	///
	/// The DurationInterval constraining the duration.
	///
	virtual std::shared_ptr<UML::Values::DurationInterval> 	getSpecificationRedefined1(void) const;

	virtual void	setSpecificationRedefined1(std::shared_ptr<UML::Values::DurationInterval> newSpecification);
	virtual void	clearSpecificationRedefined1(void);

};

} // Values
} // UML

#endif // UML_VALUES_DURATIONCONSTRAINT
