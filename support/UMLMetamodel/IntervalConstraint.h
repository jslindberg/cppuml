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

#ifndef UML_VALUES_INTERVALCONSTRAINT
#define UML_VALUES_INTERVALCONSTRAINT

#include <Constraint.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace Values
	{
		class Interval;
	}
}

namespace UML
{
namespace Values
{

class IntervalConstraint :
  public virtual UML::CommonStructure::Constraint
{
protected:
	mutable std::shared_ptr<UML::Values::Interval>	_specification;
	///
	/// @var specification
	/// @description
	/// Attribute specification has the following properties:
	///   Redefines attribute UML::CommonStructure::Constraint::_specification
	///
	/// The Interval that specifies the condition of the IntervalConstraint.
	///

public:
	IntervalConstraint(void);
	///
	/// @var specification
	/// @description
	/// Attribute specification has the following properties:
	///   Redefines attribute UML::CommonStructure::Constraint::_specification
	///
	/// The Interval that specifies the condition of the IntervalConstraint.
	///
	virtual std::shared_ptr<UML::Values::Interval> 	getSpecificationRedefined(void) const;

	virtual void	setSpecificationRedefined(std::shared_ptr<UML::Values::Interval> newSpecification);
	virtual void	clearSpecificationRedefined(void);

};

} // Values
} // UML

#endif // UML_VALUES_INTERVALCONSTRAINT
