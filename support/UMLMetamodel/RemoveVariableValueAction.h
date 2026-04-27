///
/// @header UML::Actions::RemoveVariableValueAction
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
/// @class RemoveVariableValueAction
///
/// @description
///
/// A RemoveVariableValueAction is a WriteVariableAction that removes values from a Variables.
///
/// Rule:  removeAt_and_value
/// Description:
///	ReadVariableActions removing a value from ordered, non-unique Variables must have a single removeAt InputPin and no value InputPin, if isRemoveDuplicates is false. The removeAt InputPin must be of type Unlimited Natural with multiplicity 1..1. Otherwise, the Action has a value InputPin and no removeAt InputPin.
/// Body:
///	if  variable.isOrdered and not variable.isUnique and not isRemoveDuplicates then 
///	  value = null and
///	  removeAt <> null and
///	  removeAt.type = UnlimitedNatural and
///	  removeAt.is(1,1)
///	else
///	  removeAt = null and value <> null
///	endif
///

#ifndef UML_ACTIONS_REMOVEVARIABLEVALUEACTION
#define UML_ACTIONS_REMOVEVARIABLEVALUEACTION

#include <WriteVariableAction.h>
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
		class InputPin;
	}
}

namespace UML
{
namespace Actions
{

class RemoveVariableValueAction :
  public virtual WriteVariableAction
{
protected:
	bool	_isRemoveDuplicates;
	///
	/// @var isRemoveDuplicates
	/// @description
	/// Attribute isRemoveDuplicates has no special properties.
	///
	/// Specifies whether to remove duplicates of the value in nonunique Variables.
	///

	mutable std::shared_ptr<UML::Actions::InputPin>	_removeAt;
	///
	/// @var removeAt
	/// @description
	/// Attribute removeAt has the following properties:
	///   Subsets attribute UML::Actions::Action::input
	///
	/// An InputPin that provides the position of an existing value to remove in ordered, nonunique Variables. The type of the removeAt InputPin is UnlimitedNatural, but the value cannot be zero or unlimited.
	///

public:
	RemoveVariableValueAction(void);
	///
	/// @var isRemoveDuplicates
	/// @description
	/// Attribute isRemoveDuplicates has no special properties.
	///
	/// Specifies whether to remove duplicates of the value in nonunique Variables.
	///
	virtual bool 	getIsRemoveDuplicates(void) const;

	virtual void	setIsRemoveDuplicates(bool newIsRemoveDuplicates);
	virtual void	clearIsRemoveDuplicates(void);

	///
	/// @var removeAt
	/// @description
	/// Attribute removeAt has the following properties:
	///   Subsets attribute UML::Actions::Action::input
	///
	/// An InputPin that provides the position of an existing value to remove in ordered, nonunique Variables. The type of the removeAt InputPin is UnlimitedNatural, but the value cannot be zero or unlimited.
	///
	virtual std::shared_ptr<UML::Actions::InputPin> 	getRemoveAt(void) const;

	virtual void	setRemoveAt(std::shared_ptr<UML::Actions::InputPin> newRemoveAt);
	virtual void	clearRemoveAt(void);

};

} // Actions
} // UML

#endif // UML_ACTIONS_REMOVEVARIABLEVALUEACTION
