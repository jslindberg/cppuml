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

#ifndef UML_CLASSIFICATION_FEATURE
#define UML_CLASSIFICATION_FEATURE

#include <RedefinableElement.h>
#include <ClassificationEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace Classification
	{
		class Classifier;
	}
}

namespace UML
{
namespace Classification
{

class Feature :
  public virtual RedefinableElement
{
protected:
	mutable std::shared_ptr<UML::Classification::Classifier>	_featuringClassifier;
	///
	/// @var featuringClassifier
	/// @description
	/// Attribute featuringClassifier has the following properties:
	///   Subsets association A_member_memberNamespace
	///   Derived
	///   Read Only
	///   Derived Union
	///
	/// The Classifiers that have this Feature as a feature.
	///

	bool	_isStatic;
	///
	/// @var isStatic
	/// @description
	/// Attribute isStatic has no special properties.
	///
	/// Specifies whether this Feature characterizes individual instances classified by the Classifier (false) or the Classifier itself (true).
	///

public:
	Feature(void);
	///
	/// @var featuringClassifier
	/// @description
	/// Attribute featuringClassifier has the following properties:
	///   Subsets association A_member_memberNamespace
	///   Derived
	///   Read Only
	///   Derived Union
	///
	/// The Classifiers that have this Feature as a feature.
	///
	virtual std::shared_ptr<UML::Classification::Classifier> 	getFeaturingClassifier(void) const;

protected:
	virtual void	setFeaturingClassifier(std::shared_ptr<UML::Classification::Classifier> newFeaturingClassifier);
	virtual void	clearFeaturingClassifier(void);
public:
	///
	/// @var isStatic
	/// @description
	/// Attribute isStatic has no special properties.
	///
	/// Specifies whether this Feature characterizes individual instances classified by the Classifier (false) or the Classifier itself (true).
	///
	virtual bool 	getIsStatic(void) const;

	virtual void	setIsStatic(bool newIsStatic);
	virtual void	clearIsStatic(void);

};

} // Classification
} // UML

#endif // UML_CLASSIFICATION_FEATURE
