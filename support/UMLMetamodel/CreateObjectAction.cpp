///
/// @header UML::Actions::CreateObjectAction
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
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
