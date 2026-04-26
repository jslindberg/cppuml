///
/// @header UML::Interactions::StateInvariant
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class StateInvariant
///
/// @description
///
/// A StateInvariant is a runtime constraint on the participants of the Interaction. It may be used to specify a variety of different kinds of Constraints, such as values of Attributes or Variables, internal or external States, and so on. A StateInvariant is an InteractionFragment and it is placed on a Lifeline.
///

#include <StateInvariant.h>

#include <Lifeline.h>
#include <Constraint.h>

UML::Interactions::StateInvariant::StateInvariant(void)
{
}

std::shared_ptr<UML::Interactions::Lifeline> UML::Interactions::StateInvariant::getCoveredRedefined(void) const
{
	return std::dynamic_pointer_cast<UML::Interactions::Lifeline>(getCovered().empty() ?
	  nullptr : getCovered()[0]);
}

void UML::Interactions::StateInvariant::setCoveredRedefined(std::shared_ptr<UML::Interactions::Lifeline> newCovered)
{
	UML::Interactions::InteractionFragment::clearCovered();
	UML::Interactions::InteractionFragment::addCovered(newCovered);
}

void UML::Interactions::StateInvariant::clearCoveredRedefined(void)
{
	UML::Interactions::InteractionFragment::clearCovered();
}

std::shared_ptr<UML::CommonStructure::Constraint> UML::Interactions::StateInvariant::getInvariant(void) const
{
	return _invariant;
}

void UML::Interactions::StateInvariant::setInvariant(std::shared_ptr<UML::CommonStructure::Constraint> newInvariant)
{
	_invariant	= newInvariant;

	addOwnedElement(newInvariant);
}

void UML::Interactions::StateInvariant::clearInvariant(void)
{
	removeOwnedElement(_invariant);

	_invariant.reset();
}
