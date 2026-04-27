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

#include <CallAction.h>

#include <OutputPin.h>
#include <Parameter.h>

UML::Actions::CallAction::CallAction(void) :
  _isSynchronous(false)
{
}

bool UML::Actions::CallAction::getIsSynchronous(void) const
{
	return _isSynchronous;
}

void UML::Actions::CallAction::setIsSynchronous(bool newIsSynchronous)
{
	_isSynchronous	= newIsSynchronous;
}

void UML::Actions::CallAction::clearIsSynchronous(void)
{
	_isSynchronous	= false;
}

const std::vector<std::shared_ptr<UML::Actions::OutputPin>> & UML::Actions::CallAction::getResult(void) const
{
	return _result;
}

void UML::Actions::CallAction::addResult(std::shared_ptr<UML::Actions::OutputPin> newResult)
{
	for (std::vector<std::shared_ptr<UML::Actions::OutputPin>>::iterator i = _result.begin();
	  i != _result.end();
	  i++)
		if (*i == newResult)
			return;

	_result.push_back(newResult);

	addOutput(newResult);
}

void UML::Actions::CallAction::removeResult(std::shared_ptr<UML::Actions::OutputPin> oldResult)
{
	removeOutput(oldResult);

	for (std::vector<std::shared_ptr<UML::Actions::OutputPin>>::iterator i = _result.begin();
	  i != _result.end();
	  i++)
		if (*i == oldResult)
		{
			_result.erase(i);
			return;
		}
}

void UML::Actions::CallAction::clearResult(void)
{
	for (std::vector<std::shared_ptr<UML::Actions::OutputPin>>::iterator i = _result.begin();
	  i != _result.end();
	  i++)
	{
		removeOutput(*i);
	}

	_result.clear();
}

std::vector<std::shared_ptr<UML::Classification::Parameter>> UML::Actions::CallAction::inputParameters(void)
{
	return std::vector<std::shared_ptr<UML::Classification::Parameter>>();
}

std::vector<std::shared_ptr<UML::Classification::Parameter>> UML::Actions::CallAction::outputParameters(void)
{
	return std::vector<std::shared_ptr<UML::Classification::Parameter>>();
}
