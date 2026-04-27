///
/// @header UML::Interactions::InteractionFragment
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
/// @class InteractionFragment
///
/// @description
///
/// InteractionFragment is an abstract notion of the most general interaction unit. An InteractionFragment is a piece of an Interaction. Each InteractionFragment is conceptually like an Interaction by itself.
///

#include <InteractionFragment.h>

#include <Lifeline.h>
#include <Interaction.h>
#include <InteractionOperand.h>
#include <GeneralOrdering.h>

UML::Interactions::InteractionFragment::InteractionFragment(void)
{
}

const std::vector<std::shared_ptr<UML::Interactions::Lifeline>> & UML::Interactions::InteractionFragment::getCovered(void) const
{
	return _covered;
}

void UML::Interactions::InteractionFragment::addCovered(std::shared_ptr<UML::Interactions::Lifeline> newCovered)
{
	for (std::vector<std::shared_ptr<UML::Interactions::Lifeline>>::iterator i = _covered.begin();
	  i != _covered.end();
	  i++)
		if (*i == newCovered)
			return;

	_covered.push_back(newCovered);
}

void UML::Interactions::InteractionFragment::removeCovered(std::shared_ptr<UML::Interactions::Lifeline> oldCovered)
{
	for (std::vector<std::shared_ptr<UML::Interactions::Lifeline>>::iterator i = _covered.begin();
	  i != _covered.end();
	  i++)
		if (*i == oldCovered)
		{
			_covered.erase(i);
			return;
		}
}

void UML::Interactions::InteractionFragment::clearCovered(void)
{
	_covered.clear();
}

std::shared_ptr<UML::Interactions::Interaction> UML::Interactions::InteractionFragment::getEnclosingInteraction(void) const
{
	return _enclosingInteraction;
}

void UML::Interactions::InteractionFragment::setEnclosingInteraction(std::shared_ptr<UML::Interactions::Interaction> newEnclosingInteraction)
{
	_enclosingInteraction	= newEnclosingInteraction;

	setNamespaceKW(newEnclosingInteraction);
}

void UML::Interactions::InteractionFragment::clearEnclosingInteraction(void)
{
	clearNamespaceKW();

	_enclosingInteraction.reset();
}

std::shared_ptr<UML::Interactions::InteractionOperand> UML::Interactions::InteractionFragment::getEnclosingOperand(void) const
{
	return _enclosingOperand;
}

void UML::Interactions::InteractionFragment::setEnclosingOperand(std::shared_ptr<UML::Interactions::InteractionOperand> newEnclosingOperand)
{
	_enclosingOperand	= newEnclosingOperand;

	setNamespaceKW(newEnclosingOperand);
}

void UML::Interactions::InteractionFragment::clearEnclosingOperand(void)
{
	clearNamespaceKW();

	_enclosingOperand.reset();
}

const std::vector<std::shared_ptr<UML::Interactions::GeneralOrdering>> & UML::Interactions::InteractionFragment::getGeneralOrdering(void) const
{
	return _generalOrdering;
}

void UML::Interactions::InteractionFragment::addGeneralOrdering(std::shared_ptr<UML::Interactions::GeneralOrdering> newGeneralOrdering)
{
	for (std::vector<std::shared_ptr<UML::Interactions::GeneralOrdering>>::iterator i = _generalOrdering.begin();
	  i != _generalOrdering.end();
	  i++)
		if (*i == newGeneralOrdering)
			return;

	_generalOrdering.push_back(newGeneralOrdering);

	addOwnedElement(newGeneralOrdering);
}

void UML::Interactions::InteractionFragment::removeGeneralOrdering(std::shared_ptr<UML::Interactions::GeneralOrdering> oldGeneralOrdering)
{
	removeOwnedElement(oldGeneralOrdering);

	for (std::vector<std::shared_ptr<UML::Interactions::GeneralOrdering>>::iterator i = _generalOrdering.begin();
	  i != _generalOrdering.end();
	  i++)
		if (*i == oldGeneralOrdering)
		{
			_generalOrdering.erase(i);
			return;
		}
}

void UML::Interactions::InteractionFragment::clearGeneralOrdering(void)
{
	for (std::vector<std::shared_ptr<UML::Interactions::GeneralOrdering>>::iterator i = _generalOrdering.begin();
	  i != _generalOrdering.end();
	  i++)
	{
		removeOwnedElement(*i);
	}

	_generalOrdering.clear();
}
