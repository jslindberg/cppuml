///
/// @header UML::Actions::LinkEndDestructionData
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
/// @class LinkEndDestructionData
///
/// @description
///
/// LinkEndDestructionData is LinkEndData used to provide values for one end of a link to be destroyed by a DestroyLinkAction.
///
/// Rule:  destroyAt_pin
/// Description:
///	LinkEndDestructionData for ordered, nonunique Association ends must have a single destroyAt InputPin if isDestroyDuplicates is false, which must be of type UnlimitedNatural and have a multiplicity of 1..1. Otherwise, the action has no destroyAt input pin.
/// Body:
///	if  not end.isOrdered or end.isUnique or isDestroyDuplicates
///	then destroyAt = null
///	else
///		destroyAt <> null and 
///		destroyAt->forAll(type=UnlimitedNatural and is(1,1))
///	endif
///

#ifndef UML_ACTIONS_LINKENDDESTRUCTIONDATA
#define UML_ACTIONS_LINKENDDESTRUCTIONDATA

#include <LinkEndData.h>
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

class LinkEndDestructionData :
  public virtual LinkEndData
{
protected:
	mutable std::shared_ptr<UML::Actions::InputPin>	_destroyAt;
	///
	/// @var destroyAt
	/// @description
	/// Attribute destroyAt has no special properties.
	///
	/// The InputPin that provides the position of an existing link to be destroyed in an ordered, nonunique Association end. The type of the destroyAt InputPin is UnlimitedNatural, but the value cannot be zero or unlimited.
	///

	bool	_isDestroyDuplicates;
	///
	/// @var isDestroyDuplicates
	/// @description
	/// Attribute isDestroyDuplicates has no special properties.
	///
	/// Specifies whether to destroy duplicates of the value in nonunique Association ends.
	///

public:
	LinkEndDestructionData(void);
	///
	/// @var destroyAt
	/// @description
	/// Attribute destroyAt has no special properties.
	///
	/// The InputPin that provides the position of an existing link to be destroyed in an ordered, nonunique Association end. The type of the destroyAt InputPin is UnlimitedNatural, but the value cannot be zero or unlimited.
	///
	virtual std::shared_ptr<UML::Actions::InputPin> 	getDestroyAt(void) const;

	virtual void	setDestroyAt(std::shared_ptr<UML::Actions::InputPin> newDestroyAt);
	virtual void	clearDestroyAt(void);

	///
	/// @var isDestroyDuplicates
	/// @description
	/// Attribute isDestroyDuplicates has no special properties.
	///
	/// Specifies whether to destroy duplicates of the value in nonunique Association ends.
	///
	virtual bool 	getIsDestroyDuplicates(void) const;

	virtual void	setIsDestroyDuplicates(bool newIsDestroyDuplicates);
	virtual void	clearIsDestroyDuplicates(void);


	///
	/// @method allPins
	/// @return std::vector<std::shared_ptr<UML::Actions::InputPin>>
	/// @description
	///
	/// Adds the destroyAt InputPin (if any) to the set of all Pins.
	///
	virtual std::vector<std::shared_ptr<UML::Actions::InputPin>>	allPins(void);
};

} // Actions
} // UML

#endif // UML_ACTIONS_LINKENDDESTRUCTIONDATA
