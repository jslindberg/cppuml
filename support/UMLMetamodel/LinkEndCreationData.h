///
/// @header UML::Actions::LinkEndCreationData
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
/// @class LinkEndCreationData
///
/// @description
///
/// LinkEndCreationData is LinkEndData used to provide values for one end of a link to be created by a CreateLinkAction.
///
/// Rule:  insertAt_pin
/// Description:
///	LinkEndCreationData for ordered Association ends must have a single insertAt InputPin for the insertion point with type UnlimitedNatural and multiplicity of 1..1, if isReplaceAll=false, and must have no InputPin for the insertion point when the association ends are unordered.
/// Body:
///	if  not end.isOrdered
///	then insertAt = null
///	else
///		not isReplaceAll=false implies
///		insertAt <> null and insertAt->forAll(type=UnlimitedNatural and is(1,1))
///	endif
///

#ifndef UML_ACTIONS_LINKENDCREATIONDATA
#define UML_ACTIONS_LINKENDCREATIONDATA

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

class LinkEndCreationData :
  public virtual LinkEndData
{
protected:
	mutable std::shared_ptr<UML::Actions::InputPin>	_insertAt;
	///
	/// @var insertAt
	/// @description
	/// Attribute insertAt has no special properties.
	///
	/// For ordered Association ends, the InputPin that provides the position where the new link should be inserted or where an existing link should be moved to. The type of the insertAt InputPin is UnlimitedNatural, but the input cannot be zero. It is omitted for Association ends that are not ordered.
	///

	bool	_isReplaceAll;
	///
	/// @var isReplaceAll
	/// @description
	/// Attribute isReplaceAll has no special properties.
	///
	/// Specifies whether the existing links emanating from the object on this end should be destroyed before creating a new link.
	///

public:
	LinkEndCreationData(void);
	///
	/// @var insertAt
	/// @description
	/// Attribute insertAt has no special properties.
	///
	/// For ordered Association ends, the InputPin that provides the position where the new link should be inserted or where an existing link should be moved to. The type of the insertAt InputPin is UnlimitedNatural, but the input cannot be zero. It is omitted for Association ends that are not ordered.
	///
	virtual std::shared_ptr<UML::Actions::InputPin> 	getInsertAt(void) const;

	virtual void	setInsertAt(std::shared_ptr<UML::Actions::InputPin> newInsertAt);
	virtual void	clearInsertAt(void);

	///
	/// @var isReplaceAll
	/// @description
	/// Attribute isReplaceAll has no special properties.
	///
	/// Specifies whether the existing links emanating from the object on this end should be destroyed before creating a new link.
	///
	virtual bool 	getIsReplaceAll(void) const;

	virtual void	setIsReplaceAll(bool newIsReplaceAll);
	virtual void	clearIsReplaceAll(void);


	///
	/// @method allPins
	/// @return std::vector<std::shared_ptr<UML::Actions::InputPin>>
	/// @description
	///
	/// Adds the insertAt InputPin (if any) to the set of all Pins.
	///
	virtual std::vector<std::shared_ptr<UML::Actions::InputPin>>	allPins(void);
};

} // Actions
} // UML

#endif // UML_ACTIONS_LINKENDCREATIONDATA
