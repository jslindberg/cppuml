///
/// @header UML::Actions::Pin
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class Pin
///
/// @description
///
/// A Pin is an ObjectNode and MultiplicityElement that provides input values to an Action or accepts output values from an Action.
///
/// Rule:  control_pins
/// Description:
///	A control Pin has a control type.
/// Body:
///	isControl implies isControlType
///
/// Rule:  not_unique
/// Description:
///	Pin multiplicity is not unique.
/// Body:
///	not isUnique
///

#ifndef UML_ACTIONS_PIN
#define UML_ACTIONS_PIN

#include <ObjectNode.h>
#include <MultiplicityElement.h>
#include <ActionsEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>


namespace UML
{
namespace Actions
{

class Pin :
  public virtual UML::Activities::ObjectNode,
  public virtual UML::CommonStructure::MultiplicityElement
{
protected:
	bool	_isControl;
	///
	/// @var isControl
	/// @description
	/// Attribute isControl has no special properties.
	///
	/// Indicates whether the Pin provides data to the Action or just controls how the Action executes.
	///

public:
	Pin(void);
	///
	/// @var isControl
	/// @description
	/// Attribute isControl has no special properties.
	///
	/// Indicates whether the Pin provides data to the Action or just controls how the Action executes.
	///
	virtual bool 	getIsControl(void) const;

	virtual void	setIsControl(bool newIsControl);
	virtual void	clearIsControl(void);

};

} // Actions
} // UML

#endif // UML_ACTIONS_PIN