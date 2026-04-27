///
/// @header UML::Actions::SendObjectAction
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
/// @class SendObjectAction
///
/// @description
///
/// A SendObjectAction is an InvocationAction that transmits an input object to the target object, which is handled as a request message by the target object. The requestor continues execution immediately after the object is sent out and cannot receive reply values.
///
/// Rule:  type_target_pin
/// Description:
///	If onPort is not empty, the Port given by onPort must be an owned or inherited feature of the type of the target InputPin.
/// Body:
///	onPort<>null implies target.type.oclAsType(Classifier).allFeatures()->includes(onPort)
///

#ifndef UML_ACTIONS_SENDOBJECTACTION
#define UML_ACTIONS_SENDOBJECTACTION

#include <InvocationAction.h>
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

class SendObjectAction :
  public virtual InvocationAction
{
protected:
	mutable std::shared_ptr<UML::Actions::InputPin>	_request;
	///
	/// @var request
	/// @description
	/// Attribute request has the following properties:
	///   Redefines attribute UML::Actions::InvocationAction::_argument
	///
	/// The request object, which is transmitted to the target object. The object may be copied in transmission, so identity might not be preserved.
	///

	mutable std::shared_ptr<UML::Actions::InputPin>	_target;
	///
	/// @var target
	/// @description
	/// Attribute target has the following properties:
	///   Subsets attribute UML::Actions::Action::input
	///
	/// The target object to which the object is sent.
	///

public:
	SendObjectAction(void);
	///
	/// @var request
	/// @description
	/// Attribute request has the following properties:
	///   Redefines attribute UML::Actions::InvocationAction::_argument
	///
	/// The request object, which is transmitted to the target object. The object may be copied in transmission, so identity might not be preserved.
	///
	virtual std::shared_ptr<UML::Actions::InputPin> 	getRequest(void) const;

	virtual void	setRequest(std::shared_ptr<UML::Actions::InputPin> newRequest);
	virtual void	clearRequest(void);

	///
	/// @var target
	/// @description
	/// Attribute target has the following properties:
	///   Subsets attribute UML::Actions::Action::input
	///
	/// The target object to which the object is sent.
	///
	virtual std::shared_ptr<UML::Actions::InputPin> 	getTarget(void) const;

	virtual void	setTarget(std::shared_ptr<UML::Actions::InputPin> newTarget);
	virtual void	clearTarget(void);

};

} // Actions
} // UML

#endif // UML_ACTIONS_SENDOBJECTACTION
