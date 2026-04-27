///
/// @header UML::Interactions::Lifeline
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
/// @class Lifeline
///
/// @description
///
/// A Lifeline represents an individual participant in the Interaction. While parts and structural features may have multiplicity greater than 1, Lifelines represent only one interacting entity.
///
/// Rule:  selector_specified
/// Description:
///	The selector for a Lifeline must only be specified if the referenced Part is multivalued.
/// Body:
///	 self.selector->notEmpty() = (self.represents.oclIsKindOf(MultiplicityElement) and self.represents.oclAsType(MultiplicityElement).isMultivalued())
///
/// Rule:  interaction_uses_share_lifeline
/// Description:
///	If a lifeline is in an Interaction referred to by an InteractionUse in an enclosing Interaction,  and that lifeline is common with another lifeline in an Interaction referred to by another InteractonUse within that same enclosing Interaction, it must be common to a lifeline within that enclosing Interaction. By common Lifelines we mean Lifelines with the same selector and represents associations.
/// 
/// Body:
///	let intUses : Set(InteractionUse) = interaction.interactionUse  in 
///	intUses->forAll
///	( iuse : InteractionUse | 
///	let usingInteraction : Set(Interaction)  = iuse.enclosingInteraction->asSet()
///	->union(
///	iuse.enclosingOperand.combinedFragment->asSet()->closure(enclosingOperand.combinedFragment).enclosingInteraction->asSet()
///	               ) 
///	in
///	let peerUses : Set(InteractionUse) = usingInteraction.fragment->select(oclIsKindOf(InteractionUse)).oclAsType(InteractionUse)->asSet()
///	->union(
///	usingInteraction.fragment->select(oclIsKindOf(CombinedFragment)).oclAsType(CombinedFragment)->asSet()
///	->closure(operand.fragment->select(oclIsKindOf(CombinedFragment)).oclAsType(CombinedFragment)).operand.fragment->
///	select(oclIsKindOf(InteractionUse)).oclAsType(InteractionUse)->asSet()
///	               )->excluding(iuse)
///	 in
///	peerUses->forAll( peerUse : InteractionUse |
///	 peerUse.refersTo.lifeline->forAll( l : Lifeline | (l.represents = self.represents and 
///	 ( self.selector.oclIsKindOf(LiteralString) implies
///	  l.selector.oclIsKindOf(LiteralString) and 
///	  self.selector.oclAsType(LiteralString).value = l.selector.oclAsType(LiteralString).value )
///	  and 
///	( self.selector.oclIsKindOf(LiteralInteger) implies
///	  l.selector.oclIsKindOf(LiteralInteger) and 
///	  self.selector.oclAsType(LiteralInteger).value = l.selector.oclAsType(LiteralInteger).value )
///	)  
///	implies
///	 usingInteraction.lifeline->select(represents = self.represents and
///	 ( self.selector.oclIsKindOf(LiteralString) implies
///	  l.selector.oclIsKindOf(LiteralString) and 
///	  self.selector.oclAsType(LiteralString).value = l.selector.oclAsType(LiteralString).value )
///	and 
///	( self.selector.oclIsKindOf(LiteralInteger) implies
///	  l.selector.oclIsKindOf(LiteralInteger) and 
///	  self.selector.oclAsType(LiteralInteger).value = l.selector.oclAsType(LiteralInteger).value )
///	)
///	                                                )
///	                    )
///	)
///
/// Rule:  same_classifier
/// Description:
///	The classifier containing the referenced ConnectableElement must be the same classifier, or an ancestor, of the classifier that contains the interaction enclosing this lifeline.
/// Body:
///	represents.namespace->closure(namespace)->includes(interaction._'context')
///
/// Rule:  selector_int_or_string
/// Description:
///	The selector value, if present, must be a LiteralString or a LiteralInteger 
/// Body:
///	self.selector->notEmpty() implies 
///	self.selector.oclIsKindOf(LiteralInteger) or 
///	self.selector.oclIsKindOf(LiteralString)
///

#include <Lifeline.h>

#include <InteractionFragment.h>
#include <PartDecomposition.h>
#include <Interaction.h>
#include <ConnectableElement.h>
#include <ValueSpecification.h>

UML::Interactions::Lifeline::Lifeline(void)
{
}

const std::vector<std::shared_ptr<UML::Interactions::InteractionFragment>> & UML::Interactions::Lifeline::getCoveredBy(void) const
{
	return _coveredBy;
}

void UML::Interactions::Lifeline::addCoveredBy(std::shared_ptr<UML::Interactions::InteractionFragment> newCoveredBy)
{
	for (std::vector<std::shared_ptr<UML::Interactions::InteractionFragment>>::iterator i = _coveredBy.begin();
	  i != _coveredBy.end();
	  i++)
		if (*i == newCoveredBy)
			return;

	_coveredBy.push_back(newCoveredBy);
}

void UML::Interactions::Lifeline::removeCoveredBy(std::shared_ptr<UML::Interactions::InteractionFragment> oldCoveredBy)
{
	for (std::vector<std::shared_ptr<UML::Interactions::InteractionFragment>>::iterator i = _coveredBy.begin();
	  i != _coveredBy.end();
	  i++)
		if (*i == oldCoveredBy)
		{
			_coveredBy.erase(i);
			return;
		}
}

void UML::Interactions::Lifeline::clearCoveredBy(void)
{
	_coveredBy.clear();
}

std::shared_ptr<UML::Interactions::PartDecomposition> UML::Interactions::Lifeline::getDecomposedAs(void) const
{
	return _decomposedAs;
}

void UML::Interactions::Lifeline::setDecomposedAs(std::shared_ptr<UML::Interactions::PartDecomposition> newDecomposedAs)
{
	_decomposedAs	= newDecomposedAs;
}

void UML::Interactions::Lifeline::clearDecomposedAs(void)
{
	_decomposedAs.reset();
}

std::shared_ptr<UML::Interactions::Interaction> UML::Interactions::Lifeline::getInteraction(void) const
{
	return _interaction;
}

void UML::Interactions::Lifeline::setInteraction(std::shared_ptr<UML::Interactions::Interaction> newInteraction)
{
	_interaction	= newInteraction;

	setNamespaceKW(newInteraction);
}

void UML::Interactions::Lifeline::clearInteraction(void)
{
	clearNamespaceKW();

	_interaction.reset();
}

std::shared_ptr<UML::StructuredClassifiers::ConnectableElement> UML::Interactions::Lifeline::getRepresents(void) const
{
	return _represents;
}

void UML::Interactions::Lifeline::setRepresents(std::shared_ptr<UML::StructuredClassifiers::ConnectableElement> newRepresents)
{
	_represents	= newRepresents;
}

void UML::Interactions::Lifeline::clearRepresents(void)
{
	_represents.reset();
}

std::shared_ptr<UML::Values::ValueSpecification> UML::Interactions::Lifeline::getSelector(void) const
{
	return _selector;
}

void UML::Interactions::Lifeline::setSelector(std::shared_ptr<UML::Values::ValueSpecification> newSelector)
{
	_selector	= newSelector;

	addOwnedElement(newSelector);
}

void UML::Interactions::Lifeline::clearSelector(void)
{
	removeOwnedElement(_selector);

	_selector.reset();
}
