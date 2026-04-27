///
/// @header UML::Actions::InvocationAction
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
