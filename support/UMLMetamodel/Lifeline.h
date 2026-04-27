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

#ifndef UML_INTERACTIONS_LIFELINE
#define UML_INTERACTIONS_LIFELINE

#include <NamedElement.h>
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
		class InteractionFragment;
		class PartDecomposition;
		class Interaction;
	}
	namespace StructuredClassifiers
	{
		class ConnectableElement;
	}
	namespace Values
	{
		class ValueSpecification;
	}
}

namespace UML
{
namespace Interactions
{

class Lifeline :
  public virtual UML::CommonStructure::NamedElement
{
protected:
	mutable std::vector<std::shared_ptr<UML::Interactions::InteractionFragment>>	_coveredBy;
	///
	/// @var coveredBy
	/// @description
	/// Attribute coveredBy has no special properties.
	///
	/// References the InteractionFragments in which this Lifeline takes part.
	///

	mutable std::shared_ptr<UML::Interactions::PartDecomposition>	_decomposedAs;
	///
	/// @var decomposedAs
	/// @description
	/// Attribute decomposedAs has no special properties.
	///
	/// References the Interaction that represents the decomposition.
	///

	mutable std::shared_ptr<UML::Interactions::Interaction>	_interaction;
	///
	/// @var interaction
	/// @description
	/// Attribute interaction has the following properties:
	///   Subsets attribute UML::CommonStructure::NamedElement::namespace
	///
	/// References the Interaction enclosing this Lifeline.
	///

	mutable std::shared_ptr<UML::StructuredClassifiers::ConnectableElement>	_represents;
	///
	/// @var represents
	/// @description
	/// Attribute represents has no special properties.
	///
	/// References the ConnectableElement within the classifier that contains the enclosing interaction.
	///

	mutable std::shared_ptr<UML::Values::ValueSpecification>	_selector;
	///
	/// @var selector
	/// @description
	/// Attribute selector has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// If the referenced ConnectableElement is multivalued, then this specifies the specific individual part within that set.
	///

public:
	Lifeline(void);
	///
	/// @var coveredBy
	/// @description
	/// Attribute coveredBy has no special properties.
	///
	/// References the InteractionFragments in which this Lifeline takes part.
	///
	virtual const std::vector<std::shared_ptr<UML::Interactions::InteractionFragment>> & 	getCoveredBy(void) const;

	virtual void	addCoveredBy(std::shared_ptr<UML::Interactions::InteractionFragment> newCoveredBy);
	virtual void	removeCoveredBy(std::shared_ptr<UML::Interactions::InteractionFragment> oldCoveredBy);
	virtual void	clearCoveredBy(void);

	///
	/// @var decomposedAs
	/// @description
	/// Attribute decomposedAs has no special properties.
	///
	/// References the Interaction that represents the decomposition.
	///
	virtual std::shared_ptr<UML::Interactions::PartDecomposition> 	getDecomposedAs(void) const;

	virtual void	setDecomposedAs(std::shared_ptr<UML::Interactions::PartDecomposition> newDecomposedAs);
	virtual void	clearDecomposedAs(void);

	///
	/// @var interaction
	/// @description
	/// Attribute interaction has the following properties:
	///   Subsets attribute UML::CommonStructure::NamedElement::namespace
	///
	/// References the Interaction enclosing this Lifeline.
	///
	virtual std::shared_ptr<UML::Interactions::Interaction> 	getInteraction(void) const;

	virtual void	setInteraction(std::shared_ptr<UML::Interactions::Interaction> newInteraction);
	virtual void	clearInteraction(void);

	///
	/// @var represents
	/// @description
	/// Attribute represents has no special properties.
	///
	/// References the ConnectableElement within the classifier that contains the enclosing interaction.
	///
	virtual std::shared_ptr<UML::StructuredClassifiers::ConnectableElement> 	getRepresents(void) const;

	virtual void	setRepresents(std::shared_ptr<UML::StructuredClassifiers::ConnectableElement> newRepresents);
	virtual void	clearRepresents(void);

	///
	/// @var selector
	/// @description
	/// Attribute selector has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// If the referenced ConnectableElement is multivalued, then this specifies the specific individual part within that set.
	///
	virtual std::shared_ptr<UML::Values::ValueSpecification> 	getSelector(void) const;

	virtual void	setSelector(std::shared_ptr<UML::Values::ValueSpecification> newSelector);
	virtual void	clearSelector(void);

};

} // Interactions
} // UML

#endif // UML_INTERACTIONS_LIFELINE
