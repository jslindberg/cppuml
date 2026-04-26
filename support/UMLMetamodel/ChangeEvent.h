///
/// @header UML::CommonBehavior::ChangeEvent
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class ChangeEvent
///
/// @description
///
/// A ChangeEvent models a change in the system configuration that makes a condition true.
///

#ifndef UML_COMMONBEHAVIOR_CHANGEEVENT
#define UML_COMMONBEHAVIOR_CHANGEEVENT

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
		class ValueSpecification;
	}
}

namespace UML
{
namespace CommonBehavior
{

class ChangeEvent :
  public virtual Event
{
protected:
	mutable std::shared_ptr<UML::Values::ValueSpecification>	_changeExpression;
	///
	/// @var changeExpression
	/// @description
	/// Attribute changeExpression has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// A Boolean-valued ValueSpecification that will result in a ChangeEvent whenever its value changes from false to true.
	///

public:
	ChangeEvent(void);
	///
	/// @var changeExpression
	/// @description
	/// Attribute changeExpression has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// A Boolean-valued ValueSpecification that will result in a ChangeEvent whenever its value changes from false to true.
	///
	virtual std::shared_ptr<UML::Values::ValueSpecification> 	getChangeExpression(void) const;

	virtual void	setChangeExpression(std::shared_ptr<UML::Values::ValueSpecification> newChangeExpression);
	virtual void	clearChangeExpression(void);

};

} // CommonBehavior
} // UML

#endif // UML_COMMONBEHAVIOR_CHANGEEVENT