///
/// @header UML::Values::Interval
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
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