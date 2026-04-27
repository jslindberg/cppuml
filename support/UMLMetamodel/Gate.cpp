///
/// @header UML::Interactions::Gate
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
/// @class Gate
///
/// @description
///
/// A Gate is a MessageEnd which serves as a connection point for relating a Message which has a MessageEnd (sendEvent / receiveEvent) outside an InteractionFragment with another Message which has a MessageEnd (receiveEvent / sendEvent)  inside that InteractionFragment.
///
/// Rule:  actual_gate_matched
/// Description:
///	If this Gate is an actualGate, it must have exactly one matching formalGate within the referred Interaction.
/// Body:
///	interactionUse->notEmpty() implies interactionUse.refersTo.formalGate->select(matches(self))->size()=1
///
/// Rule:  inside_cf_matched
/// Description:
///	If this Gate is inside a CombinedFragment, it must have exactly one matching Gate which is outside of that CombinedFragment.
/// Body:
///	isInsideCF() implies combinedFragment.cfragmentGate->select(isOutsideCF() and matches(self))->size()=1
///
/// Rule:  outside_cf_matched
/// Description:
///	If this Gate is outside an 'alt' CombinedFragment,  for every InteractionOperator inside that CombinedFragment there must be exactly one matching Gate inside the CombindedFragment with its opposing end enclosed by that InteractionOperator. If this Gate is outside CombinedFragment with operator other than 'alt',   there must be exactly one matching Gate inside that CombinedFragment.
/// Body:
///	isOutsideCF() implies
///	 if self.combinedFragment.interactionOperator->asOrderedSet()->first() = InteractionOperatorKind::alt
///	 then self.combinedFragment.operand->forAll(op : InteractionOperand |
///	 self.combinedFragment.cfragmentGate->select(isInsideCF() and 
///	 oppositeEnd().enclosingFragment()->includes(self.combinedFragment) and matches(self))->size()=1)
///	 else  self.combinedFragment.cfragmentGate->select(isInsideCF() and matches(self))->size()=1
///	 endif
///
/// Rule:  formal_gate_distinguishable
/// Description:
///	isFormal() implies that no other formalGate of the parent Interaction returns the same getName() as returned for self
/// Body:
///	isFormal() implies interaction.formalGate->select(getName() = self.getName())->size()=1
///
/// Rule:  actual_gate_distinguishable
/// Description:
///	isActual() implies that no other actualGate of the parent InteractionUse returns the same getName() as returned for self
/// Body:
///	isActual() implies interactionUse.actualGate->select(getName() = self.getName())->size()=1
///
/// Rule:  outside_cf_gate_distinguishable
/// Description:
///	isOutsideCF() implies that no other outside cfragmentGate of the parent CombinedFragment returns the same getName() as returned for self
/// Body:
///	isOutsideCF() implies combinedFragment.cfragmentGate->select(getName() = self.getName())->size()=1
///
/// Rule:  inside_cf_gate_distinguishable
/// Description:
///	isInsideCF() implies that no other inside cfragmentGate attached to a message with its other end in the same InteractionOperator as self, returns the same getName() as returned for self
/// Body:
///	isInsideCF() implies
///	let selfOperand : InteractionOperand = self.getOperand() in
///	  combinedFragment.cfragmentGate->select(isInsideCF() and getName() = self.getName())->select(getOperand() = selfOperand)->size()=1
///

#include <Gate.h>

#include <Gate.h>
#include <InteractionOperand.h>
#include <NamedElement.h>
#include <Namespace.h>

UML::Interactions::Gate::Gate(void)
{
}

bool UML::Interactions::Gate::isOutsideCF(void)
{
	//
	// Behavior:
	//	result = (self.oppositeEnd()-> notEmpty() and combinedFragment->notEmpty() implies
	//	  let oppEnd : MessageEnd = self.oppositeEnd()->asOrderedSet()->first() in
	//	  if oppEnd.oclIsKindOf(MessageOccurrenceSpecification) 
	//	  then let oppMOS : MessageOccurrenceSpecification = oppEnd.oclAsType(MessageOccurrenceSpecification)
	//	  in  self.combinedFragment.enclosingInteraction.oclAsType(InteractionFragment)->asSet()->
	//	       union(self.combinedFragment.enclosingOperand.oclAsType(InteractionFragment)->asSet()) =
	//	       oppMOS.enclosingInteraction.oclAsType(InteractionFragment)->asSet()->
	//	       union(oppMOS.enclosingOperand.oclAsType(InteractionFragment)->asSet())
	//	  else let oppGate : Gate = oppEnd.oclAsType(Gate) 
	//	  in self.combinedFragment.enclosingInteraction.oclAsType(InteractionFragment)->asSet()->
	//	       union(self.combinedFragment.enclosingOperand.oclAsType(InteractionFragment)->asSet()) =
	//	       oppGate.combinedFragment.enclosingInteraction.oclAsType(InteractionFragment)->asSet()->
	//	       union(oppGate.combinedFragment.enclosingOperand.oclAsType(InteractionFragment)->asSet())
	//	  endif)
	//
	return 0;
}

bool UML::Interactions::Gate::isInsideCF(void)
{
	//
	// Behavior:
	//	result = (self.oppositeEnd()-> notEmpty() and combinedFragment->notEmpty() implies
	//	  let oppEnd : MessageEnd = self.oppositeEnd()->asOrderedSet()->first() in
	//	  if oppEnd.oclIsKindOf(MessageOccurrenceSpecification)
	//	  then let oppMOS : MessageOccurrenceSpecification
	//	  = oppEnd.oclAsType(MessageOccurrenceSpecification)
	//	  in combinedFragment = oppMOS.enclosingOperand.combinedFragment
	//	  else let oppGate : Gate = oppEnd.oclAsType(Gate)
	//	  in combinedFragment = oppGate.combinedFragment.enclosingOperand.combinedFragment
	//	  endif)
	//
	return 0;
}

bool UML::Interactions::Gate::isActual(void)
{
	//
	// Behavior:
	//	result = (interactionUse->notEmpty())
	//
	return 0;
}

bool UML::Interactions::Gate::isFormal(void)
{
	//
	// Behavior:
	//	result = (interaction->notEmpty())
	//
	// <p>interaction-&gt;notEmpty()</p>
	//
	return 0;
}

std::string UML::Interactions::Gate::getName(void)
{
	//
	// Behavior:
	//	result = (if name->notEmpty() then name->asOrderedSet()->first()
	//	  else  if isActual() or isOutsideCF() 
	//	    then if isSend() 
	//	      then 'out_'.concat(self.message.name->asOrderedSet()->first())
	//	      else 'in_'.concat(self.message.name->asOrderedSet()->first())
	//	      endif
	//	    else if isSend()
	//	      then 'in_'.concat(self.message.name->asOrderedSet()->first())
	//	      else 'out_'.concat(self.message.name->asOrderedSet()->first())
	//	      endif
	//	    endif
	//	  endif)
	//
	return std::string();
}

bool UML::Interactions::Gate::matches(const std::shared_ptr<UML::Interactions::Gate> & gateToMatch)
{
	//
	// Behavior:
	//	result = (self.getName() = gateToMatch.getName() and 
	//	  self.message.messageSort = gateToMatch.message.messageSort and
	//	  self.message.name = gateToMatch.message.name and
	//	  self.message.sendEvent->includes(self) implies gateToMatch.message.receiveEvent->includes(gateToMatch)  and
	//	  self.message.receiveEvent->includes(self) implies gateToMatch.message.sendEvent->includes(gateToMatch) and
	//	  self.message.signature = gateToMatch.message.signature)
	//
	return 0;
}

bool UML::Interactions::Gate::isDistinguishableFrom(const std::shared_ptr<UML::CommonStructure::NamedElement> & n,
	  const std::shared_ptr<UML::CommonStructure::Namespace> & ns)
{
	//
	// Behavior:
	//	result = (true)
	//
	return 0;
}

std::shared_ptr<UML::Interactions::InteractionOperand> UML::Interactions::Gate::getOperand(void)
{
	//
	// Behavior:
	//	result = (if isInsideCF() then
	//	    let oppEnd : MessageEnd = self.oppositeEnd()->asOrderedSet()->first() in
	//	      if oppEnd.oclIsKindOf(MessageOccurrenceSpecification)
	//	      then let oppMOS : MessageOccurrenceSpecification = oppEnd.oclAsType(MessageOccurrenceSpecification)
	//	          in oppMOS.enclosingOperand->asOrderedSet()->first()
	//	      else let oppGate : Gate = oppEnd.oclAsType(Gate)
	//	          in oppGate.combinedFragment.enclosingOperand->asOrderedSet()->first()
	//	      endif
	//	    else null
	//	  endif)
	//
	return std::shared_ptr<UML::Interactions::InteractionOperand>();
}
