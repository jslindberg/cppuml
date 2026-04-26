///
/// @header UML::CommonBehavior::TimeEvent
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class TimeEvent
///
/// @description
///
/// A TimeEvent is an Event that occurs at a specific point in time.
///
/// Rule:  when_non_negative
/// Description:
///	The ValueSpecification when must return a non-negative Integer.
/// Body:
///	when.integerValue() >= 0
///

#ifndef UML_COMMONBEHAVIOR_TIMEEVENT
#define UML_COMMONBEHAVIOR_TIMEEVENT

#include <Event.h>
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
namespace CommonBehavior
{

class TimeEvent :
  public virtual Event
{
protected:
	bool	_isRelative;
	///
	/// @var isRelative
	/// @description
	/// Attribute isRelative has no special properties.
	///
	/// Specifies whether the TimeEvent is specified as an absolute or relative time.
	///

	mutable std::shared_ptr<UML::Values::TimeExpression>	_when;
	///
	/// @var when
	/// @description
	/// Attribute when has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// Specifies the time of the TimeEvent.
	///

public:
	TimeEvent(void);
	///
	/// @var isRelative
	/// @description
	/// Attribute isRelative has no special properties.
	///
	/// Specifies whether the TimeEvent is specified as an absolute or relative time.
	///
	virtual bool 	getIsRelative(void) const;

	virtual void	setIsRelative(bool newIsRelative);
	virtual void	clearIsRelative(void);

	///
	/// @var when
	/// @description
	/// Attribute when has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// Specifies the time of the TimeEvent.
	///
	virtual std::shared_ptr<UML::Values::TimeExpression> 	getWhen(void) const;

	virtual void	setWhen(std::shared_ptr<UML::Values::TimeExpression> newWhen);
	virtual void	clearWhen(void);

};

} // CommonBehavior
} // UML

#endif // UML_COMMONBEHAVIOR_TIMEEVENT