///
/// @header UML::Activities::ExecutableNode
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
