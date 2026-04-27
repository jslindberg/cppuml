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

#include <InteractionUse.h>

#include <Gate.h>
#include <Interaction.h>
#include <ValueSpecification.h>
#include <Property.h>

UML::Interactions::InteractionUse::InteractionUse(void)
{
}

const std::vector<std::shared_ptr<UML::Interactions::Gate>> & UML::Interactions::InteractionUse::getActualGate(void) const
{
	return _actualGate;
}

void UML::Interactions::InteractionUse::addActualGate(std::shared_ptr<UML::Interactions::Gate> newActualGate)
{
	for (std::vector<std::shared_ptr<UML::Interactions::Gate>>::iterator i = _actualGate.begin();
	  i != _actualGate.end();
	  i++)
		if (*i == newActualGate)
			return;

	_actualGate.push_back(newActualGate);

	addOwnedElement(newActualGate);
}

void UML::Interactions::InteractionUse::removeActualGate(std::shared_ptr<UML::Interactions::Gate> oldActualGate)
{
	removeOwnedElement(oldActualGate);

	for (std::vector<std::shared_ptr<UML::Interactions::Gate>>::iterator i = _actualGate.begin();
	  i != _actualGate.end();
	  i++)
		if (*i == oldActualGate)
		{
			_actualGate.erase(i);
			return;
		}
}

void UML::Interactions::InteractionUse::clearActualGate(void)
{
	for (std::vector<std::shared_ptr<UML::Interactions::Gate>>::iterator i = _actualGate.begin();
	  i != _actualGate.end();
	  i++)
	{
		removeOwnedElement(*i);
	}

	_actualGate.clear();
}

const std::vector<std::shared_ptr<UML::Values::ValueSpecification>> & UML::Interactions::InteractionUse::getArgument(void) const
{
	return _argument;
}

void UML::Interactions::InteractionUse::addArgument(std::shared_ptr<UML::Values::ValueSpecification> newArgument)
{
	for (std::vector<std::shared_ptr<UML::Values::ValueSpecification>>::iterator i = _argument.begin();
	  i != _argument.end();
	  i++)
		if (*i == newArgument)
			return;

	_argument.push_back(newArgument);

	addOwnedElement(newArgument);
}

void UML::Interactions::InteractionUse::removeArgument(std::shared_ptr<UML::Values::ValueSpecification> oldArgument)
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

void UML::Interactions::InteractionUse::clearArgument(void)
{
	for (std::vector<std::shared_ptr<UML::Values::ValueSpecification>>::iterator i = _argument.begin();
	  i != _argument.end();
	  i++)
	{
		removeOwnedElement(*i);
	}

	_argument.clear();
}

std::shared_ptr<UML::Interactions::Interaction> UML::Interactions::InteractionUse::getRefersTo(void) const
{
	return _refersTo;
}

void UML::Interactions::InteractionUse::setRefersTo(std::shared_ptr<UML::Interactions::Interaction> newRefersTo)
{
	_refersTo	= newRefersTo;
}

void UML::Interactions::InteractionUse::clearRefersTo(void)
{
	_refersTo.reset();
}

std::shared_ptr<UML::Values::ValueSpecification> UML::Interactions::InteractionUse::getReturnValue(void) const
{
	return _returnValue;
}

void UML::Interactions::InteractionUse::setReturnValue(std::shared_ptr<UML::Values::ValueSpecification> newReturnValue)
{
	_returnValue	= newReturnValue;

	addOwnedElement(newReturnValue);
}

void UML::Interactions::InteractionUse::clearReturnValue(void)
{
	removeOwnedElement(_returnValue);

	_returnValue.reset();
}

std::shared_ptr<UML::Classification::Property> UML::Interactions::InteractionUse::getReturnValueRecipient(void) const
{
	return _returnValueRecipient;
}

void UML::Interactions::InteractionUse::setReturnValueRecipient(std::shared_ptr<UML::Classification::Property> newReturnValueRecipient)
{
	_returnValueRecipient	= newReturnValueRecipient;
}

void UML::Interactions::InteractionUse::clearReturnValueRecipient(void)
{
	_returnValueRecipient.reset();
}
