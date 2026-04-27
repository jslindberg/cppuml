///
/// @header UML::Values::DurationInterval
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
/// @class DurationInterval
///
/// @description
///
/// A DurationInterval defines the range between two Durations.
///

#ifndef UML_VALUES_DURATIONINTERVAL
#define UML_VALUES_DURATIONINTERVAL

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
		class Duration;
	}
}

namespace UML
{
namespace Values
{

class DurationInterval :
  public virtual Interval
{
protected:
	mutable std::shared_ptr<UML::Values::Duration>	_max;
	///
	/// @var max
	/// @description
	/// Attribute max has the following properties:
	///   Redefines attribute UML::Values::Interval::_max
	///
	/// Refers to the Duration denoting the maximum value of the range.
	///

	mutable std::shared_ptr<UML::Values::Duration>	_min;
	///
	/// @var min
	/// @description
	/// Attribute min has the following properties:
	///   Redefines attribute UML::Values::Interval::_min
	///
	/// Refers to the Duration denoting the minimum value of the range.
	///

public:
	DurationInterval(void);
	///
	/// @var max
	/// @description
	/// Attribute max has the following properties:
	///   Redefines attribute UML::Values::Interval::_max
	///
	/// Refers to the Duration denoting the maximum value of the range.
	///
	virtual std::shared_ptr<UML::Values::Duration> 	getMaxRedefined(void) const;

	virtual void	setMaxRedefined(std::shared_ptr<UML::Values::Duration> newMax);
	virtual void	clearMaxRedefined(void);

	///
	/// @var min
	/// @description
	/// Attribute min has the following properties:
	///   Redefines attribute UML::Values::Interval::_min
	///
	/// Refers to the Duration denoting the minimum value of the range.
	///
	virtual std::shared_ptr<UML::Values::Duration> 	getMinRedefined(void) const;

	virtual void	setMinRedefined(std::shared_ptr<UML::Values::Duration> newMin);
	virtual void	clearMinRedefined(void);

};

} // Values
} // UML

#endif // UML_VALUES_DURATIONINTERVAL
