///
/// @header UML::Actions::RaiseExceptionAction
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
/// @class RaiseExceptionAction
///
/// @description
///
/// A RaiseExceptionAction is an Action that causes an exception to occur. The input value becomes the exception object.
///

#ifndef UML_ACTIONS_RAISEEXCEPTIONACTION
#define UML_ACTIONS_RAISEEXCEPTIONACTION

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

class RaiseExceptionAction :
  public virtual Action
{
protected:
	mutable std::shared_ptr<UML::Actions::InputPin>	_exception;
	///
	/// @var exception
	/// @description
	/// Attribute exception has the following properties:
	///   Subsets attribute UML::Actions::Action::input
	///
	/// An InputPin whose value becomes the exception object.
	///

public:
	RaiseExceptionAction(void);
	///
	/// @var exception
	/// @description
	/// Attribute exception has the following properties:
	///   Subsets attribute UML::Actions::Action::input
	///
	/// An InputPin whose value becomes the exception object.
	///
	virtual std::shared_ptr<UML::Actions::InputPin> 	getException(void) const;

	virtual void	setException(std::shared_ptr<UML::Actions::InputPin> newException);
	virtual void	clearException(void);

};

} // Actions
} // UML

#endif // UML_ACTIONS_RAISEEXCEPTIONACTION
