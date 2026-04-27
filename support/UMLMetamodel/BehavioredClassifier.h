///
/// @header UML::SimpleClassifiers::BehavioredClassifier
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
/// @class BehavioredClassifier
///
/// @description
///
/// A BehavioredClassifier may have InterfaceRealizations, and owns a set of Behaviors one of which may specify the behavior of the BehavioredClassifier itself.
///
/// Rule:  class_behavior
/// Description:
///	If a behavior is classifier behavior, it does not have a specification.
/// Body:
///	classifierBehavior->notEmpty() implies classifierBehavior.specification->isEmpty()
///

#ifndef UML_SIMPLECLASSIFIERS_BEHAVIOREDCLASSIFIER
#define UML_SIMPLECLASSIFIERS_BEHAVIOREDCLASSIFIER

#include <Classifier.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace CommonBehavior
	{
		class Behavior;
	}
	namespace SimpleClassifiers
	{
		class InterfaceRealization;
	}
}

namespace UML
{
namespace SimpleClassifiers
{

class BehavioredClassifier :
  public virtual UML::Classification::Classifier
{
protected:
	mutable std::shared_ptr<UML::CommonBehavior::Behavior>	_classifierBehavior;
	///
	/// @var classifierBehavior
	/// @description
	/// Attribute classifierBehavior has the following properties:
	///   Subsets attribute UML::SimpleClassifiers::BehavioredClassifier::ownedBehavior
	///
	/// A Behavior that specifies the behavior of the BehavioredClassifier itself.
	///

	mutable std::vector<std::shared_ptr<UML::SimpleClassifiers::InterfaceRealization>>	_interfaceRealization;
	///
	/// @var interfaceRealization
	/// @description
	/// Attribute interfaceRealization has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///   Subsets attribute UML::CommonStructure::NamedElement::clientDependency
	///
	/// The set of InterfaceRealizations owned by the BehavioredClassifier. Interface realizations reference the Interfaces of which the BehavioredClassifier is an implementation.
	///

	mutable std::vector<std::shared_ptr<UML::CommonBehavior::Behavior>>	_ownedBehavior;
	///
	/// @var ownedBehavior
	/// @description
	/// Attribute ownedBehavior has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///
	/// Behaviors owned by a BehavioredClassifier.
	///

public:
	BehavioredClassifier(void);
	///
	/// @var classifierBehavior
	/// @description
	/// Attribute classifierBehavior has the following properties:
	///   Subsets attribute UML::SimpleClassifiers::BehavioredClassifier::ownedBehavior
	///
	/// A Behavior that specifies the behavior of the BehavioredClassifier itself.
	///
	virtual std::shared_ptr<UML::CommonBehavior::Behavior> 	getClassifierBehavior(void) const;

	virtual void	setClassifierBehavior(std::shared_ptr<UML::CommonBehavior::Behavior> newClassifierBehavior);
	virtual void	clearClassifierBehavior(void);

	///
	/// @var interfaceRealization
	/// @description
	/// Attribute interfaceRealization has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///   Subsets attribute UML::CommonStructure::NamedElement::clientDependency
	///
	/// The set of InterfaceRealizations owned by the BehavioredClassifier. Interface realizations reference the Interfaces of which the BehavioredClassifier is an implementation.
	///
	virtual const std::vector<std::shared_ptr<UML::SimpleClassifiers::InterfaceRealization>> & 	getInterfaceRealization(void) const;

	virtual void	addInterfaceRealization(std::shared_ptr<UML::SimpleClassifiers::InterfaceRealization> newInterfaceRealization);
	virtual void	removeInterfaceRealization(std::shared_ptr<UML::SimpleClassifiers::InterfaceRealization> oldInterfaceRealization);
	virtual void	clearInterfaceRealization(void);

	///
	/// @var ownedBehavior
	/// @description
	/// Attribute ownedBehavior has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///
	/// Behaviors owned by a BehavioredClassifier.
	///
	virtual const std::vector<std::shared_ptr<UML::CommonBehavior::Behavior>> & 	getOwnedBehavior(void) const;

	virtual void	addOwnedBehavior(std::shared_ptr<UML::CommonBehavior::Behavior> newOwnedBehavior);
	virtual void	removeOwnedBehavior(std::shared_ptr<UML::CommonBehavior::Behavior> oldOwnedBehavior);
	virtual void	clearOwnedBehavior(void);

};

} // SimpleClassifiers
} // UML

#endif // UML_SIMPLECLASSIFIERS_BEHAVIOREDCLASSIFIER
