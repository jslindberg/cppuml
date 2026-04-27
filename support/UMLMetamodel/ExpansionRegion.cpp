///
/// @header UML::Actions::ExpansionRegion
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
/// @class ExpansionRegion
///
/// @description
///
/// An ExpansionRegion is a StructuredActivityNode that executes its content multiple times corresponding to elements of input collection(s).
///

#include <ExpansionRegion.h>

#include <ExpansionNode.h>

UML::Actions::ExpansionRegion::ExpansionRegion(void) :
  _mode(ITERATIVE)
{
}

const std::vector<std::shared_ptr<UML::Actions::ExpansionNode>> & UML::Actions::ExpansionRegion::getInputElement(void) const
{
	return _inputElement;
}

void UML::Actions::ExpansionRegion::addInputElement(std::shared_ptr<UML::Actions::ExpansionNode> newInputElement)
{
	for (std::vector<std::shared_ptr<UML::Actions::ExpansionNode>>::iterator i = _inputElement.begin();
	  i != _inputElement.end();
	  i++)
		if (*i == newInputElement)
			return;

	_inputElement.push_back(newInputElement);
}

void UML::Actions::ExpansionRegion::removeInputElement(std::shared_ptr<UML::Actions::ExpansionNode> oldInputElement)
{
	for (std::vector<std::shared_ptr<UML::Actions::ExpansionNode>>::iterator i = _inputElement.begin();
	  i != _inputElement.end();
	  i++)
		if (*i == oldInputElement)
		{
			_inputElement.erase(i);
			return;
		}
}

void UML::Actions::ExpansionRegion::clearInputElement(void)
{
	_inputElement.clear();
}

UML::Actions::ExpansionKind UML::Actions::ExpansionRegion::getMode(void) const
{
	return _mode;
}

void UML::Actions::ExpansionRegion::setMode(ExpansionKind newMode)
{
	_mode	= newMode;
}

const std::vector<std::shared_ptr<UML::Actions::ExpansionNode>> & UML::Actions::ExpansionRegion::getOutputElement(void) const
{
	return _outputElement;
}

void UML::Actions::ExpansionRegion::addOutputElement(std::shared_ptr<UML::Actions::ExpansionNode> newOutputElement)
{
	for (std::vector<std::shared_ptr<UML::Actions::ExpansionNode>>::iterator i = _outputElement.begin();
	  i != _outputElement.end();
	  i++)
		if (*i == newOutputElement)
			return;

	_outputElement.push_back(newOutputElement);
}

void UML::Actions::ExpansionRegion::removeOutputElement(std::shared_ptr<UML::Actions::ExpansionNode> oldOutputElement)
{
	for (std::vector<std::shared_ptr<UML::Actions::ExpansionNode>>::iterator i = _outputElement.begin();
	  i != _outputElement.end();
	  i++)
		if (*i == oldOutputElement)
		{
			_outputElement.erase(i);
			return;
		}
}

void UML::Actions::ExpansionRegion::clearOutputElement(void)
{
	_outputElement.clear();
}
