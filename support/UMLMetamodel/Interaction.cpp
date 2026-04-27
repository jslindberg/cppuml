///
/// @header UML::Interactions::Interaction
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
/// @class Interaction
///
/// @description
///
/// An Interaction is a unit of Behavior that focuses on the observable exchange of information between connectable elements.
///
/// Rule:  not_contained
/// Description:
///	An Interaction instance must not be contained within another Interaction instance.
/// Body:
///	enclosingInteraction->isEmpty()
///

#include <Interaction.h>

#include <Action.h>
#include <Gate.h>
#include <InteractionFragment.h>
#include <Lifeline.h>
#include <Message.h>

UML::Interactions::Interaction::Interaction(void)
{
}

const std::vector<std::shared_ptr<UML::Actions::Action>> & UML::Interactions::Interaction::getAction(void) const
{
	return _action;
}

void UML::Interactions::Interaction::addAction(std::shared_ptr<UML::Actions::Action> newAction)
{
	for (std::vector<std::shared_ptr<UML::Actions::Action>>::iterator i = _action.begin();
	  i != _action.end();
	  i++)
		if (*i == newAction)
			return;

	_action.push_back(newAction);

	addOwnedElement(newAction);
}

void UML::Interactions::Interaction::removeAction(std::shared_ptr<UML::Actions::Action> oldAction)
{
	removeOwnedElement(oldAction);

	for (std::vector<std::shared_ptr<UML::Actions::Action>>::iterator i = _action.begin();
	  i != _action.end();
	  i++)
		if (*i == oldAction)
		{
			_action.erase(i);
			return;
		}
}

void UML::Interactions::Interaction::clearAction(void)
{
	for (std::vector<std::shared_ptr<UML::Actions::Action>>::iterator i = _action.begin();
	  i != _action.end();
	  i++)
	{
		removeOwnedElement(*i);
	}

	_action.clear();
}

const std::vector<std::shared_ptr<UML::Interactions::Gate>> & UML::Interactions::Interaction::getFormalGate(void) const
{
	return _formalGate;
}

void UML::Interactions::Interaction::addFormalGate(std::shared_ptr<UML::Interactions::Gate> newFormalGate)
{
	for (std::vector<std::shared_ptr<UML::Interactions::Gate>>::iterator i = _formalGate.begin();
	  i != _formalGate.end();
	  i++)
		if (*i == newFormalGate)
			return;

	_formalGate.push_back(newFormalGate);

	addOwnedMember(newFormalGate);
}

void UML::Interactions::Interaction::removeFormalGate(std::shared_ptr<UML::Interactions::Gate> oldFormalGate)
{
	removeOwnedMember(oldFormalGate);

	for (std::vector<std::shared_ptr<UML::Interactions::Gate>>::iterator i = _formalGate.begin();
	  i != _formalGate.end();
	  i++)
		if (*i == oldFormalGate)
		{
			_formalGate.erase(i);
			return;
		}
}

void UML::Interactions::Interaction::clearFormalGate(void)
{
	for (std::vector<std::shared_ptr<UML::Interactions::Gate>>::iterator i = _formalGate.begin();
	  i != _formalGate.end();
	  i++)
	{
		removeOwnedMember(*i);
	}

	_formalGate.clear();
}

const std::vector<std::shared_ptr<UML::Interactions::InteractionFragment>> & UML::Interactions::Interaction::getFragment(void) const
{
	return _fragment;
}

void UML::Interactions::Interaction::addFragment(std::shared_ptr<UML::Interactions::InteractionFragment> newFragment)
{
	for (std::vector<std::shared_ptr<UML::Interactions::InteractionFragment>>::iterator i = _fragment.begin();
	  i != _fragment.end();
	  i++)
		if (*i == newFragment)
			return;

	_fragment.push_back(newFragment);

	addOwnedMember(newFragment);
}

void UML::Interactions::Interaction::removeFragment(std::shared_ptr<UML::Interactions::InteractionFragment> oldFragment)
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

void UML::Interactions::Interaction::clearFragment(void)
{
	for (std::vector<std::shared_ptr<UML::Interactions::InteractionFragment>>::iterator i = _fragment.begin();
	  i != _fragment.end();
	  i++)
	{
		removeOwnedMember(*i);
	}

	_fragment.clear();
}

const std::vector<std::shared_ptr<UML::Interactions::Lifeline>> & UML::Interactions::Interaction::getLifeline(void) const
{
	return _lifeline;
}

void UML::Interactions::Interaction::addLifeline(std::shared_ptr<UML::Interactions::Lifeline> newLifeline)
{
	for (std::vector<std::shared_ptr<UML::Interactions::Lifeline>>::iterator i = _lifeline.begin();
	  i != _lifeline.end();
	  i++)
		if (*i == newLifeline)
			return;

	_lifeline.push_back(newLifeline);

	addOwnedMember(newLifeline);
}

void UML::Interactions::Interaction::removeLifeline(std::shared_ptr<UML::Interactions::Lifeline> oldLifeline)
{
	removeOwnedMember(oldLifeline);

	for (std::vector<std::shared_ptr<UML::Interactions::Lifeline>>::iterator i = _lifeline.begin();
	  i != _lifeline.end();
	  i++)
		if (*i == oldLifeline)
		{
			_lifeline.erase(i);
			return;
		}
}

void UML::Interactions::Interaction::clearLifeline(void)
{
	for (std::vector<std::shared_ptr<UML::Interactions::Lifeline>>::iterator i = _lifeline.begin();
	  i != _lifeline.end();
	  i++)
	{
		removeOwnedMember(*i);
	}

	_lifeline.clear();
}

const std::vector<std::shared_ptr<UML::Interactions::Message>> & UML::Interactions::Interaction::getMessage(void) const
{
	return _message;
}

void UML::Interactions::Interaction::addMessage(std::shared_ptr<UML::Interactions::Message> newMessage)
{
	for (std::vector<std::shared_ptr<UML::Interactions::Message>>::iterator i = _message.begin();
	  i != _message.end();
	  i++)
		if (*i == newMessage)
			return;

	_message.push_back(newMessage);

	addOwnedMember(newMessage);
}

void UML::Interactions::Interaction::removeMessage(std::shared_ptr<UML::Interactions::Message> oldMessage)
{
	removeOwnedMember(oldMessage);

	for (std::vector<std::shared_ptr<UML::Interactions::Message>>::iterator i = _message.begin();
	  i != _message.end();
	  i++)
		if (*i == oldMessage)
		{
			_message.erase(i);
			return;
		}
}

void UML::Interactions::Interaction::clearMessage(void)
{
	for (std::vector<std::shared_ptr<UML::Interactions::Message>>::iterator i = _message.begin();
	  i != _message.end();
	  i++)
	{
		removeOwnedMember(*i);
	}

	_message.clear();
}
