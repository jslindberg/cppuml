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

#ifndef UML_ACTIVITIES_EXCEPTIONHANDLER
#define UML_ACTIVITIES_EXCEPTIONHANDLER

#include <Element.h>
#include <ActivitiesEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace Activities
	{
		class ObjectNode;
		class ExecutableNode;
	}
	namespace Classification
	{
		class Classifier;
	}
}

namespace UML
{
namespace Activities
{

class ExceptionHandler :
  public virtual UML::CommonStructure::Element
{
protected:
	mutable std::shared_ptr<UML::Activities::ObjectNode>	_exceptionInput;
	///
	/// @var exceptionInput
	/// @description
	/// Attribute exceptionInput has no special properties.
	///
	/// An ObjectNode within the handlerBody. When the ExceptionHandler catches an exception, the exception token is placed on this ObjectNode, causing the handlerBody to execute.
	///

	mutable std::vector<std::shared_ptr<UML::Classification::Classifier>>	_exceptionType;
	///
	/// @var exceptionType
	/// @description
	/// Attribute exceptionType has no special properties.
	///
	/// The Classifiers whose instances the ExceptionHandler catches as exceptions. If an exception occurs whose type is any exceptionType, the ExceptionHandler catches the exception and executes the handlerBody.
	///

	mutable std::shared_ptr<UML::Activities::ExecutableNode>	_handlerBody;
	///
	/// @var handlerBody
	/// @description
	/// Attribute handlerBody has no special properties.
	///
	/// An ExecutableNode that is executed if the ExceptionHandler catches an exception.
	///

	mutable std::shared_ptr<UML::Activities::ExecutableNode>	_protectedNode;
	///
	/// @var protectedNode
	/// @description
	/// Attribute protectedNode has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::owner
	///
	/// The ExecutableNode protected by the ExceptionHandler. If an exception propagates out of the protectedNode and has a type matching one of the exceptionTypes, then it is caught by this ExceptionHandler.
	///

public:
	ExceptionHandler(void);
	///
	/// @var exceptionInput
	/// @description
	/// Attribute exceptionInput has no special properties.
	///
	/// An ObjectNode within the handlerBody. When the ExceptionHandler catches an exception, the exception token is placed on this ObjectNode, causing the handlerBody to execute.
	///
	virtual std::shared_ptr<UML::Activities::ObjectNode> 	getExceptionInput(void) const;

	virtual void	setExceptionInput(std::shared_ptr<UML::Activities::ObjectNode> newExceptionInput);
	virtual void	clearExceptionInput(void);

	///
	/// @var exceptionType
	/// @description
	/// Attribute exceptionType has no special properties.
	///
	/// The Classifiers whose instances the ExceptionHandler catches as exceptions. If an exception occurs whose type is any exceptionType, the ExceptionHandler catches the exception and executes the handlerBody.
	///
	virtual const std::vector<std::shared_ptr<UML::Classification::Classifier>> & 	getExceptionType(void) const;

	virtual void	addExceptionType(std::shared_ptr<UML::Classification::Classifier> newExceptionType);
	virtual void	removeExceptionType(std::shared_ptr<UML::Classification::Classifier> oldExceptionType);
	virtual void	clearExceptionType(void);

	///
	/// @var handlerBody
	/// @description
	/// Attribute handlerBody has no special properties.
	///
	/// An ExecutableNode that is executed if the ExceptionHandler catches an exception.
	///
	virtual std::shared_ptr<UML::Activities::ExecutableNode> 	getHandlerBody(void) const;

	virtual void	setHandlerBody(std::shared_ptr<UML::Activities::ExecutableNode> newHandlerBody);
	virtual void	clearHandlerBody(void);

	///
	/// @var protectedNode
	/// @description
	/// Attribute protectedNode has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::owner
	///
	/// The ExecutableNode protected by the ExceptionHandler. If an exception propagates out of the protectedNode and has a type matching one of the exceptionTypes, then it is caught by this ExceptionHandler.
	///
	virtual std::shared_ptr<UML::Activities::ExecutableNode> 	getProtectedNode(void) const;

	virtual void	setProtectedNode(std::shared_ptr<UML::Activities::ExecutableNode> newProtectedNode);
	virtual void	clearProtectedNode(void);

};

} // Activities
} // UML

#endif // UML_ACTIVITIES_EXCEPTIONHANDLER
