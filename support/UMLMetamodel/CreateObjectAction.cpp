///
/// @header UML::Actions::CreateObjectAction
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
/// @class CreateObjectAction
///
/// @description
///
/// A CreateObjectAction is an Action that creates an instance of the specified Classifier.
///
/// Rule:  classifier_not_abstract
/// Description:
///	The classifier cannot be abstract.
/// Body:
///	not classifier.isAbstract 
///
/// Rule:  multiplicity
/// Description:
///	The multiplicity of the result OutputPin is 1..1.
/// Body:
///	result.is(1,1)
///
/// Rule:  classifier_not_association_class
/// Description:
///	The classifier cannot be an AssociationClass.
/// Body:
///	not classifier.oclIsKindOf(AssociationClass)
///
/// Rule:  same_type
/// Description:
///	The type of the result OutputPin must be the same as the classifier of the CreateObjectAction.
/// Body:
///	result.type = classifier
///

#include <CreateObjectAction.h>

#include <Classifier.h>
#include <OutputPin.h>

UML::Actions::CreateObjectAction::CreateObjectAction(void)
{
}

std::shared_ptr<UML::Classification::Classifier> UML::Actions::CreateObjectAction::getClassifier(void) const
{
	return _classifier;
}

void UML::Actions::CreateObjectAction::setClassifier(std::shared_ptr<UML::Classification::Classifier> newClassifier)
{
	_classifier	= newClassifier;
}

void UML::Actions::CreateObjectAction::clearClassifier(void)
{
	_classifier.reset();
}

std::shared_ptr<UML::Actions::OutputPin> UML::Actions::CreateObjectAction::getResult(void) const
{
	return _result;
}

void UML::Actions::CreateObjectAction::setResult(std::shared_ptr<UML::Actions::OutputPin> newResult)
{
	_result	= newResult;

	addOutput(newResult);
}

void UML::Actions::CreateObjectAction::clearResult(void)
{
	removeOutput(_result);

	_result.reset();
}
