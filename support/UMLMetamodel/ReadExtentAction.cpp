///
/// @header UML::Actions::ReadExtentAction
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
/// @class ReadExtentAction
///
/// @description
///
/// A ReadExtentAction is an Action that retrieves the current instances of a Classifier.
///
/// Rule:  type_is_classifier
/// Description:
///	The type of the result OutputPin is the classifier.
/// Body:
///	result.type = classifier
///
/// Rule:  multiplicity_of_result
/// Description:
///	The multiplicity of the result OutputPin is 0..*.
/// Body:
///	result.is(0,*)
///

#include <ReadExtentAction.h>

#include <Classifier.h>
#include <OutputPin.h>

UML::Actions::ReadExtentAction::ReadExtentAction(void)
{
}

std::shared_ptr<UML::Classification::Classifier> UML::Actions::ReadExtentAction::getClassifier(void) const
{
	return _classifier;
}

void UML::Actions::ReadExtentAction::setClassifier(std::shared_ptr<UML::Classification::Classifier> newClassifier)
{
	_classifier	= newClassifier;
}

void UML::Actions::ReadExtentAction::clearClassifier(void)
{
	_classifier.reset();
}

std::shared_ptr<UML::Actions::OutputPin> UML::Actions::ReadExtentAction::getResult(void) const
{
	return _result;
}

void UML::Actions::ReadExtentAction::setResult(std::shared_ptr<UML::Actions::OutputPin> newResult)
{
	_result	= newResult;

	addOutput(newResult);
}

void UML::Actions::ReadExtentAction::clearResult(void)
{
	removeOutput(_result);

	_result.reset();
}
