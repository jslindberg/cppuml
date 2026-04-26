///
/// @header UML::Classification::Feature
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class Feature
///
/// @description
///
/// A Feature declares a behavioral or structural characteristic of Classifiers.
///

#include <Feature.h>

#include <Classifier.h>

UML::Classification::Feature::Feature(void) :
  _isStatic(false)
{
}

std::shared_ptr<UML::Classification::Classifier> UML::Classification::Feature::getFeaturingClassifier(void) const
{
	return _featuringClassifier;
}

void UML::Classification::Feature::setFeaturingClassifier(std::shared_ptr<UML::Classification::Classifier> newFeaturingClassifier)
{
	_featuringClassifier	= newFeaturingClassifier;

	// Attribute FeaturingClassifier subsets the unnavigable association memberNamespace
}

void UML::Classification::Feature::clearFeaturingClassifier(void)
{
	// Attribute FeaturingClassifier subsets the unnavigable association memberNamespace

	_featuringClassifier.reset();
}

bool UML::Classification::Feature::getIsStatic(void) const
{
	return _isStatic;
}

void UML::Classification::Feature::setIsStatic(bool newIsStatic)
{
	_isStatic	= newIsStatic;
}

void UML::Classification::Feature::clearIsStatic(void)
{
	_isStatic	= false;
}
