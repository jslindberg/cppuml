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

#ifndef UML_VALUES_INTERVAL
#define UML_VALUES_INTERVAL

#include <ValueSpecification.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace Values
	{
		class ValueSpecification;
	}
}

namespace UML
{
namespace Values
{

class Interval :
  public virtual ValueSpecification
{
protected:
	mutable std::shared_ptr<UML::Values::ValueSpecification>	_max;
	///
	/// @var max
	/// @description
	/// Attribute max has no special properties.
	///
	/// Refers to the ValueSpecification denoting the maximum value of the range.
	///

	mutable std::shared_ptr<UML::Values::ValueSpecification>	_min;
	///
	/// @var min
	/// @description
	/// Attribute min has no special properties.
	///
	/// Refers to the ValueSpecification denoting the minimum value of the range.
	///

public:
	Interval(void);
	///
	/// @var max
	/// @description
	/// Attribute max has no special properties.
	///
	/// Refers to the ValueSpecification denoting the maximum value of the range.
	///
	virtual std::shared_ptr<UML::Values::ValueSpecification> 	getMax(void) const;

	virtual void	setMax(std::shared_ptr<UML::Values::ValueSpecification> newMax);
	virtual void	clearMax(void);

	///
	/// @var min
	/// @description
	/// Attribute min has no special properties.
	///
	/// Refers to the ValueSpecification denoting the minimum value of the range.
	///
	virtual std::shared_ptr<UML::Values::ValueSpecification> 	getMin(void) const;

	virtual void	setMin(std::shared_ptr<UML::Values::ValueSpecification> newMin);
	virtual void	clearMin(void);

};

} // Values
} // UML

#endif // UML_VALUES_INTERVAL
