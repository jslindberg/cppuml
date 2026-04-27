///
/// @header UML::Classification::InstanceSpecification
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
/// @class InstanceSpecification
///
/// @description
///
/// An InstanceSpecification is a model element that represents an instance in a modeled system. An InstanceSpecification can act as a DeploymentTarget in a Deployment relationship, in the case that it represents an instance of a Node. It can also act as a DeployedArtifact, if it represents an instance of an Artifact.
///
/// Rule:  deployment_artifact
/// Description:
///	An InstanceSpecification can act as a DeployedArtifact if it represents an instance of an Artifact.
/// Body:
///	deploymentForArtifact->notEmpty() implies classifier->exists(oclIsKindOf(Artifact))
///
/// Rule:  structural_feature
/// Description:
///	No more than one slot in an InstanceSpecification may have the same definingFeature.
/// Body:
///	classifier->forAll(c | (c.allSlottableFeatures()->forAll(f | slot->select(s | s.definingFeature = f)->size() <= 1)))
///
/// Rule:  defining_feature
/// Description:
///	The definingFeature of each slot is a StructuralFeature related to a classifier of the InstanceSpecification, including direct attributes, inherited attributes, private attributes in generalizations, and memberEnds of Associations, but excluding redefined StructuralFeatures.
/// Body:
///	slot->forAll(s | classifier->exists (c | c.allSlottableFeatures()->includes (s.definingFeature)))
///
/// Rule:  deployment_target
/// Description:
///	An InstanceSpecification can act as a DeploymentTarget if it represents an instance of a Node and functions as a part in the internal structure of an encompassing Node.
/// Body:
///	deployment->notEmpty() implies classifier->exists(node | node.oclIsKindOf(Node) and Node.allInstances()->exists(n | n.part->exists(p | p.type = node)))
///

#ifndef UML_CLASSIFICATION_INSTANCESPECIFICATION
#define UML_CLASSIFICATION_INSTANCESPECIFICATION

#include <DeploymentTarget.h>
#include <PackageableElement.h>
#include <DeployedArtifact.h>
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
		class Slot;
	}
	namespace Values
	{
		class ValueSpecification;
	}
}

namespace UML
{
namespace Classification
{

class InstanceSpecification :
  public virtual UML::Deployments::DeploymentTarget,
  public virtual UML::CommonStructure::PackageableElement,
  public virtual UML::Deployments::DeployedArtifact
{
protected:
	mutable std::vector<std::shared_ptr<UML::Classification::Classifier>>	_classifier;
	///
	/// @var classifier
	/// @description
	/// Attribute classifier has no special properties.
	///
	/// The Classifier or Classifiers of the represented instance. If multiple Classifiers are specified, the instance is classified by all of them.
	///

	mutable std::vector<std::shared_ptr<UML::Classification::Slot>>	_slot;
	///
	/// @var slot
	/// @description
	/// Attribute slot has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// A Slot giving the value or values of a StructuralFeature of the instance. An InstanceSpecification can have one Slot per StructuralFeature of its Classifiers, including inherited features. It is not necessary to model a Slot for every StructuralFeature, in which case the InstanceSpecification is a partial description.
	///

	mutable std::shared_ptr<UML::Values::ValueSpecification>	_specification;
	///
	/// @var specification
	/// @description
	/// Attribute specification has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// A specification of how to compute, derive, or construct the instance.
	///

public:
	InstanceSpecification(void);
	///
	/// @var classifier
	/// @description
	/// Attribute classifier has no special properties.
	///
	/// The Classifier or Classifiers of the represented instance. If multiple Classifiers are specified, the instance is classified by all of them.
	///
	virtual const std::vector<std::shared_ptr<UML::Classification::Classifier>> & 	getClassifier(void) const;

	virtual void	addClassifier(std::shared_ptr<UML::Classification::Classifier> newClassifier);
	virtual void	removeClassifier(std::shared_ptr<UML::Classification::Classifier> oldClassifier);
	virtual void	clearClassifier(void);

	///
	/// @var slot
	/// @description
	/// Attribute slot has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// A Slot giving the value or values of a StructuralFeature of the instance. An InstanceSpecification can have one Slot per StructuralFeature of its Classifiers, including inherited features. It is not necessary to model a Slot for every StructuralFeature, in which case the InstanceSpecification is a partial description.
	///
	virtual const std::vector<std::shared_ptr<UML::Classification::Slot>> & 	getSlot(void) const;

	virtual void	addSlot(std::shared_ptr<UML::Classification::Slot> newSlot);
	virtual void	removeSlot(std::shared_ptr<UML::Classification::Slot> oldSlot);
	virtual void	clearSlot(void);

	///
	/// @var specification
	/// @description
	/// Attribute specification has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// A specification of how to compute, derive, or construct the instance.
	///
	virtual std::shared_ptr<UML::Values::ValueSpecification> 	getSpecification(void) const;

	virtual void	setSpecification(std::shared_ptr<UML::Values::ValueSpecification> newSpecification);
	virtual void	clearSpecification(void);

};

} // Classification
} // UML

#endif // UML_CLASSIFICATION_INSTANCESPECIFICATION
