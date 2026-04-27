///
/// @header UML::Interactions::InteractionUse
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
/// @class InteractionUse
///
/// @description
///
/// An InteractionUse refers to an Interaction. The InteractionUse is a shorthand for copying the contents of the referenced Interaction where the InteractionUse is. To be accurate the copying must take into account substituting parameters with arguments and connect the formal Gates with the actual ones.
///
/// Rule:  gates_match
/// Description:
///	Actual Gates of the InteractionUse must match Formal Gates of the referred Interaction. Gates match when their names are equal and their messages correspond.
/// Body:
///	actualGate->notEmpty() implies 
///	refersTo.formalGate->forAll( fg : Gate | self.actualGate->select(matches(fg))->size()=1) and
///	self.actualGate->forAll(ag : Gate | refersTo.formalGate->select(matches(ag))->size()=1)
///
/// Rule:  arguments_are_constants
/// Description:
///	The arguments must only be constants, parameters of the enclosing Interaction or attributes of the classifier owning the enclosing Interaction.
/// Body:
///	<empty>
///
/// Rule:  returnValueRecipient_coverage
/// Description:
///	The returnValueRecipient must be a Property of a ConnectableElement that is represented by a Lifeline covered by this InteractionUse.
/// Body:
///	returnValueRecipient->asSet()->notEmpty() implies
///	let covCE : Set(ConnectableElement) = covered.represents->asSet() in 
///	covCE->notEmpty() and let classes:Set(Classifier) = covCE.type.oclIsKindOf(Classifier).oclAsType(Classifier)->asSet() in 
///	let allProps : Set(Property) = classes.attribute->union(classes.allParents().attribute)->asSet() in 
///	allProps->includes(returnValueRecipient)
///
/// Rule:  arguments_correspond_to_parameters
/// Description:
///	The arguments of the InteractionUse must correspond to parameters of the referred Interaction.
/// Body:
///	<empty>
///
/// Rule:  returnValue_type_recipient_correspondence
/// Description:
///	The type of the returnValue must correspond to the type of the returnValueRecipient.
/// Body:
///	returnValue.type->asSequence()->notEmpty() implies returnValue.type->asSequence()->first() = returnValueRecipient.type->asSequence()->first()
///
/// Rule:  all_lifelines
/// Description:
///	The InteractionUse must cover all Lifelines of the enclosing Interaction that are common with the lifelines covered by the referred Interaction. Lifelines are common if they have the same selector and represents associationEnd values.
/// Body:
///	let parentInteraction : Set(Interaction) = enclosingInteraction->asSet()->
///	union(enclosingOperand.combinedFragment->closure(enclosingOperand.combinedFragment)->
///	collect(enclosingInteraction).oclAsType(Interaction)->asSet()) in
///	parentInteraction->size()=1 and let refInteraction : Interaction = refersTo in
///	parentInteraction.covered-> forAll(intLifeline : Lifeline | refInteraction.covered->
///	forAll( refLifeline : Lifeline | refLifeline.represents = intLifeline.represents and 
///	(
///	( refLifeline.selector.oclIsKindOf(LiteralString) implies
///	  intLifeline.selector.oclIsKindOf(LiteralString) and 
///	  refLifeline.selector.oclAsType(LiteralString).value = intLifeline.selector.oclAsType(LiteralString).value ) and
///	( refLifeline.selector.oclIsKindOf(LiteralInteger) implies
///	  intLifeline.selector.oclIsKindOf(LiteralInteger) and 
///	  refLifeline.selector.oclAsType(LiteralInteger).value = intLifeline.selector.oclAsType(LiteralInteger).value )
///	)
///	 implies self.covered->asSet()->includes(intLifeline)))
///

#ifndef UML_INTERACTIONS_INTERACTIONUSE
#define UML_INTERACTIONS_INTERACTIONUSE

#include <InteractionFragment.h>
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
		class Interaction;
	}
	namespace Values
	{
		class ValueSpecification;
	}
	namespace Classification
	{
		class Property;
	}
}

namespace UML
{
namespace Interactions
{

class InteractionUse :
  public virtual InteractionFragment
{
protected:
	mutable std::vector<std::shared_ptr<UML::Interactions::Gate>>	_actualGate;
	///
	/// @var actualGate
	/// @description
	/// Attribute actualGate has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// The actual gates of the InteractionUse.
	///

	mutable std::vector<std::shared_ptr<UML::Values::ValueSpecification>>	_argument;
	///
	/// @var argument
	/// @description
	/// Attribute argument has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///   Ordered
	///
	/// The actual arguments of the Interaction.
	///

	mutable std::shared_ptr<UML::Interactions::Interaction>	_refersTo;
	///
	/// @var refersTo
	/// @description
	/// Attribute refersTo has no special properties.
	///
	/// Refers to the Interaction that defines its meaning.
	///

	mutable std::shared_ptr<UML::Values::ValueSpecification>	_returnValue;
	///
	/// @var returnValue
	/// @description
	/// Attribute returnValue has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// The value of the executed Interaction.
	///

	mutable std::shared_ptr<UML::Classification::Property>	_returnValueRecipient;
	///
	/// @var returnValueRecipient
	/// @description
	/// Attribute returnValueRecipient has no special properties.
	///
	/// The recipient of the return value.
	///

public:
	InteractionUse(void);
	///
	/// @var actualGate
	/// @description
	/// Attribute actualGate has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// The actual gates of the InteractionUse.
	///
	virtual const std::vector<std::shared_ptr<UML::Interactions::Gate>> & 	getActualGate(void) const;

	virtual void	addActualGate(std::shared_ptr<UML::Interactions::Gate> newActualGate);
	virtual void	removeActualGate(std::shared_ptr<UML::Interactions::Gate> oldActualGate);
	virtual void	clearActualGate(void);

	///
	/// @var argument
	/// @description
	/// Attribute argument has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///   Ordered
	///
	/// The actual arguments of the Interaction.
	///
	virtual const std::vector<std::shared_ptr<UML::Values::ValueSpecification>> & 	getArgument(void) const;

	virtual void	addArgument(std::shared_ptr<UML::Values::ValueSpecification> newArgument);
	virtual void	removeArgument(std::shared_ptr<UML::Values::ValueSpecification> oldArgument);
	virtual void	clearArgument(void);

	///
	/// @var refersTo
	/// @description
	/// Attribute refersTo has no special properties.
	///
	/// Refers to the Interaction that defines its meaning.
	///
	virtual std::shared_ptr<UML::Interactions::Interaction> 	getRefersTo(void) const;

	virtual void	setRefersTo(std::shared_ptr<UML::Interactions::Interaction> newRefersTo);
	virtual void	clearRefersTo(void);

	///
	/// @var returnValue
	/// @description
	/// Attribute returnValue has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// The value of the executed Interaction.
	///
	virtual std::shared_ptr<UML::Values::ValueSpecification> 	getReturnValue(void) const;

	virtual void	setReturnValue(std::shared_ptr<UML::Values::ValueSpecification> newReturnValue);
	virtual void	clearReturnValue(void);

	///
	/// @var returnValueRecipient
	/// @description
	/// Attribute returnValueRecipient has no special properties.
	///
	/// The recipient of the return value.
	///
	virtual std::shared_ptr<UML::Classification::Property> 	getReturnValueRecipient(void) const;

	virtual void	setReturnValueRecipient(std::shared_ptr<UML::Classification::Property> newReturnValueRecipient);
	virtual void	clearReturnValueRecipient(void);

};

} // Interactions
} // UML

#endif // UML_INTERACTIONS_INTERACTIONUSE
