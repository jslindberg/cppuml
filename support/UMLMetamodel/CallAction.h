///
/// @header UML::Actions::CallAction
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
/// @class CallAction
///
/// @description
///
/// CallAction is an abstract class for Actions that invoke a Behavior with given argument values and (if the invocation is synchronous) receive reply values.
///
/// Rule:  argument_pins
/// Description:
///	The number of argument InputPins must be the same as the number of input (in and inout) ownedParameters of the called Behavior or Operation. The type, ordering and multiplicity of each argument InputPin must be consistent with the corresponding input Parameter.
/// Body:
///	let parameter: OrderedSet(Parameter) = self.inputParameters() in
///	argument->size() = parameter->size() and
///	Sequence{1..argument->size()}->forAll(i | 
///		argument->at(i).type.conformsTo(parameter->at(i).type) and 
///		argument->at(i).isOrdered = parameter->at(i).isOrdered and
///		argument->at(i).compatibleWith(parameter->at(i)))
///
/// Rule:  result_pins
/// Description:
///	The number of result OutputPins must be the same as the number of output (inout, out and return) ownedParameters of the called Behavior or Operation. The type, ordering and multiplicity of each result OutputPin must be consistent with the corresponding input Parameter.
/// Body:
///	let parameter: OrderedSet(Parameter) = self.outputParameters() in
///	result->size() = parameter->size() and
///	Sequence{1..result->size()}->forAll(i | 
///		parameter->at(i).type.conformsTo(result->at(i).type) and 
///		parameter->at(i).isOrdered = result->at(i).isOrdered and
///		parameter->at(i).compatibleWith(result->at(i)))
///
/// Rule:  synchronous_call
/// Description:
///	Only synchronous CallActions can have result OutputPins.
/// Body:
///	result->notEmpty() implies isSynchronous
///

#ifndef UML_ACTIONS_CALLACTION
#define UML_ACTIONS_CALLACTION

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
		class OutputPin;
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

class CallAction :
  public virtual InvocationAction
{
protected:
	bool	_isSynchronous;
	///
	/// @var isSynchronous
	/// @description
	/// Attribute isSynchronous has no special properties.
	///
	/// If true, the call is synchronous and the caller waits for completion of the invoked Behavior. If false, the call is asynchronous and the caller proceeds immediately and cannot receive return values.
	///

	mutable std::vector<std::shared_ptr<UML::Actions::OutputPin>>	_result;
	///
	/// @var result
	/// @description
	/// Attribute result has the following properties:
	///   Subsets attribute UML::Actions::Action::output
	///   Ordered
	///
	/// The OutputPins on which the reply values from the invocation are placed (if the call is synchronous).
	///

public:
	CallAction(void);
	///
	/// @var isSynchronous
	/// @description
	/// Attribute isSynchronous has no special properties.
	///
	/// If true, the call is synchronous and the caller waits for completion of the invoked Behavior. If false, the call is asynchronous and the caller proceeds immediately and cannot receive return values.
	///
	virtual bool 	getIsSynchronous(void) const;

	virtual void	setIsSynchronous(bool newIsSynchronous);
	virtual void	clearIsSynchronous(void);

	///
	/// @var result
	/// @description
	/// Attribute result has the following properties:
	///   Subsets attribute UML::Actions::Action::output
	///   Ordered
	///
	/// The OutputPins on which the reply values from the invocation are placed (if the call is synchronous).
	///
	virtual const std::vector<std::shared_ptr<UML::Actions::OutputPin>> & 	getResult(void) const;

	virtual void	addResult(std::shared_ptr<UML::Actions::OutputPin> newResult);
	virtual void	removeResult(std::shared_ptr<UML::Actions::OutputPin> oldResult);
	virtual void	clearResult(void);


	///
	/// @method inputParameters
	/// @return std::vector<std::shared_ptr<UML::Classification::Parameter>>
	/// @description
	///
	/// Return the in and inout ownedParameters of the Behavior or Operation being called. (This operation is abstract and should be overridden by subclasses of CallAction.)
	///
	virtual std::vector<std::shared_ptr<UML::Classification::Parameter>>	inputParameters(void);

	///
	/// @method outputParameters
	/// @return std::vector<std::shared_ptr<UML::Classification::Parameter>>
	/// @description
	///
	/// Return the inout, out and return ownedParameters of the Behavior or Operation being called. (This operation is abstract and should be overridden by subclasses of CallAction.)
	///
	virtual std::vector<std::shared_ptr<UML::Classification::Parameter>>	outputParameters(void);
};

} // Actions
} // UML

#endif // UML_ACTIONS_CALLACTION
