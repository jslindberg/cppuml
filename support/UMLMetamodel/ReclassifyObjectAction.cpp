///
/// @header UML::Actions::ReclassifyObjectAction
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
/// @class ReclassifyObjectAction
///
/// @description
///
/// A ReclassifyObjectAction is an Action that changes the Classifiers that classify an object.
///
/// Rule:  input_pin
/// Description:
///	The object InputPin has no type.
/// Body:
///	object.type = null
///
/// Rule:  classifier_not_abstract
/// Description:
///	None of the newClassifiers may be abstract.
/// Body:
///	not newClassifier->exists(isAbstract)
///
/// Rule:  multiplicity
/// Description:
///	The multiplicity of the object InputPin is 1..1.
/// Body:
///	object.is(1,1)
///

#include <ReclassifyObjectAction.h>

#include <Classifier.h>
#include <InputPin.h>

UML::Actions::ReclassifyObjectAction::ReclassifyObjectAction(void) :
  _isReplaceAll(false)
{
}

bool UML::Actions::ReclassifyObjectAction::getIsReplaceAll(void) const
{
	return _isReplaceAll;
}

void UML::Actions::ReclassifyObjectAction::setIsReplaceAll(bool newIsReplaceAll)
{
	_isReplaceAll	= newIsReplaceAll;
}

void UML::Actions::ReclassifyObjectAction::clearIsReplaceAll(void)
{
	_isReplaceAll	= false;
}

const std::vector<std::shared_ptr<UML::Classification::Classifier>> & UML::Actions::ReclassifyObjectAction::getNewClassifier(void) const
{
	return _newClassifier;
}

void UML::Actions::ReclassifyObjectAction::addNewClassifier(std::shared_ptr<UML::Classification::Classifier> newNewClassifier)
{
	for (std::vector<std::shared_ptr<UML::Classification::Classifier>>::iterator i = _newClassifier.begin();
	  i != _newClassifier.end();
	  i++)
		if (*i == newNewClassifier)
			return;

	_newClassifier.push_back(newNewClassifier);
}

void UML::Actions::ReclassifyObjectAction::removeNewClassifier(std::shared_ptr<UML::Classification::Classifier> oldNewClassifier)
{
	for (std::vector<std::shared_ptr<UML::Classification::Classifier>>::iterator i = _newClassifier.begin();
	  i != _newClassifier.end();
	  i++)
		if (*i == oldNewClassifier)
		{
			_newClassifier.erase(i);
			return;
		}
}

void UML::Actions::ReclassifyObjectAction::clearNewClassifier(void)
{
	_newClassifier.clear();
}

std::shared_ptr<UML::Actions::InputPin> UML::Actions::ReclassifyObjectAction::getObject(void) const
{
	return _object;
}

void UML::Actions::ReclassifyObjectAction::setObject(std::shared_ptr<UML::Actions::InputPin> newObject)
{
	_object	= newObject;

	addInput(newObject);
}

void UML::Actions::ReclassifyObjectAction::clearObject(void)
{
	removeInput(_object);

	_object.reset();
}

const std::vector<std::shared_ptr<UML::Classification::Classifier>> & UML::Actions::ReclassifyObjectAction::getOldClassifier(void) const
{
	return _oldClassifier;
}

void UML::Actions::ReclassifyObjectAction::addOldClassifier(std::shared_ptr<UML::Classification::Classifier> newOldClassifier)
{
	for (std::vector<std::shared_ptr<UML::Classification::Classifier>>::iterator i = _oldClassifier.begin();
	  i != _oldClassifier.end();
	  i++)
		if (*i == newOldClassifier)
			return;

	_oldClassifier.push_back(newOldClassifier);
}

void UML::Actions::ReclassifyObjectAction::removeOldClassifier(std::shared_ptr<UML::Classification::Classifier> oldOldClassifier)
{
	for (std::vector<std::shared_ptr<UML::Classification::Classifier>>::iterator i = _oldClassifier.begin();
	  i != _oldClassifier.end();
	  i++)
		if (*i == oldOldClassifier)
		{
			_oldClassifier.erase(i);
			return;
		}
}

void UML::Actions::ReclassifyObjectAction::clearOldClassifier(void)
{
	_oldClassifier.clear();
}
