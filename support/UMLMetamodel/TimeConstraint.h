///
/// @header UML::Values::TimeConstraint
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

#ifndef UML_VALUES_TIMECONSTRAINT
#define UML_VALUES_TIMECONSTRAINT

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
		class TimeInterval;
	}
}

namespace UML
{
namespace Values
{

class TimeConstraint :
  public virtual IntervalConstraint
{
protected:
	bool	_firstEvent;
	///
	/// @var firstEvent
	/// @description
	/// Attribute firstEvent has no special properties.
	///
	/// The value of firstEvent is related to the constrainedElement. If firstEvent is true, then the corresponding observation event is the first time instant the execution enters the constrainedElement. If firstEvent is false, then the corresponding observation event is the last time instant the execution is within the constrainedElement.
	///

	mutable std::shared_ptr<UML::Values::TimeInterval>	_specification;
	///
	/// @var specification
	/// @description
	/// Attribute specification has the following properties:
	///   Redefines attribute UML::Values::IntervalConstraint::_specification
	///
	/// TheTimeInterval constraining the duration.
	///

public:
	TimeConstraint(void);
	///
	/// @var firstEvent
	/// @description
	/// Attribute firstEvent has no special properties.
	///
	/// The value of firstEvent is related to the constrainedElement. If firstEvent is true, then the corresponding observation event is the first time instant the execution enters the constrainedElement. If firstEvent is false, then the corresponding observation event is the last time instant the execution is within the constrainedElement.
	///
	virtual bool 	getFirstEvent(void) const;

	virtual void	setFirstEvent(bool newFirstEvent);
	virtual void	clearFirstEvent(void);

	///
	/// @var specification
	/// @description
	/// Attribute specification has the following properties:
	///   Redefines attribute UML::Values::IntervalConstraint::_specification
	///
	/// TheTimeInterval constraining the duration.
	///
	virtual std::shared_ptr<UML::Values::TimeInterval> 	getSpecificationRedefined1(void) const;

	virtual void	setSpecificationRedefined1(std::shared_ptr<UML::Values::TimeInterval> newSpecification);
	virtual void	clearSpecificationRedefined1(void);

};

} // Values
} // UML

#endif // UML_VALUES_TIMECONSTRAINT
