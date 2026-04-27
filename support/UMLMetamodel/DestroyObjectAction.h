///
/// @header UML::Actions::DestroyObjectAction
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
/// @class DestroyObjectAction
///
/// @description
///
/// A DestroyObjectAction is an Action that destroys objects.
///
/// Rule:  multiplicity
/// Description:
///	The multiplicity of the targe IinputPin is 1..1.
/// Body:
///	target.is(1,1)
///
/// Rule:  no_type
/// Description:
///	The target InputPin has no type.
/// Body:
///	target.type= null
///

#ifndef UML_ACTIONS_DESTROYOBJECTACTION
#define UML_ACTIONS_DESTROYOBJECTACTION

#include <Action.h>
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

class DestroyObjectAction :
  public virtual Action
{
protected:
	bool	_isDestroyLinks;
	///
	/// @var isDestroyLinks
	/// @description
	/// Attribute isDestroyLinks has no special properties.
	///
	/// Specifies whether links in which the object participates are destroyed along with the object.
	///

	bool	_isDestroyOwnedObjects;
	///
	/// @var isDestroyOwnedObjects
	/// @description
	/// Attribute isDestroyOwnedObjects has no special properties.
	///
	/// Specifies whether objects owned by the object (via composition) are destroyed along with the object.
	///

	mutable std::shared_ptr<UML::Actions::InputPin>	_target;
	///
	/// @var target
	/// @description
	/// Attribute target has the following properties:
	///   Subsets attribute UML::Actions::Action::input
	///
	/// The InputPin providing the object to be destroyed.
	///

public:
	DestroyObjectAction(void);
	///
	/// @var isDestroyLinks
	/// @description
	/// Attribute isDestroyLinks has no special properties.
	///
	/// Specifies whether links in which the object participates are destroyed along with the object.
	///
	virtual bool 	getIsDestroyLinks(void) const;

	virtual void	setIsDestroyLinks(bool newIsDestroyLinks);
	virtual void	clearIsDestroyLinks(void);

	///
	/// @var isDestroyOwnedObjects
	/// @description
	/// Attribute isDestroyOwnedObjects has no special properties.
	///
	/// Specifies whether objects owned by the object (via composition) are destroyed along with the object.
	///
	virtual bool 	getIsDestroyOwnedObjects(void) const;

	virtual void	setIsDestroyOwnedObjects(bool newIsDestroyOwnedObjects);
	virtual void	clearIsDestroyOwnedObjects(void);

	///
	/// @var target
	/// @description
	/// Attribute target has the following properties:
	///   Subsets attribute UML::Actions::Action::input
	///
	/// The InputPin providing the object to be destroyed.
	///
	virtual std::shared_ptr<UML::Actions::InputPin> 	getTarget(void) const;

	virtual void	setTarget(std::shared_ptr<UML::Actions::InputPin> newTarget);
	virtual void	clearTarget(void);

};

} // Actions
} // UML

#endif // UML_ACTIONS_DESTROYOBJECTACTION
