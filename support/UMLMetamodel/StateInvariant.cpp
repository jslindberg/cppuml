///
/// @header UML::Interactions::StateInvariant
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
