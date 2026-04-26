///
/// @header UML::Classification::Generalization
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class Generalization
///
/// @description
///
/// A Generalization is a taxonomic relationship between a more general Classifier and a more specific Classifier. Each instance of the specific Classifier is also an instance of the general Classifier. The specific Classifier inherits the features of the more general Classifier. A Generalization is owned by the specific Classifier.
///

#include <Generalization.h>

#include <Classifier.h>
#include <GeneralizationSet.h>

UML::Classification::Generalization::Generalization(void) :
  _isSubstitutable(false)
{
}

std::shared_ptr<UML::Classification::Classifier> UML::Classification::Generalization::getGeneral(void) const
{
	return _general;
}

void UML::Classification::Generalization::setGeneral(std::shared_ptr<UML::Classification::Classifier> newGeneral)
{
	_general	= newGeneral;

	addTarget(newGeneral);
}

void UML::Classification::Generalization::clearGeneral(void)
{
	removeTarget(_general);

	_general.reset();
}

const std::vector<std::shared_ptr<UML::Classification::GeneralizationSet>> & UML::Classification::Generalization::getGeneralizationSet(void) const
{
	return _generalizationSet;
}

void UML::Classification::Generalization::addGeneralizationSet(std::shared_ptr<UML::Classification::GeneralizationSet> newGeneralizationSet)
{
	for (std::vector<std::shared_ptr<UML::Classification::GeneralizationSet>>::iterator i = _generalizationSet.begin();
	  i != _generalizationSet.end();
	  i++)
		if (*i == newGeneralizationSet)
			return;

	_generalizationSet.push_back(newGeneralizationSet);
}

void UML::Classification::Generalization::removeGeneralizationSet(std::shared_ptr<UML::Classification::GeneralizationSet> oldGeneralizationSet)
{
	for (std::vector<std::shared_ptr<UML::Classification::GeneralizationSet>>::iterator i = _generalizationSet.begin();
	  i != _generalizationSet.end();
	  i++)
		if (*i == oldGeneralizationSet)
		{
			_generalizationSet.erase(i);
			return;
		}
}

void UML::Classification::Generalization::clearGeneralizationSet(void)
{
	_generalizationSet.clear();
}

bool UML::Classification::Generalization::getIsSubstitutable(void) const
{
	return _isSubstitutable;
}

void UML::Classification::Generalization::setIsSubstitutable(bool newIsSubstitutable)
{
	_isSubstitutable	= newIsSubstitutable;
}

void UML::Classification::Generalization::clearIsSubstitutable(void)
{
	_isSubstitutable	= false;
}

std::shared_ptr<UML::Classification::Classifier> UML::Classification::Generalization::getSpecific(void) const
{
	return _specific;
}

void UML::Classification::Generalization::setSpecific(std::shared_ptr<UML::Classification::Classifier> newSpecific)
{
	_specific	= newSpecific;

	addSource(newSpecific);
	setOwner(newSpecific);
}

void UML::Classification::Generalization::clearSpecific(void)
{
	removeSource(_specific);

	_specific.reset();
}
