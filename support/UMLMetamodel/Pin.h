///
/// @header UML::Actions::Pin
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
