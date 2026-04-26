///
/// @header UML::Interactions::ConsiderIgnoreFragment
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class ConsiderIgnoreFragment
///
/// @description
///
/// A ConsiderIgnoreFragment is a kind of CombinedFragment that is used for the consider and ignore cases, which require lists of pertinent Messages to be specified.
///
/// Rule:  consider_or_ignore
/// Description:
///	The interaction operator of a ConsiderIgnoreFragment must be either 'consider' or 'ignore'.
/// Body:
///	(interactionOperator =  InteractionOperatorKind::consider) or (interactionOperator =  InteractionOperatorKind::ignore)
///
/// Rule:  type
/// Description:
///	The NamedElements must be of a type of element that can be a signature for a message (i.e.., an Operation, or a Signal).
/// Body:
///	message->forAll(m | m.oclIsKindOf(Operation) or m.oclIsKindOf(Signal))
///

#include <ConsiderIgnoreFragment.h>

#include <NamedElement.h>

UML::Interactions::ConsiderIgnoreFragment::ConsiderIgnoreFragment(void)
{
}

const std::vector<std::shared_ptr<UML::CommonStructure::NamedElement>> & UML::Interactions::ConsiderIgnoreFragment::getMessage(void) const
{
	return _message;
}

void UML::Interactions::ConsiderIgnoreFragment::addMessage(std::shared_ptr<UML::CommonStructure::NamedElement> newMessage)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::NamedElement>>::iterator i = _message.begin();
	  i != _message.end();
	  i++)
		if (*i == newMessage)
			return;

	_message.push_back(newMessage);
}

void UML::Interactions::ConsiderIgnoreFragment::removeMessage(std::shared_ptr<UML::CommonStructure::NamedElement> oldMessage)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::NamedElement>>::iterator i = _message.begin();
	  i != _message.end();
	  i++)
		if (*i == oldMessage)
		{
			_message.erase(i);
			return;
		}
}

void UML::Interactions::ConsiderIgnoreFragment::clearMessage(void)
{
	_message.clear();
}
