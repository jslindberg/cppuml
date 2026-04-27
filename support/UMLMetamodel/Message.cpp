///
/// @header UML::Interactions::Message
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
/// @class Message
///
/// @description
///
/// A Message defines a particular communication between Lifelines of an Interaction.
///
/// Rule:  sending_receiving_message_event
/// Description:
///	If the sendEvent and the receiveEvent of the same Message are on the same Lifeline, the sendEvent must be ordered before the receiveEvent.
/// Body:
///	receiveEvent.oclIsKindOf(MessageOccurrenceSpecification)
///	implies
///	let f :  Lifeline = sendEvent->select(oclIsKindOf(MessageOccurrenceSpecification)).oclAsType(MessageOccurrenceSpecification)->asOrderedSet()->first().covered in
///	f = receiveEvent->select(oclIsKindOf(MessageOccurrenceSpecification)).oclAsType(MessageOccurrenceSpecification)->asOrderedSet()->first().covered  implies
///	f.events->indexOf(sendEvent.oclAsType(MessageOccurrenceSpecification)->asOrderedSet()->first() ) < 
///	f.events->indexOf(receiveEvent.oclAsType(MessageOccurrenceSpecification)->asOrderedSet()->first() )
///
/// Rule:  arguments
/// Description:
///	Arguments of a Message must only be: i) attributes of the sending lifeline, ii) constants, iii) symbolic values (which are wildcard values representing any legal value), iv) explicit parameters of the enclosing Interaction, v) attributes of the class owning the Interaction.
/// Body:
///	<empty>
///
/// Rule:  cannot_cross_boundaries
/// Description:
///	Messages cannot cross boundaries of CombinedFragments or their operands.  This is true if and only if both MessageEnds are enclosed within the same InteractionFragment (i.e., an InteractionOperand or an Interaction).
/// Body:
///	sendEvent->notEmpty() and receiveEvent->notEmpty() implies
///	let sendEnclosingFrag : Set(InteractionFragment) = 
///	sendEvent->asOrderedSet()->first().enclosingFragment()
///	in 
///	let receiveEnclosingFrag : Set(InteractionFragment) = 
///	receiveEvent->asOrderedSet()->first().enclosingFragment()
///	in  sendEnclosingFrag = receiveEnclosingFrag
///
/// Rule:  signature_is_signal
/// Description:
///	In the case when the Message signature is a Signal, the arguments of the Message must correspond to the attributes of the Signal. A Message Argument corresponds to a Signal Attribute if the Argument is of the same Class or a specialization of that of the Attribute.
/// Body:
///	(messageSort = MessageSort::asynchSignal ) and signature.oclIsKindOf(Signal) implies
///	   let signalAttributes : OrderedSet(Property) = signature.oclAsType(Signal).inheritedMember()->
///	             select(n:NamedElement | n.oclIsTypeOf(Property))->collect(oclAsType(Property))->asOrderedSet()
///	   in signalAttributes->size() = self.argument->size()
///	   and self.argument->forAll( o: ValueSpecification |
///	          not (o.oclIsKindOf(Expression)
///	          and o.oclAsType(Expression).symbol->size()=0
///	          and o.oclAsType(Expression).operand->isEmpty() ) implies
///	              let p : Property = signalAttributes->at(self.argument->indexOf(o))
///	              in o.type.oclAsType(Classifier).conformsTo(p.type.oclAsType(Classifier)))
///
/// Rule:  occurrence_specifications
/// Description:
///	If the MessageEnds are both OccurrenceSpecifications, then the connector must go between the Parts represented by the Lifelines of the two MessageEnds.
/// Body:
///	<empty>
///
/// Rule:  signature_refer_to
/// Description:
///	The signature must either refer an Operation (in which case messageSort is either synchCall or asynchCall or reply) or a Signal (in which case messageSort is asynchSignal). The name of the NamedElement referenced by signature must be the same as that of the Message.
/// Body:
///	signature->notEmpty() implies 
///	((signature.oclIsKindOf(Operation) and 
///	(messageSort = MessageSort::asynchCall or messageSort = MessageSort::synchCall or messageSort = MessageSort::reply) 
///	) or (signature.oclIsKindOf(Signal)  and messageSort = MessageSort::asynchSignal )
///	 ) and name = signature.name
///
/// Rule:  signature_is_operation_request
/// Description:
///	In the case when a Message with messageSort synchCall or asynchCall has a non empty Operation signature, the arguments of the Message must correspond to the in and inout parameters of the Operation. A Parameter corresponds to an Argument if the Argument is of the same Class or a specialization of that of the Parameter.
/// Body:
///	(messageSort = MessageSort::asynchCall or messageSort = MessageSort::synchCall) and signature.oclIsKindOf(Operation)  implies 
///	 let requestParms : OrderedSet(Parameter) = signature.oclAsType(Operation).ownedParameter->
///	 select(direction = ParameterDirectionKind::inout or direction = ParameterDirectionKind::_'in'  )
///	in requestParms->size() = self.argument->size() and
///	self.argument->forAll( o: ValueSpecification | 
///	not (o.oclIsKindOf(Expression) and o.oclAsType(Expression).symbol->size()=0 and o.oclAsType(Expression).operand->isEmpty() ) implies 
///	let p : Parameter = requestParms->at(self.argument->indexOf(o)) in
///	o.type.oclAsType(Classifier).conformsTo(p.type.oclAsType(Classifier))
///	)
///
/// Rule:  signature_is_operation_reply
/// Description:
///	In the case when a Message with messageSort reply has a non empty Operation signature, the arguments of the Message must correspond to the out, inout, and return parameters of the Operation. A Parameter corresponds to an Argument if the Argument is of the same Class or a specialization of that of the Parameter.
/// Body:
///	(messageSort = MessageSort::reply) and signature.oclIsKindOf(Operation) implies 
///	 let replyParms : OrderedSet(Parameter) = signature.oclAsType(Operation).ownedParameter->
///	select(direction = ParameterDirectionKind::inout or direction = ParameterDirectionKind::out or direction = ParameterDirectionKind::return)
///	in replyParms->size() = self.argument->size() and
///	self.argument->forAll( o: ValueSpecification | o.oclIsKindOf(Expression) and let e : Expression = o.oclAsType(Expression) in
///	e.operand->notEmpty()  implies 
///	let p : Parameter = replyParms->at(self.argument->indexOf(o)) in
///	e.operand->asSequence()->first().type.oclAsType(Classifier).conformsTo(p.type.oclAsType(Classifier))
///	)
///

#include <Message.h>

#include <ValueSpecification.h>
#include <Connector.h>
#include <Interaction.h>
#include <MessageEnd.h>
#include <NamedElement.h>
#include <Namespace.h>

UML::Interactions::Message::Message(void) :
  _messageSort(SYNCHCALL)
{
}

const std::vector<std::shared_ptr<UML::Values::ValueSpecification>> & UML::Interactions::Message::getArgument(void) const
{
	return _argument;
}

void UML::Interactions::Message::addArgument(std::shared_ptr<UML::Values::ValueSpecification> newArgument)
{
	for (std::vector<std::shared_ptr<UML::Values::ValueSpecification>>::iterator i = _argument.begin();
	  i != _argument.end();
	  i++)
		if (*i == newArgument)
			return;

	_argument.push_back(newArgument);

	addOwnedElement(newArgument);
}

void UML::Interactions::Message::removeArgument(std::shared_ptr<UML::Values::ValueSpecification> oldArgument)
{
	removeOwnedElement(oldArgument);

	for (std::vector<std::shared_ptr<UML::Values::ValueSpecification>>::iterator i = _argument.begin();
	  i != _argument.end();
	  i++)
		if (*i == oldArgument)
		{
			_argument.erase(i);
			return;
		}
}

void UML::Interactions::Message::clearArgument(void)
{
	for (std::vector<std::shared_ptr<UML::Values::ValueSpecification>>::iterator i = _argument.begin();
	  i != _argument.end();
	  i++)
	{
		removeOwnedElement(*i);
	}

	_argument.clear();
}

std::shared_ptr<UML::StructuredClassifiers::Connector> UML::Interactions::Message::getConnector(void) const
{
	return _connector;
}

void UML::Interactions::Message::setConnector(std::shared_ptr<UML::StructuredClassifiers::Connector> newConnector)
{
	_connector	= newConnector;
}

void UML::Interactions::Message::clearConnector(void)
{
	_connector.reset();
}

std::shared_ptr<UML::Interactions::Interaction> UML::Interactions::Message::getInteraction(void) const
{
	return _interaction;
}

void UML::Interactions::Message::setInteraction(std::shared_ptr<UML::Interactions::Interaction> newInteraction)
{
	_interaction	= newInteraction;

	setNamespaceKW(newInteraction);
}

void UML::Interactions::Message::clearInteraction(void)
{
	clearNamespaceKW();

	_interaction.reset();
}

UML::Interactions::MessageKind UML::Interactions::Message::getMessageKind(void) const
{
	return _messageKind;
}

void UML::Interactions::Message::setMessageKind(MessageKind newMessageKind)
{
	_messageKind	= newMessageKind;
}

UML::Interactions::MessageSort UML::Interactions::Message::getMessageSort(void) const
{
	return _messageSort;
}

void UML::Interactions::Message::setMessageSort(MessageSort newMessageSort)
{
	_messageSort	= newMessageSort;
}

std::shared_ptr<UML::Interactions::MessageEnd> UML::Interactions::Message::getReceiveEvent(void) const
{
	return _receiveEvent;
}

void UML::Interactions::Message::setReceiveEvent(std::shared_ptr<UML::Interactions::MessageEnd> newReceiveEvent)
{
	_receiveEvent	= newReceiveEvent;

	// Attribute ReceiveEvent subsets the unnavigable association messageEnd
}

void UML::Interactions::Message::clearReceiveEvent(void)
{
	// Attribute ReceiveEvent subsets the unnavigable association messageEnd

	_receiveEvent.reset();
}

std::shared_ptr<UML::Interactions::MessageEnd> UML::Interactions::Message::getSendEvent(void) const
{
	return _sendEvent;
}

void UML::Interactions::Message::setSendEvent(std::shared_ptr<UML::Interactions::MessageEnd> newSendEvent)
{
	_sendEvent	= newSendEvent;

	// Attribute SendEvent subsets the unnavigable association messageEnd
}

void UML::Interactions::Message::clearSendEvent(void)
{
	// Attribute SendEvent subsets the unnavigable association messageEnd

	_sendEvent.reset();
}

std::shared_ptr<UML::CommonStructure::NamedElement> UML::Interactions::Message::getSignature(void) const
{
	return _signature;
}

void UML::Interactions::Message::setSignature(std::shared_ptr<UML::CommonStructure::NamedElement> newSignature)
{
	_signature	= newSignature;
}

void UML::Interactions::Message::clearSignature(void)
{
	_signature.reset();
}

UML::Interactions::MessageKind UML::Interactions::Message::messageKind(void)
{
	//
	// Behavior:
	//	result = (messageKind)
	//
	return MessageKind();
}

bool UML::Interactions::Message::isDistinguishableFrom(const std::shared_ptr<UML::CommonStructure::NamedElement> & n,
	  const std::shared_ptr<UML::CommonStructure::Namespace> & ns)
{
	//
	// Behavior:
	//	result = (true)
	//
	return 0;
}
