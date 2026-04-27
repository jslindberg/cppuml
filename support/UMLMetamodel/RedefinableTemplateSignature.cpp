///
/// @header UML::Classification::RedefinableTemplateSignature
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
/// @class RedefinableTemplateSignature
///
/// @description
///
/// A RedefinableTemplateSignature supports the addition of formal template parameters in a specialization of a template classifier.
///
/// Rule:  redefines_parents
/// Description:
///	If any of the parent Classifiers are a template, then the extendedSignature must include the signature of that Classifier.
/// Body:
///	classifier.allParents()->forAll(c | c.ownedTemplateSignature->notEmpty() implies self->closure(extendedSignature)->includes(c.ownedTemplateSignature))
///

#include <RedefinableTemplateSignature.h>

#include <Classifier.h>
#include <RedefinableTemplateSignature.h>
#include <RedefinableElement.h>
#include <TemplateParameter.h>

UML::Classification::RedefinableTemplateSignature::RedefinableTemplateSignature(void)
{
}

std::shared_ptr<UML::Classification::Classifier> UML::Classification::RedefinableTemplateSignature::getClassifier(void) const
{
	_classifier	= std::dynamic_pointer_cast<UML::Classification::Classifier>(getTemplateKW());
	return _classifier;
}

void UML::Classification::RedefinableTemplateSignature::setClassifier(std::shared_ptr<UML::Classification::Classifier> newClassifier)
{
	_classifier	= newClassifier;
	setTemplateKW(newClassifier);
}

void UML::Classification::RedefinableTemplateSignature::clearClassifier(void)
{
	_classifier.reset();
	clearTemplateKW();
}

const std::vector<std::shared_ptr<UML::Classification::RedefinableTemplateSignature>> & UML::Classification::RedefinableTemplateSignature::getExtendedSignature(void) const
{
	return _extendedSignature;
}

void UML::Classification::RedefinableTemplateSignature::addExtendedSignature(std::shared_ptr<UML::Classification::RedefinableTemplateSignature> newExtendedSignature)
{
	for (std::vector<std::shared_ptr<UML::Classification::RedefinableTemplateSignature>>::iterator i = _extendedSignature.begin();
	  i != _extendedSignature.end();
	  i++)
		if (*i == newExtendedSignature)
			return;

	_extendedSignature.push_back(newExtendedSignature);

	addRedefinedElement(newExtendedSignature);
}

void UML::Classification::RedefinableTemplateSignature::removeExtendedSignature(std::shared_ptr<UML::Classification::RedefinableTemplateSignature> oldExtendedSignature)
{
	removeRedefinedElement(oldExtendedSignature);

	for (std::vector<std::shared_ptr<UML::Classification::RedefinableTemplateSignature>>::iterator i = _extendedSignature.begin();
	  i != _extendedSignature.end();
	  i++)
		if (*i == oldExtendedSignature)
		{
			_extendedSignature.erase(i);
			return;
		}
}

void UML::Classification::RedefinableTemplateSignature::clearExtendedSignature(void)
{
	for (std::vector<std::shared_ptr<UML::Classification::RedefinableTemplateSignature>>::iterator i = _extendedSignature.begin();
	  i != _extendedSignature.end();
	  i++)
	{
		removeRedefinedElement(*i);
	}

	_extendedSignature.clear();
}

const std::vector<std::shared_ptr<UML::CommonStructure::TemplateParameter>> & UML::Classification::RedefinableTemplateSignature::getInheritedParameter(void) const
{
	return _inheritedParameter;
}

void UML::Classification::RedefinableTemplateSignature::addInheritedParameter(std::shared_ptr<UML::CommonStructure::TemplateParameter> newInheritedParameter)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::TemplateParameter>>::iterator i = _inheritedParameter.begin();
	  i != _inheritedParameter.end();
	  i++)
		if (*i == newInheritedParameter)
			return;

	_inheritedParameter.push_back(newInheritedParameter);

	addParameter(newInheritedParameter);
}

void UML::Classification::RedefinableTemplateSignature::removeInheritedParameter(std::shared_ptr<UML::CommonStructure::TemplateParameter> oldInheritedParameter)
{
	removeParameter(oldInheritedParameter);

	for (std::vector<std::shared_ptr<UML::CommonStructure::TemplateParameter>>::iterator i = _inheritedParameter.begin();
	  i != _inheritedParameter.end();
	  i++)
		if (*i == oldInheritedParameter)
		{
			_inheritedParameter.erase(i);
			return;
		}
}

void UML::Classification::RedefinableTemplateSignature::clearInheritedParameter(void)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::TemplateParameter>>::iterator i = _inheritedParameter.begin();
	  i != _inheritedParameter.end();
	  i++)
	{
		removeParameter(*i);
	}

	_inheritedParameter.clear();
}

std::vector<std::shared_ptr<UML::CommonStructure::TemplateParameter>> UML::Classification::RedefinableTemplateSignature::inheritedParameter(void)
{
	//
	// Behavior:
	//	result = (if extendedSignature->isEmpty() then Set{} else extendedSignature.parameter->asSet() endif)
	//
	return std::vector<std::shared_ptr<UML::CommonStructure::TemplateParameter>>();
}

bool UML::Classification::RedefinableTemplateSignature::isConsistentWith(const std::shared_ptr<UML::Classification::RedefinableElement> & redefiningElement)
{
	//
	// Precondition:
	//	redefiningElement.isRedefinitionContextValid(self)
	//
	//
	// Behavior:
	//	result = (redefiningElement.oclIsKindOf(RedefinableTemplateSignature))
	//
	//
	// Behavior:
	//	redefiningElement.isRedefinitionContextValid(self)
	//
	return 0;
}
