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

#ifndef UML_INTERACTIONS_MESSAGE
#define UML_INTERACTIONS_MESSAGE

#include <NamedElement.h>
#include <InteractionsEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace Values
	{
		class ValueSpecification;
	}
	namespace StructuredClassifiers
	{
		class Connector;
	}
	namespace Interactions
	{
		class Interaction;
		class MessageEnd;
	}
	namespace CommonStructure
	{
		class NamedElement;
		class Namespace;
	}
}

namespace UML
{
namespace Interactions
{

class Message :
  public virtual UML::CommonStructure::NamedElement
{
protected:
	mutable std::vector<std::shared_ptr<UML::Values::ValueSpecification>>	_argument;
	///
	/// @var argument
	/// @description
	/// Attribute argument has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///   Ordered
	///
	/// The arguments of the Message.
	///

	mutable std::shared_ptr<UML::StructuredClassifiers::Connector>	_connector;
	///
	/// @var connector
	/// @description
	/// Attribute connector has no special properties.
	///
	/// The Connector on which this Message is sent.
	///

	mutable std::shared_ptr<UML::Interactions::Interaction>	_interaction;
	///
	/// @var interaction
	/// @description
	/// Attribute interaction has the following properties:
	///   Subsets attribute UML::CommonStructure::NamedElement::namespace
	///
	/// The enclosing Interaction owning the Message.
	///

	MessageKind	_messageKind;
	///
	/// @var messageKind
	/// @description
	/// Attribute messageKind has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///
	/// The derived kind of the Message (complete, lost, found, or unknown).
	///

	MessageSort	_messageSort;
	///
	/// @var messageSort
	/// @description
	/// Attribute messageSort has no special properties.
	///
	/// The sort of communication reflected by the Message.
	///

	mutable std::shared_ptr<UML::Interactions::MessageEnd>	_receiveEvent;
	///
	/// @var receiveEvent
	/// @description
	/// Attribute receiveEvent has the following properties:
	///   Subsets association A_message_messageEnd
	///
	/// References the Receiving of the Message.
	///

	mutable std::shared_ptr<UML::Interactions::MessageEnd>	_sendEvent;
	///
	/// @var sendEvent
	/// @description
	/// Attribute sendEvent has the following properties:
	///   Subsets association A_message_messageEnd
	///
	/// References the Sending of the Message.
	///

	mutable std::shared_ptr<UML::CommonStructure::NamedElement>	_signature;
	///
	/// @var signature
	/// @description
	/// Attribute signature has no special properties.
	///
	/// The signature of the Message is the specification of its content. It refers either an Operation or a Signal.
	///

public:
	Message(void);
	///
	/// @var argument
	/// @description
	/// Attribute argument has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///   Ordered
	///
	/// The arguments of the Message.
	///
	virtual const std::vector<std::shared_ptr<UML::Values::ValueSpecification>> & 	getArgument(void) const;

	virtual void	addArgument(std::shared_ptr<UML::Values::ValueSpecification> newArgument);
	virtual void	removeArgument(std::shared_ptr<UML::Values::ValueSpecification> oldArgument);
	virtual void	clearArgument(void);

	///
	/// @var connector
	/// @description
	/// Attribute connector has no special properties.
	///
	/// The Connector on which this Message is sent.
	///
	virtual std::shared_ptr<UML::StructuredClassifiers::Connector> 	getConnector(void) const;

	virtual void	setConnector(std::shared_ptr<UML::StructuredClassifiers::Connector> newConnector);
	virtual void	clearConnector(void);

	///
	/// @var interaction
	/// @description
	/// Attribute interaction has the following properties:
	///   Subsets attribute UML::CommonStructure::NamedElement::namespace
	///
	/// The enclosing Interaction owning the Message.
	///
	virtual std::shared_ptr<UML::Interactions::Interaction> 	getInteraction(void) const;

	virtual void	setInteraction(std::shared_ptr<UML::Interactions::Interaction> newInteraction);
	virtual void	clearInteraction(void);

	///
	/// @var messageKind
	/// @description
	/// Attribute messageKind has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///
	/// The derived kind of the Message (complete, lost, found, or unknown).
	///
	virtual MessageKind 	getMessageKind(void) const;

protected:
	virtual void	setMessageKind(MessageKind newMessageKind);
public:
	///
	/// @var messageSort
	/// @description
	/// Attribute messageSort has no special properties.
	///
	/// The sort of communication reflected by the Message.
	///
	virtual MessageSort 	getMessageSort(void) const;

	virtual void	setMessageSort(MessageSort newMessageSort);

	///
	/// @var receiveEvent
	/// @description
	/// Attribute receiveEvent has the following properties:
	///   Subsets association A_message_messageEnd
	///
	/// References the Receiving of the Message.
	///
	virtual std::shared_ptr<UML::Interactions::MessageEnd> 	getReceiveEvent(void) const;

	virtual void	setReceiveEvent(std::shared_ptr<UML::Interactions::MessageEnd> newReceiveEvent);
	virtual void	clearReceiveEvent(void);

	///
	/// @var sendEvent
	/// @description
	/// Attribute sendEvent has the following properties:
	///   Subsets association A_message_messageEnd
	///
	/// References the Sending of the Message.
	///
	virtual std::shared_ptr<UML::Interactions::MessageEnd> 	getSendEvent(void) const;

	virtual void	setSendEvent(std::shared_ptr<UML::Interactions::MessageEnd> newSendEvent);
	virtual void	clearSendEvent(void);

	///
	/// @var signature
	/// @description
	/// Attribute signature has no special properties.
	///
	/// The signature of the Message is the specification of its content. It refers either an Operation or a Signal.
	///
	virtual std::shared_ptr<UML::CommonStructure::NamedElement> 	getSignature(void) const;

	virtual void	setSignature(std::shared_ptr<UML::CommonStructure::NamedElement> newSignature);
	virtual void	clearSignature(void);


	///
	/// @method messageKind
	/// @return MessageKind
	/// @description
	///
	/// This query returns the MessageKind value for this Message.
	///
	virtual MessageKind	messageKind(void);

	///
	/// @method isDistinguishableFrom
	/// @return bool
	/// @param n : const std::shared_ptr<UML::CommonStructure::NamedElement> &
	/// @param ns : const std::shared_ptr<UML::CommonStructure::Namespace> &
	/// @description
	///
	/// The query isDistinguishableFrom() specifies that any two Messages may coexist in the same Namespace, regardless of their names.
	///
	virtual bool	isDistinguishableFrom(const std::shared_ptr<UML::CommonStructure::NamedElement> & n,
	  const std::shared_ptr<UML::CommonStructure::Namespace> & ns);
};

} // Interactions
} // UML

#endif // UML_INTERACTIONS_MESSAGE
