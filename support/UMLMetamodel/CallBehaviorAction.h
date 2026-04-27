///
/// @header UML::Actions::CallBehaviorAction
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
/// @class CallBehaviorAction
///
/// @description
///
/// A CallBehaviorAction is a CallAction that invokes a Behavior directly. The argument values of the CallBehaviorAction are passed on the input Parameters of the invoked Behavior. If the call is synchronous, the execution of the CallBehaviorAction waits until the execution of the invoked Behavior completes and the values of output Parameters of the Behavior are placed on the result OutputPins. If the call is asynchronous, the CallBehaviorAction completes immediately and no results values can be provided.
///
/// Rule:  no_onport
/// Description:
///	A CallBehaviorAction may not specify onPort.
/// Body:
///	onPort=null
///

#ifndef UML_ACTIONS_CALLBEHAVIORACTION
#define UML_ACTIONS_CALLBEHAVIORACTION

#include <CallAction.h>
#include <ActionsEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace CommonBehavior
	{
		class Behavior;
	}
	namespace Classification
	{
		class Parameter;
	}
}

namespace UML
{
namespace Actions
{

class CallBehaviorAction :
  public virtual CallAction
{
protected:
	mutable std::shared_ptr<UML::CommonBehavior::Behavior>	_behavior;
	///
	/// @var behavior
	/// @description
	/// Attribute behavior has no special properties.
	///
	/// The Behavior being invoked.
	///

public:
	CallBehaviorAction(void);
	///
	/// @var behavior
	/// @description
	/// Attribute behavior has no special properties.
	///
	/// The Behavior being invoked.
	///
	virtual std::shared_ptr<UML::CommonBehavior::Behavior> 	getBehavior(void) const;

	virtual void	setBehavior(std::shared_ptr<UML::CommonBehavior::Behavior> newBehavior);
	virtual void	clearBehavior(void);


	///
	/// @method outputParameters
	/// @return std::vector<std::shared_ptr<UML::Classification::Parameter>>
	/// @description
	///
	/// Return the inout, out and return ownedParameters of the Behavior being called.
	///
	virtual std::vector<std::shared_ptr<UML::Classification::Parameter>>	outputParameters(void);

	///
	/// @method inputParameters
	/// @return std::vector<std::shared_ptr<UML::Classification::Parameter>>
	/// @description
	///
	/// Return the in and inout ownedParameters of the Behavior being called.
	///
	virtual std::vector<std::shared_ptr<UML::Classification::Parameter>>	inputParameters(void);
};

} // Actions
} // UML

#endif // UML_ACTIONS_CALLBEHAVIORACTION
