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

#ifndef UML_INTERACTIONS_GATE
#define UML_INTERACTIONS_GATE

#include <MessageEnd.h>
#include <InteractionsEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace Interactions
	{
		class Gate;
		class InteractionOperand;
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

class Gate :
  public virtual MessageEnd
{
protected:
public:
	Gate(void);

	///
	/// @method isOutsideCF
	/// @return bool
	/// @description
	///
	/// This query returns true if this Gate is attached to the boundary of a CombinedFragment, and its other end (if present)  is outside of the same CombinedFragment.
	///
	virtual bool	isOutsideCF(void);

	///
	/// @method isInsideCF
	/// @return bool
	/// @description
	///
	/// This query returns true if this Gate is attached to the boundary of a CombinedFragment, and its other end (if present) is inside of an InteractionOperator of the same CombinedFragment.
	///
	virtual bool	isInsideCF(void);

	///
	/// @method isActual
	/// @return bool
	/// @description
	///
	/// This query returns true value if this Gate is an actualGate of an InteractionUse.
	///
	virtual bool	isActual(void);

	///
	/// @method isFormal
	/// @return bool
	/// @description
	///
	/// This query returns true if this Gate is a formalGate of an Interaction.
	///
	virtual bool	isFormal(void);

	///
	/// @method getName
	/// @return std::string
	/// @description
	///
	/// This query returns the name of the gate, either the explicit name (.name) or the constructed name ('out_" or 'in_' concatenated in front of .message.name) if the explicit name is not present.
	///
	virtual std::string	getName(void);

	///
	/// @method matches
	/// @return bool
	/// @param gateToMatch : const std::shared_ptr<UML::Interactions::Gate> &
	/// @description
	///
	/// This query returns true if the name of this Gate matches the name of the in parameter Gate, and the messages for the two Gates correspond. The Message for one Gate (say A) corresponds to the Message for another Gate (say B) if (A and B have the same name value) and (if A is a sendEvent then B is a receiveEvent) and (if A is a receiveEvent then B is a sendEvent) and (A and B have the same messageSort value) and (A and B have the same signature value).
	///
	virtual bool	matches(const std::shared_ptr<UML::Interactions::Gate> & gateToMatch);

	///
	/// @method isDistinguishableFrom
	/// @return bool
	/// @param n : const std::shared_ptr<UML::CommonStructure::NamedElement> &
	/// @param ns : const std::shared_ptr<UML::CommonStructure::Namespace> &
	/// @description
	///
	/// The query isDistinguishableFrom() specifies that two Gates may coexist in the same Namespace, without an explicit name property. The association end formalGate subsets ownedElement, and since the Gate name attribute
	///  is optional, it is allowed to have two formal gates without an explicit name, but having derived names which are distinct.
	///
	virtual bool	isDistinguishableFrom(const std::shared_ptr<UML::CommonStructure::NamedElement> & n,
	  const std::shared_ptr<UML::CommonStructure::Namespace> & ns);

	///
	/// @method getOperand
	/// @return std::shared_ptr<UML::Interactions::InteractionOperand>
	/// @description
	///
	/// If the Gate is an inside Combined Fragment Gate, this operation returns the InteractionOperand that the opposite end of this Gate is included within.
	///
	virtual std::shared_ptr<UML::Interactions::InteractionOperand>	getOperand(void);
};

} // Interactions
} // UML

#endif // UML_INTERACTIONS_GATE
