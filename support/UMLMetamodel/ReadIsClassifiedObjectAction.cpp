///
/// @header UML::Actions::ReadIsClassifiedObjectAction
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
/// @class ReadIsClassifiedObjectAction
///
/// @description
///
/// A ReadIsClassifiedObjectAction is an Action that determines whether an object is classified by a given Classifier.
///
/// Rule:  no_type
/// Description:
///	The object InputPin has no type.
/// Body:
///	object.type = null
///
/// Rule:  multiplicity_of_output
/// Description:
///	The multiplicity of the result OutputPin is 1..1.
/// Body:
///	result.is(1,1)
///
/// Rule:  boolean_result
/// Description:
///	The type of the result OutputPin is Boolean.
/// Body:
///	result.type = Boolean
///
/// Rule:  multiplicity_of_input
/// Description:
///	The multiplicity of the object InputPin is 1..1.
/// Body:
///	object.is(1,1)
///

#include <ReadIsClassifiedObjectAction.h>

#include <Classifier.h>
#include <InputPin.h>
#include <OutputPin.h>

UML::Actions::ReadIsClassifiedObjectAction::ReadIsClassifiedObjectAction(void) :
  _isDirect(false)
{
}

std::shared_ptr<UML::Classification::Classifier> UML::Actions::ReadIsClassifiedObjectAction::getClassifier(void) const
{
	return _classifier;
}

void UML::Actions::ReadIsClassifiedObjectAction::setClassifier(std::shared_ptr<UML::Classification::Classifier> newClassifier)
{
	_classifier	= newClassifier;
}

void UML::Actions::ReadIsClassifiedObjectAction::clearClassifier(void)
{
	_classifier.reset();
}

bool UML::Actions::ReadIsClassifiedObjectAction::getIsDirect(void) const
{
	return _isDirect;
}

void UML::Actions::ReadIsClassifiedObjectAction::setIsDirect(bool newIsDirect)
{
	_isDirect	= newIsDirect;
}

void UML::Actions::ReadIsClassifiedObjectAction::clearIsDirect(void)
{
	_isDirect	= false;
}

std::shared_ptr<UML::Actions::InputPin> UML::Actions::ReadIsClassifiedObjectAction::getObject(void) const
{
	return _object;
}

void UML::Actions::ReadIsClassifiedObjectAction::setObject(std::shared_ptr<UML::Actions::InputPin> newObject)
{
	_object	= newObject;

	addInput(newObject);
}

void UML::Actions::ReadIsClassifiedObjectAction::clearObject(void)
{
	removeInput(_object);

	_object.reset();
}

std::shared_ptr<UML::Actions::OutputPin> UML::Actions::ReadIsClassifiedObjectAction::getResult(void) const
{
	return _result;
}

void UML::Actions::ReadIsClassifiedObjectAction::setResult(std::shared_ptr<UML::Actions::OutputPin> newResult)
{
	_result	= newResult;

	addOutput(newResult);
}

void UML::Actions::ReadIsClassifiedObjectAction::clearResult(void)
{
	removeOutput(_result);

	_result.reset();
}
