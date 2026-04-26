///
/// @header UML::Classification::Substitution
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class Substitution
///
/// @description
///
/// A substitution is a relationship between two classifiers signifying that the substituting classifier complies with the contract specified by the contract classifier. This implies that instances of the substituting classifier are runtime substitutable where instances of the contract classifier are expected.
///

#ifndef UML_CLASSIFICATION_SUBSTITUTION
#define UML_CLASSIFICATION_SUBSTITUTION

#include <Realization.h>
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

class Substitution :
  public virtual UML::CommonStructure::Realization
{
protected:
	mutable std::shared_ptr<UML::Classification::Classifier>	_contract;
	///
	/// @var contract
	/// @description
	/// Attribute contract has the following properties:
	///   Subsets attribute UML::CommonStructure::Dependency::supplier
	///
	/// The contract with which the substituting classifier complies.
	///

	mutable std::shared_ptr<UML::Classification::Classifier>	_substitutingClassifier;
	///
	/// @var substitutingClassifier
	/// @description
	/// Attribute substitutingClassifier has the following properties:
	///   Subsets attribute UML::CommonStructure::Dependency::client
	///   Subsets attribute UML::CommonStructure::Element::owner
	///
	/// Instances of the substituting classifier are runtime substitutable where instances of the contract classifier are expected.
	///

public:
	Substitution(void);
	///
	/// @var contract
	/// @description
	/// Attribute contract has the following properties:
	///   Subsets attribute UML::CommonStructure::Dependency::supplier
	///
	/// The contract with which the substituting classifier complies.
	///
	virtual std::shared_ptr<UML::Classification::Classifier> 	getContract(void) const;

	virtual void	setContract(std::shared_ptr<UML::Classification::Classifier> newContract);
	virtual void	clearContract(void);

	///
	/// @var substitutingClassifier
	/// @description
	/// Attribute substitutingClassifier has the following properties:
	///   Subsets attribute UML::CommonStructure::Dependency::client
	///   Subsets attribute UML::CommonStructure::Element::owner
	///
	/// Instances of the substituting classifier are runtime substitutable where instances of the contract classifier are expected.
	///
	virtual std::shared_ptr<UML::Classification::Classifier> 	getSubstitutingClassifier(void) const;

	virtual void	setSubstitutingClassifier(std::shared_ptr<UML::Classification::Classifier> newSubstitutingClassifier);
	virtual void	clearSubstitutingClassifier(void);

};

} // Classification
} // UML

#endif // UML_CLASSIFICATION_SUBSTITUTION