///
/// @header UML::Interactions::InteractionOperand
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
/// @class InteractionOperand
///
/// @description
///
/// An InteractionOperand is contained in a CombinedFragment. An InteractionOperand represents one operand of the expression given by the enclosing CombinedFragment.
///
/// Rule:  guard_contain_references
/// Description:
///	The guard must contain only references to values local to the Lifeline on which it resides, or values global to the whole Interaction.
/// Body:
///	<empty>
///
/// Rule:  guard_directly_prior
/// Description:
///	The guard must be placed directly prior to (above) the OccurrenceSpecification that will become the first OccurrenceSpecification within this InteractionOperand.
/// Body:
///	<empty>
///

#include <InteractionOperand.h>

#include <InteractionFragment.h>
#include <InteractionConstraint.h>

UML::Interactions::InteractionOperand::InteractionOperand(void)
{
}

const std::vector<std::shared_ptr<UML::Interactions::InteractionFragment>> & UML::Interactions::InteractionOperand::getFragment(void) const
{
	return _fragment;
}

void UML::Interactions::InteractionOperand::addFragment(std::shared_ptr<UML::Interactions::InteractionFragment> newFragment)
{
	for (std::vector<std::shared_ptr<UML::Interactions::InteractionFragment>>::iterator i = _fragment.begin();
	  i != _fragment.end();
	  i++)
		if (*i == newFragment)
			return;

	_fragment.push_back(newFragment);

	addOwnedMember(newFragment);
}

void UML::Interactions::InteractionOperand::removeFragment(std::shared_ptr<UML::Interactions::InteractionFragment> oldFragment)
{
	removeOwnedMember(oldFragment);

	for (std::vector<std::shared_ptr<UML::Interactions::InteractionFragment>>::iterator i = _fragment.begin();
	  i != _fragment.end();
	  i++)
		if (*i == oldFragment)
		{
			_fragment.erase(i);
			return;
		}
}

void UML::Interactions::InteractionOperand::clearFragment(void)
{
	for (std::vector<std::shared_ptr<UML::Interactions::InteractionFragment>>::iterator i = _fragment.begin();
	  i != _fragment.end();
	  i++)
	{
		removeOwnedMember(*i);
	}

	_fragment.clear();
}

std::shared_ptr<UML::Interactions::InteractionConstraint> UML::Interactions::InteractionOperand::getGuard(void) const
{
	return _guard;
}

void UML::Interactions::InteractionOperand::setGuard(std::shared_ptr<UML::Interactions::InteractionConstraint> newGuard)
{
	_guard	= newGuard;

	addOwnedElement(newGuard);
}

void UML::Interactions::InteractionOperand::clearGuard(void)
{
	removeOwnedElement(_guard);

	_guard.reset();
}
