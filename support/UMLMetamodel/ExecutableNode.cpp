///
/// @header UML::Activities::ExecutableNode
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class ExecutableNode
///
/// @description
///
/// An ExecutableNode is an abstract class for ActivityNodes whose execution may be controlled using ControlFlows and to which ExceptionHandlers may be attached.
///

#include <ExecutableNode.h>

#include <ExceptionHandler.h>

UML::Activities::ExecutableNode::ExecutableNode(void)
{
}

const std::vector<std::shared_ptr<UML::Activities::ExceptionHandler>> & UML::Activities::ExecutableNode::getHandler(void) const
{
	return _handler;
}

void UML::Activities::ExecutableNode::addHandler(std::shared_ptr<UML::Activities::ExceptionHandler> newHandler)
{
	for (std::vector<std::shared_ptr<UML::Activities::ExceptionHandler>>::iterator i = _handler.begin();
	  i != _handler.end();
	  i++)
		if (*i == newHandler)
			return;

	_handler.push_back(newHandler);

	addOwnedElement(newHandler);
}

void UML::Activities::ExecutableNode::removeHandler(std::shared_ptr<UML::Activities::ExceptionHandler> oldHandler)
{
	removeOwnedElement(oldHandler);

	for (std::vector<std::shared_ptr<UML::Activities::ExceptionHandler>>::iterator i = _handler.begin();
	  i != _handler.end();
	  i++)
		if (*i == oldHandler)
		{
			_handler.erase(i);
			return;
		}
}

void UML::Activities::ExecutableNode::clearHandler(void)
{
	for (std::vector<std::shared_ptr<UML::Activities::ExceptionHandler>>::iterator i = _handler.begin();
	  i != _handler.end();
	  i++)
	{
		removeOwnedElement(*i);
	}

	_handler.clear();
}
