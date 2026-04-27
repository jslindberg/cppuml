///
/// @header UML::Classification::Feature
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
