///
/// @header UML::Activities::ExceptionHandler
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
/// @class ExceptionHandler
///
/// @description
///
/// An ExceptionHandler is an Element that specifies a handlerBody ExecutableNode to execute in case the specified exception occurs during the execution of the protected ExecutableNode.
///
/// Rule:  handler_body_edges
/// Description:
///	The handlerBody has no incoming or outgoing ActivityEdges and the exceptionInput has no incoming ActivityEdges.
/// Body:
///	handlerBody.incoming->isEmpty() and handlerBody.outgoing->isEmpty() and exceptionInput.incoming->isEmpty()
///
/// Rule:  output_pins
/// Description:
///	If the protectedNode is an Action with OutputPins, then the handlerBody must also be an Action with the same number of OutputPins, which are compatible in type, ordering, and multiplicity to those of the protectedNode.
/// Body:
///	(protectedNode.oclIsKindOf(Action) and protectedNode.oclAsType(Action).output->notEmpty()) implies
///	(
///	  handlerBody.oclIsKindOf(Action) and 
///	  let protectedNodeOutput : OrderedSet(OutputPin) = protectedNode.oclAsType(Action).output,
///	        handlerBodyOutput : OrderedSet(OutputPin) =  handlerBody.oclAsType(Action).output in
///	    protectedNodeOutput->size() = handlerBodyOutput->size() and
///	    Sequence{1..protectedNodeOutput->size()}->forAll(i |
///	    	handlerBodyOutput->at(i).type.conformsTo(protectedNodeOutput->at(i).type) and
///	    	handlerBodyOutput->at(i).isOrdered=protectedNodeOutput->at(i).isOrdered and
///	    	handlerBodyOutput->at(i).compatibleWith(protectedNodeOutput->at(i)))
///	)
///
/// Rule:  one_input
/// Description:
///	The handlerBody is an Action with one InputPin, and that InputPin is the same as the exceptionInput.
/// Body:
///	handlerBody.oclIsKindOf(Action) and
///	let inputs: OrderedSet(InputPin) = handlerBody.oclAsType(Action).input in
///	inputs->size()=1 and inputs->first()=exceptionInput
///
/// Rule:  edge_source_target
/// Description:
///	An ActivityEdge that has a source within the handlerBody of an ExceptionHandler must have its target in the handlerBody also, and vice versa.
/// Body:
///	let nodes:Set(ActivityNode) = handlerBody.oclAsType(Action).allOwnedNodes() in
///	nodes.outgoing->forAll(nodes->includes(target)) and
///	nodes.incoming->forAll(nodes->includes(source))
///
/// Rule:  handler_body_owner
/// Description:
///	The handlerBody must have the same owner as the protectedNode.
/// Body:
///	handlerBody.owner=protectedNode.owner
///
/// Rule:  exception_input_type
/// Description:
///	The exceptionInput must either have no type or every exceptionType must conform to the exceptionInput type.
/// Body:
///	exceptionInput.type=null or 
///	exceptionType->forAll(conformsTo(exceptionInput.type.oclAsType(Classifier)))
///

#include <ExceptionHandler.h>

#include <ObjectNode.h>
#include <ExecutableNode.h>
#include <Classifier.h>

UML::Activities::ExceptionHandler::ExceptionHandler(void)
{
}

std::shared_ptr<UML::Activities::ObjectNode> UML::Activities::ExceptionHandler::getExceptionInput(void) const
{
	return _exceptionInput;
}

void UML::Activities::ExceptionHandler::setExceptionInput(std::shared_ptr<UML::Activities::ObjectNode> newExceptionInput)
{
	_exceptionInput	= newExceptionInput;
}

void UML::Activities::ExceptionHandler::clearExceptionInput(void)
{
	_exceptionInput.reset();
}

const std::vector<std::shared_ptr<UML::Classification::Classifier>> & UML::Activities::ExceptionHandler::getExceptionType(void) const
{
	return _exceptionType;
}

void UML::Activities::ExceptionHandler::addExceptionType(std::shared_ptr<UML::Classification::Classifier> newExceptionType)
{
	for (std::vector<std::shared_ptr<UML::Classification::Classifier>>::iterator i = _exceptionType.begin();
	  i != _exceptionType.end();
	  i++)
		if (*i == newExceptionType)
			return;

	_exceptionType.push_back(newExceptionType);
}

void UML::Activities::ExceptionHandler::removeExceptionType(std::shared_ptr<UML::Classification::Classifier> oldExceptionType)
{
	for (std::vector<std::shared_ptr<UML::Classification::Classifier>>::iterator i = _exceptionType.begin();
	  i != _exceptionType.end();
	  i++)
		if (*i == oldExceptionType)
		{
			_exceptionType.erase(i);
			return;
		}
}

void UML::Activities::ExceptionHandler::clearExceptionType(void)
{
	_exceptionType.clear();
}

std::shared_ptr<UML::Activities::ExecutableNode> UML::Activities::ExceptionHandler::getHandlerBody(void) const
{
	return _handlerBody;
}

void UML::Activities::ExceptionHandler::setHandlerBody(std::shared_ptr<UML::Activities::ExecutableNode> newHandlerBody)
{
	_handlerBody	= newHandlerBody;
}

void UML::Activities::ExceptionHandler::clearHandlerBody(void)
{
	_handlerBody.reset();
}

std::shared_ptr<UML::Activities::ExecutableNode> UML::Activities::ExceptionHandler::getProtectedNode(void) const
{
	return _protectedNode;
}

void UML::Activities::ExceptionHandler::setProtectedNode(std::shared_ptr<UML::Activities::ExecutableNode> newProtectedNode)
{
	_protectedNode	= newProtectedNode;

	setOwner(newProtectedNode);
}

void UML::Activities::ExceptionHandler::clearProtectedNode(void)
{

	_protectedNode.reset();
}
