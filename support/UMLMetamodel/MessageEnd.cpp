///
/// @header UML::Interactions::MessageEnd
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
/// @class MessageEnd
///
/// @description
///
/// MessageEnd is an abstract specialization of NamedElement that represents what can occur at the end of a Message.
///

#include <MessageEnd.h>

#include <Message.h>
#include <MessageEnd.h>
#include <InteractionFragment.h>

UML::Interactions::MessageEnd::MessageEnd(void)
{
}

std::shared_ptr<UML::Interactions::Message> UML::Interactions::MessageEnd::getMessage(void) const
{
	return _message;
}

void UML::Interactions::MessageEnd::setMessage(std::shared_ptr<UML::Interactions::Message> newMessage)
{
	_message	= newMessage;
}

void UML::Interactions::MessageEnd::clearMessage(void)
{
	_message.reset();
}

std::vector<std::shared_ptr<UML::Interactions::MessageEnd>> UML::Interactions::MessageEnd::oppositeEnd(void)
{
	//
	// Precondition:
	//	message->notEmpty()
	//
	//
	// Behavior:
	//	result = (message->asSet().messageEnd->asSet()->excluding(self))
	//
	//
	// Behavior:
	//	message->notEmpty()
	//
	return std::vector<std::shared_ptr<UML::Interactions::MessageEnd>>();
}

bool UML::Interactions::MessageEnd::isSend(void)
{
	//
	// Precondition:
	//	message->notEmpty()
	//
	//
	// Behavior:
	//	message->notEmpty()
	//
	//
	// Behavior:
	//	result = (message.sendEvent->asSet()->includes(self))
	//
	return 0;
}

bool UML::Interactions::MessageEnd::isReceive(void)
{
	//
	// Precondition:
	//	message->notEmpty()
	//
	// <p>message-&gt;notEmpty()</p>
	//
	//
	// Behavior:
	//	message->notEmpty()
	//
	// <p>message-&gt;notEmpty()</p>
	//
	//
	// Behavior:
	//	result = (message.receiveEvent->asSet()->includes(self))
	//
	return 0;
}

std::vector<std::shared_ptr<UML::Interactions::InteractionFragment>> UML::Interactions::MessageEnd::enclosingFragment(void)
{
	//
	// Behavior:
	//	result = (if self->select(oclIsKindOf(Gate))->notEmpty() 
	//	  then -- it is a Gate
	//	  let endGate : Gate = 
	//	    self->select(oclIsKindOf(Gate)).oclAsType(Gate)->asOrderedSet()->first()
	//	    in
	//	    if endGate.isOutsideCF() 
	//	    then endGate.combinedFragment.enclosingInteraction.oclAsType(InteractionFragment)->asSet()->
	//	       union(endGate.combinedFragment.enclosingOperand.oclAsType(InteractionFragment)->asSet())
	//	    else if endGate.isInsideCF() 
	//	      then endGate.combinedFragment.oclAsType(InteractionFragment)->asSet()
	//	      else if endGate.isFormal() 
	//	        then endGate.interaction.oclAsType(InteractionFragment)->asSet()
	//	        else if endGate.isActual() 
	//	          then endGate.interactionUse.enclosingInteraction.oclAsType(InteractionFragment)->asSet()->
	//	       union(endGate.interactionUse.enclosingOperand.oclAsType(InteractionFragment)->asSet())
	//	          else null
	//	          endif
	//	        endif
	//	      endif
	//	    endif
	//	  else -- it is a MessageOccurrenceSpecification
	//	  let endMOS : MessageOccurrenceSpecification  = 
	//	    self->select(oclIsKindOf(MessageOccurrenceSpecification)).oclAsType(MessageOccurrenceSpecification)->asOrderedSet()->first() 
	//	    in
	//	    if endMOS.enclosingInteraction->notEmpty() 
	//	    then endMOS.enclosingInteraction.oclAsType(InteractionFragment)->asSet()
	//	    else endMOS.enclosingOperand.oclAsType(InteractionFragment)->asSet()
	//	    endif
	//	  endif)
	//
	return std::vector<std::shared_ptr<UML::Interactions::InteractionFragment>>();
}
