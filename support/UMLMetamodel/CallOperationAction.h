///
/// @header UML::Actions::CallOperationAction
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
/// @class CallOperationAction
///
/// @description
///
/// A CallOperationAction is a CallAction that transmits an Operation call request to the target object, where it may cause the invocation of associated Behavior. The argument values of the CallOperationAction are passed on the input Parameters of the Operation. If call is synchronous, the execution of the CallOperationAction waits until the execution of the invoked Operation completes and the values of output Parameters of the Operation are placed on the result OutputPins. If the call is asynchronous, the CallOperationAction completes immediately and no results values can be provided.
///
/// Rule:  type_target_pin
/// Description:
///	If onPort has no value, the operation must be an owned or inherited feature of the type of the target InputPin, otherwise the Port given by onPort must be an owned or inherited feature of the type of the target InputPin, and the Port must have a required or provided Interface with the operation as an owned or inherited feature.
/// Body:
///	if onPort=null then  target.type.oclAsType(Classifier).allFeatures()->includes(operation)
///	else target.type.oclAsType(Classifier).allFeatures()->includes(onPort) and onPort.provided->union(onPort.required).allFeatures()->includes(operation)
///	endif
///

#ifndef UML_ACTIONS_CALLOPERATIONACTION
#define UML_ACTIONS_CALLOPERATIONACTION

#include <CallAction.h>
#include <ActionsEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace Classification
	{
		class Operation;
		class Parameter;
	}
	namespace Actions
	{
		class InputPin;
	}
}

namespace UML
{
namespace Actions
{

class CallOperationAction :
  public virtual CallAction
{
protected:
	mutable std::shared_ptr<UML::Classification::Operation>	_operation;
	///
	/// @var operation
	/// @description
	/// Attribute operation has no special properties.
	///
	/// The Operation being invoked.
	///

	mutable std::shared_ptr<UML::Actions::InputPin>	_target;
	///
	/// @var target
	/// @description
	/// Attribute target has the following properties:
	///   Subsets attribute UML::Actions::Action::input
	///
	/// The InputPin that provides the target object to which the Operation call request is sent.
	///

public:
	CallOperationAction(void);
	///
	/// @var operation
	/// @description
	/// Attribute operation has no special properties.
	///
	/// The Operation being invoked.
	///
	virtual std::shared_ptr<UML::Classification::Operation> 	getOperation(void) const;

	virtual void	setOperation(std::shared_ptr<UML::Classification::Operation> newOperation);
	virtual void	clearOperation(void);

	///
	/// @var target
	/// @description
	/// Attribute target has the following properties:
	///   Subsets attribute UML::Actions::Action::input
	///
	/// The InputPin that provides the target object to which the Operation call request is sent.
	///
	virtual std::shared_ptr<UML::Actions::InputPin> 	getTarget(void) const;

	virtual void	setTarget(std::shared_ptr<UML::Actions::InputPin> newTarget);
	virtual void	clearTarget(void);


	///
	/// @method outputParameters
	/// @return std::vector<std::shared_ptr<UML::Classification::Parameter>>
	/// @description
	///
	/// Return the inout, out and return ownedParameters of the Operation being called.
	///
	virtual std::vector<std::shared_ptr<UML::Classification::Parameter>>	outputParameters(void);

	///
	/// @method inputParameters
	/// @return std::vector<std::shared_ptr<UML::Classification::Parameter>>
	/// @description
	///
	/// Return the in and inout ownedParameters of the Operation being called.
	///
	virtual std::vector<std::shared_ptr<UML::Classification::Parameter>>	inputParameters(void);
};

} // Actions
} // UML

#endif // UML_ACTIONS_CALLOPERATIONACTION
