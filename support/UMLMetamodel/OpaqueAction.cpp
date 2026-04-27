///
/// @header UML::Actions::OpaqueAction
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
/// @class OpaqueAction
///
/// @description
///
/// An OpaqueAction is an Action whose functionality is not specified within UML.
///
/// Rule:  language_body_size
/// Description:
///	If the language attribute is not empty, then the size of the body and language lists must be the same.
/// Body:
///	language->notEmpty() implies (_'body'->size() = language->size())
///

#include <OpaqueAction.h>

#include <InputPin.h>
#include <OutputPin.h>

UML::Actions::OpaqueAction::OpaqueAction(void)
{
}

const std::vector<std::string> & UML::Actions::OpaqueAction::getBody(void) const
{
	return _body;
}

void UML::Actions::OpaqueAction::addBody(const std::string & newBody)
{
	for (std::vector<std::string>::iterator i = _body.begin();
	  i != _body.end();
	  i++)
		if (*i == newBody)
			return;

	_body.push_back(newBody);
}

void UML::Actions::OpaqueAction::removeBody(const std::string & oldBody)
{
	for (std::vector<std::string>::iterator i = _body.begin();
	  i != _body.end();
	  i++)
		if (*i == oldBody)
		{
			_body.erase(i);
			return;
		}
}

void UML::Actions::OpaqueAction::clearBody(void)
{
	_body.clear();
}

const std::vector<std::shared_ptr<UML::Actions::InputPin>> & UML::Actions::OpaqueAction::getInputValue(void) const
{
	return _inputValue;
}

void UML::Actions::OpaqueAction::addInputValue(std::shared_ptr<UML::Actions::InputPin> newInputValue)
{
	for (std::vector<std::shared_ptr<UML::Actions::InputPin>>::iterator i = _inputValue.begin();
	  i != _inputValue.end();
	  i++)
		if (*i == newInputValue)
			return;

	_inputValue.push_back(newInputValue);

	addInput(newInputValue);
}

void UML::Actions::OpaqueAction::removeInputValue(std::shared_ptr<UML::Actions::InputPin> oldInputValue)
{
	removeInput(oldInputValue);

	for (std::vector<std::shared_ptr<UML::Actions::InputPin>>::iterator i = _inputValue.begin();
	  i != _inputValue.end();
	  i++)
		if (*i == oldInputValue)
		{
			_inputValue.erase(i);
			return;
		}
}

void UML::Actions::OpaqueAction::clearInputValue(void)
{
	for (std::vector<std::shared_ptr<UML::Actions::InputPin>>::iterator i = _inputValue.begin();
	  i != _inputValue.end();
	  i++)
	{
		removeInput(*i);
	}

	_inputValue.clear();
}

const std::vector<std::string> & UML::Actions::OpaqueAction::getLanguage(void) const
{
	return _language;
}

void UML::Actions::OpaqueAction::addLanguage(const std::string & newLanguage)
{
	for (std::vector<std::string>::iterator i = _language.begin();
	  i != _language.end();
	  i++)
		if (*i == newLanguage)
			return;

	_language.push_back(newLanguage);
}

void UML::Actions::OpaqueAction::removeLanguage(const std::string & oldLanguage)
{
	for (std::vector<std::string>::iterator i = _language.begin();
	  i != _language.end();
	  i++)
		if (*i == oldLanguage)
		{
			_language.erase(i);
			return;
		}
}

void UML::Actions::OpaqueAction::clearLanguage(void)
{
	_language.clear();
}

const std::vector<std::shared_ptr<UML::Actions::OutputPin>> & UML::Actions::OpaqueAction::getOutputValue(void) const
{
	return _outputValue;
}

void UML::Actions::OpaqueAction::addOutputValue(std::shared_ptr<UML::Actions::OutputPin> newOutputValue)
{
	for (std::vector<std::shared_ptr<UML::Actions::OutputPin>>::iterator i = _outputValue.begin();
	  i != _outputValue.end();
	  i++)
		if (*i == newOutputValue)
			return;

	_outputValue.push_back(newOutputValue);

	addOutput(newOutputValue);
}

void UML::Actions::OpaqueAction::removeOutputValue(std::shared_ptr<UML::Actions::OutputPin> oldOutputValue)
{
	removeOutput(oldOutputValue);

	for (std::vector<std::shared_ptr<UML::Actions::OutputPin>>::iterator i = _outputValue.begin();
	  i != _outputValue.end();
	  i++)
		if (*i == oldOutputValue)
		{
			_outputValue.erase(i);
			return;
		}
}

void UML::Actions::OpaqueAction::clearOutputValue(void)
{
	for (std::vector<std::shared_ptr<UML::Actions::OutputPin>>::iterator i = _outputValue.begin();
	  i != _outputValue.end();
	  i++)
	{
		removeOutput(*i);
	}

	_outputValue.clear();
}
