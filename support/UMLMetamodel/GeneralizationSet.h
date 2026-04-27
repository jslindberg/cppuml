///
/// @header UML::Classification::GeneralizationSet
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
/// @class GeneralizationSet
///
/// @description
///
/// A GeneralizationSet is a PackageableElement whose instances represent sets of Generalization relationships.
///
/// Rule:  generalization_same_classifier
/// Description:
///	Every Generalization associated with a particular GeneralizationSet must have the same general Classifier.
/// Body:
///	generalization->collect(general)->asSet()->size() <= 1
///
/// Rule:  maps_to_generalization_set
/// Description:
///	The Classifier that maps to a GeneralizationSet may neither be a specific nor a general Classifier in any of the Generalization relationships defined for that GeneralizationSet. In other words, a power type may not be an instance of itself nor may its instances be its subclasses.
/// Body:
///	powertype <> null implies generalization->forAll( gen | 
///	    not (gen.general = powertype) and not gen.general.allParents()->includes(powertype) and not (gen.specific = powertype) and not powertype.allParents()->includes(gen.specific)
///	  )
///

#ifndef UML_CLASSIFICATION_GENERALIZATIONSET
#define UML_CLASSIFICATION_GENERALIZATIONSET

#include <PackageableElement.h>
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
		class Generalization;
		class Classifier;
	}
}

namespace UML
{
namespace Classification
{

class GeneralizationSet :
  public virtual UML::CommonStructure::PackageableElement
{
protected:
	mutable std::vector<std::shared_ptr<UML::Classification::Generalization>>	_generalization;
	///
	/// @var generalization
	/// @description
	/// Attribute generalization has no special properties.
	///
	/// Designates the instances of Generalization that are members of this GeneralizationSet.
	///

	bool	_isCovering;
	///
	/// @var isCovering
	/// @description
	/// Attribute isCovering has no special properties.
	///
	/// Indicates (via the associated Generalizations) whether or not the set of specific Classifiers are covering for a particular general classifier. When isCovering is true, every instance of a particular general Classifier is also an instance of at least one of its specific Classifiers for the GeneralizationSet. When isCovering is false, there are one or more instances of the particular general Classifier that are not instances of at least one of its specific Classifiers defined for the GeneralizationSet.
	///

	bool	_isDisjoint;
	///
	/// @var isDisjoint
	/// @description
	/// Attribute isDisjoint has no special properties.
	///
	/// Indicates whether or not the set of specific Classifiers in a Generalization relationship have instance in common. If isDisjoint is true, the specific Classifiers for a particular GeneralizationSet have no members in common; that is, their intersection is empty. If isDisjoint is false, the specific Classifiers in a particular GeneralizationSet have one or more members in common; that is, their intersection is not empty.
	///

	mutable std::shared_ptr<UML::Classification::Classifier>	_powertype;
	///
	/// @var powertype
	/// @description
	/// Attribute powertype has no special properties.
	///
	/// Designates the Classifier that is defined as the power type for the associated GeneralizationSet, if there is one.
	///

public:
	GeneralizationSet(void);
	///
	/// @var generalization
	/// @description
	/// Attribute generalization has no special properties.
	///
	/// Designates the instances of Generalization that are members of this GeneralizationSet.
	///
	virtual const std::vector<std::shared_ptr<UML::Classification::Generalization>> & 	getGeneralization(void) const;

	virtual void	addGeneralization(std::shared_ptr<UML::Classification::Generalization> newGeneralization);
	virtual void	removeGeneralization(std::shared_ptr<UML::Classification::Generalization> oldGeneralization);
	virtual void	clearGeneralization(void);

	///
	/// @var isCovering
	/// @description
	/// Attribute isCovering has no special properties.
	///
	/// Indicates (via the associated Generalizations) whether or not the set of specific Classifiers are covering for a particular general classifier. When isCovering is true, every instance of a particular general Classifier is also an instance of at least one of its specific Classifiers for the GeneralizationSet. When isCovering is false, there are one or more instances of the particular general Classifier that are not instances of at least one of its specific Classifiers defined for the GeneralizationSet.
	///
	virtual bool 	getIsCovering(void) const;

	virtual void	setIsCovering(bool newIsCovering);
	virtual void	clearIsCovering(void);

	///
	/// @var isDisjoint
	/// @description
	/// Attribute isDisjoint has no special properties.
	///
	/// Indicates whether or not the set of specific Classifiers in a Generalization relationship have instance in common. If isDisjoint is true, the specific Classifiers for a particular GeneralizationSet have no members in common; that is, their intersection is empty. If isDisjoint is false, the specific Classifiers in a particular GeneralizationSet have one or more members in common; that is, their intersection is not empty.
	///
	virtual bool 	getIsDisjoint(void) const;

	virtual void	setIsDisjoint(bool newIsDisjoint);
	virtual void	clearIsDisjoint(void);

	///
	/// @var powertype
	/// @description
	/// Attribute powertype has no special properties.
	///
	/// Designates the Classifier that is defined as the power type for the associated GeneralizationSet, if there is one.
	///
	virtual std::shared_ptr<UML::Classification::Classifier> 	getPowertype(void) const;

	virtual void	setPowertype(std::shared_ptr<UML::Classification::Classifier> newPowertype);
	virtual void	clearPowertype(void);

};

} // Classification
} // UML

#endif // UML_CLASSIFICATION_GENERALIZATIONSET
