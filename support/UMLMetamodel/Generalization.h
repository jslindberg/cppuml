///
/// @header UML::Classification::Generalization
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
/// @class Generalization
///
/// @description
///
/// A Generalization is a taxonomic relationship between a more general Classifier and a more specific Classifier. Each instance of the specific Classifier is also an instance of the general Classifier. The specific Classifier inherits the features of the more general Classifier. A Generalization is owned by the specific Classifier.
///

#ifndef UML_CLASSIFICATION_GENERALIZATION
#define UML_CLASSIFICATION_GENERALIZATION

#include <DirectedRelationship.h>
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
		class GeneralizationSet;
	}
}

namespace UML
{
namespace Classification
{

class Generalization :
  public virtual UML::CommonStructure::DirectedRelationship
{
protected:
	mutable std::shared_ptr<UML::Classification::Classifier>	_general;
	///
	/// @var general
	/// @description
	/// Attribute general has the following properties:
	///   Subsets attribute UML::CommonStructure::DirectedRelationship::target
	///
	/// The general classifier in the Generalization relationship.
	///

	mutable std::vector<std::shared_ptr<UML::Classification::GeneralizationSet>>	_generalizationSet;
	///
	/// @var generalizationSet
	/// @description
	/// Attribute generalizationSet has no special properties.
	///
	/// Represents a set of instances of Generalization.  A Generalization may appear in many GeneralizationSets.
	///

	bool	_isSubstitutable;
	///
	/// @var isSubstitutable
	/// @description
	/// Attribute isSubstitutable has no special properties.
	///
	/// Indicates whether the specific Classifier can be used wherever the general Classifier can be used. If true, the execution traces of the specific Classifier shall be a superset of the execution traces of the general Classifier. If false, there is no such constraint on execution traces. If unset, the modeler has not stated whether there is such a constraint or not.
	///

	mutable std::shared_ptr<UML::Classification::Classifier>	_specific;
	///
	/// @var specific
	/// @description
	/// Attribute specific has the following properties:
	///   Subsets attribute UML::CommonStructure::DirectedRelationship::source
	///   Subsets attribute UML::CommonStructure::Element::owner
	///
	/// The specializing Classifier in the Generalization relationship.
	///

public:
	Generalization(void);
	///
	/// @var general
	/// @description
	/// Attribute general has the following properties:
	///   Subsets attribute UML::CommonStructure::DirectedRelationship::target
	///
	/// The general classifier in the Generalization relationship.
	///
	virtual std::shared_ptr<UML::Classification::Classifier> 	getGeneral(void) const;

	virtual void	setGeneral(std::shared_ptr<UML::Classification::Classifier> newGeneral);
	virtual void	clearGeneral(void);

	///
	/// @var generalizationSet
	/// @description
	/// Attribute generalizationSet has no special properties.
	///
	/// Represents a set of instances of Generalization.  A Generalization may appear in many GeneralizationSets.
	///
	virtual const std::vector<std::shared_ptr<UML::Classification::GeneralizationSet>> & 	getGeneralizationSet(void) const;

	virtual void	addGeneralizationSet(std::shared_ptr<UML::Classification::GeneralizationSet> newGeneralizationSet);
	virtual void	removeGeneralizationSet(std::shared_ptr<UML::Classification::GeneralizationSet> oldGeneralizationSet);
	virtual void	clearGeneralizationSet(void);

	///
	/// @var isSubstitutable
	/// @description
	/// Attribute isSubstitutable has no special properties.
	///
	/// Indicates whether the specific Classifier can be used wherever the general Classifier can be used. If true, the execution traces of the specific Classifier shall be a superset of the execution traces of the general Classifier. If false, there is no such constraint on execution traces. If unset, the modeler has not stated whether there is such a constraint or not.
	///
	virtual bool 	getIsSubstitutable(void) const;

	virtual void	setIsSubstitutable(bool newIsSubstitutable);
	virtual void	clearIsSubstitutable(void);

	///
	/// @var specific
	/// @description
	/// Attribute specific has the following properties:
	///   Subsets attribute UML::CommonStructure::DirectedRelationship::source
	///   Subsets attribute UML::CommonStructure::Element::owner
	///
	/// The specializing Classifier in the Generalization relationship.
	///
	virtual std::shared_ptr<UML::Classification::Classifier> 	getSpecific(void) const;

	virtual void	setSpecific(std::shared_ptr<UML::Classification::Classifier> newSpecific);
	virtual void	clearSpecific(void);

};

} // Classification
} // UML

#endif // UML_CLASSIFICATION_GENERALIZATION
