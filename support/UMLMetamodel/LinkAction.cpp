///
/// @header UML::Actions::LinkAction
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
/// @class LinkAction
///
/// @description
///
/// LinkAction is an abstract class for all Actions that identify the links to be acted on using LinkEndData.
///
/// Rule:  same_pins
/// Description:
///	The inputValue InputPins is the same as the union of all the InputPins referenced by the endData.
/// Body:
///	inputValue->asBag()=endData.allPins()
///
/// Rule:  same_association
/// Description:
///	The ends of the endData must all be from the same Association and include all and only the memberEnds of that association.
/// Body:
///	endData.end = self.association().memberEnd->asBag()
///
/// Rule:  not_static
/// Description:
///	The ends of the endData must not be static.
/// Body:
///	endData->forAll(not end.isStatic)
///

#include <LinkAction.h>

#include <LinkEndData.h>
#include <InputPin.h>
#include <Association.h>

UML::Actions::LinkAction::LinkAction(void)
{
}

const std::vector<std::shared_ptr<UML::Actions::LinkEndData>> & UML::Actions::LinkAction::getEndData(void) const
{
	return _endData;
}

void UML::Actions::LinkAction::addEndData(std::shared_ptr<UML::Actions::LinkEndData> newEndData)
{
	for (std::vector<std::shared_ptr<UML::Actions::LinkEndData>>::iterator i = _endData.begin();
	  i != _endData.end();
	  i++)
		if (*i == newEndData)
			return;

	_endData.push_back(newEndData);

	addOwnedElement(newEndData);
}

void UML::Actions::LinkAction::removeEndData(std::shared_ptr<UML::Actions::LinkEndData> oldEndData)
{
	removeOwnedElement(oldEndData);

	for (std::vector<std::shared_ptr<UML::Actions::LinkEndData>>::iterator i = _endData.begin();
	  i != _endData.end();
	  i++)
		if (*i == oldEndData)
		{
			_endData.erase(i);
			return;
		}
}

void UML::Actions::LinkAction::clearEndData(void)
{
	for (std::vector<std::shared_ptr<UML::Actions::LinkEndData>>::iterator i = _endData.begin();
	  i != _endData.end();
	  i++)
	{
		removeOwnedElement(*i);
	}

	_endData.clear();
}

const std::vector<std::shared_ptr<UML::Actions::InputPin>> & UML::Actions::LinkAction::getInputValue(void) const
{
	return _inputValue;
}

void UML::Actions::LinkAction::addInputValue(std::shared_ptr<UML::Actions::InputPin> newInputValue)
{
	for (std::vector<std::shared_ptr<UML::Actions::InputPin>>::iterator i = _inputValue.begin();
	  i != _inputValue.end();
	  i++)
		if (*i == newInputValue)
			return;

	_inputValue.push_back(newInputValue);

	addInput(newInputValue);
}

void UML::Actions::LinkAction::removeInputValue(std::shared_ptr<UML::Actions::InputPin> oldInputValue)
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

void UML::Actions::LinkAction::clearInputValue(void)
{
	for (std::vector<std::shared_ptr<UML::Actions::InputPin>>::iterator i = _inputValue.begin();
	  i != _inputValue.end();
	  i++)
	{
		removeInput(*i);
	}

	_inputValue.clear();
}

std::shared_ptr<UML::StructuredClassifiers::Association> UML::Actions::LinkAction::association(void)
{
	//
	// Behavior:
	//	result = (endData->asSequence()->first().end.association)
	//
	return std::shared_ptr<UML::StructuredClassifiers::Association>();
}
