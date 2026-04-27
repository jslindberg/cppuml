///
/// @header UML::Values::TimeInterval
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
/// @class TimeInterval
///
/// @description
///
/// A TimeInterval defines the range between two TimeExpressions.
///

#ifndef UML_VALUES_TIMEINTERVAL
#define UML_VALUES_TIMEINTERVAL

#include <Interval.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace Values
	{
		class TimeExpression;
	}
}

namespace UML
{
namespace Values
{

class TimeInterval :
  public virtual Interval
{
protected:
	mutable std::shared_ptr<UML::Values::TimeExpression>	_max;
	///
	/// @var max
	/// @description
	/// Attribute max has the following properties:
	///   Redefines attribute UML::Values::Interval::_max
	///
	/// Refers to the TimeExpression denoting the maximum value of the range.
	///

	mutable std::shared_ptr<UML::Values::TimeExpression>	_min;
	///
	/// @var min
	/// @description
	/// Attribute min has the following properties:
	///   Redefines attribute UML::Values::Interval::_min
	///
	/// Refers to the TimeExpression denoting the minimum value of the range.
	///

public:
	TimeInterval(void);
	///
	/// @var max
	/// @description
	/// Attribute max has the following properties:
	///   Redefines attribute UML::Values::Interval::_max
	///
	/// Refers to the TimeExpression denoting the maximum value of the range.
	///
	virtual std::shared_ptr<UML::Values::TimeExpression> 	getMaxRedefined(void) const;

	virtual void	setMaxRedefined(std::shared_ptr<UML::Values::TimeExpression> newMax);
	virtual void	clearMaxRedefined(void);

	///
	/// @var min
	/// @description
	/// Attribute min has the following properties:
	///   Redefines attribute UML::Values::Interval::_min
	///
	/// Refers to the TimeExpression denoting the minimum value of the range.
	///
	virtual std::shared_ptr<UML::Values::TimeExpression> 	getMinRedefined(void) const;

	virtual void	setMinRedefined(std::shared_ptr<UML::Values::TimeExpression> newMin);
	virtual void	clearMinRedefined(void);

};

} // Values
} // UML

#endif // UML_VALUES_TIMEINTERVAL
