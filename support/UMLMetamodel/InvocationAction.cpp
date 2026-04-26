///
/// @header UML::Actions::InvocationAction
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class InvocationAction
///
/// @description
///
/// InvocationAction is an abstract class for the various actions that request Behavior invocation.
/// 
///

#include <InvocationAction.h>

#include <InputPin.h>
#include <Port.h>

UML::Actions::InvocationAction::InvocationAction(void)
{
}

const std::vector<std::shared_ptr<UML::Actions::InputPin>> & UML::Actions::InvocationAction::getArgument(void) const
{
	return _argument;
}

void UML::Actions::InvocationAction::addArgument(std::shared_ptr<UML::Actions::InputPin> newArgument)
{
	for (std::vector<std::shared_ptr<UML::Actions::InputPin>>::iterator i = _argument.begin();
	  i != _argument.end();
	  i++)
		if (*i == newArgument)
			return;

	_argument.push_back(newArgument);

	addInput(newArgument);
}

void UML::Actions::InvocationAction::removeArgument(std::shared_ptr<UML::Actions::InputPin> oldArgument)
{
	removeInput(oldArgument);

	for (std::vector<std::shared_ptr<UML::Actions::InputPin>>::iterator i = _argument.begin();
	  i != _argument.end();
	  i++)
		if (*i == oldArgument)
		{
			_argument.erase(i);
			return;
		}
}

void UML::Actions::InvocationAction::clearArgument(void)
{
	for (std::vector<std::shared_ptr<UML::Actions::InputPin>>::iterator i = _argument.begin();
	  i != _argument.end();
	  i++)
	{
		removeInput(*i);
	}

	_argument.clear();
}

std::shared_ptr<UML::StructuredClassifiers::Port> UML::Actions::InvocationAction::getOnPort(void) const
{
	return _onPort;
}

void UML::Actions::InvocationAction::setOnPort(std::shared_ptr<UML::StructuredClassifiers::Port> newOnPort)
{
	_onPort	= newOnPort;
}

void UML::Actions::InvocationAction::clearOnPort(void)
{
	_onPort.reset();
}
