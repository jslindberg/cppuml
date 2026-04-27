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

#include <InstanceSpecification.h>

#include <Classifier.h>
#include <Slot.h>
#include <ValueSpecification.h>

UML::Classification::InstanceSpecification::InstanceSpecification(void)
{
}

const std::vector<std::shared_ptr<UML::Classification::Classifier>> & UML::Classification::InstanceSpecification::getClassifier(void) const
{
	return _classifier;
}

void UML::Classification::InstanceSpecification::addClassifier(std::shared_ptr<UML::Classification::Classifier> newClassifier)
{
	for (std::vector<std::shared_ptr<UML::Classification::Classifier>>::iterator i = _classifier.begin();
	  i != _classifier.end();
	  i++)
		if (*i == newClassifier)
			return;

	_classifier.push_back(newClassifier);
}

void UML::Classification::InstanceSpecification::removeClassifier(std::shared_ptr<UML::Classification::Classifier> oldClassifier)
{
	for (std::vector<std::shared_ptr<UML::Classification::Classifier>>::iterator i = _classifier.begin();
	  i != _classifier.end();
	  i++)
		if (*i == oldClassifier)
		{
			_classifier.erase(i);
			return;
		}
}

void UML::Classification::InstanceSpecification::clearClassifier(void)
{
	_classifier.clear();
}

const std::vector<std::shared_ptr<UML::Classification::Slot>> & UML::Classification::InstanceSpecification::getSlot(void) const
{
	return _slot;
}

void UML::Classification::InstanceSpecification::addSlot(std::shared_ptr<UML::Classification::Slot> newSlot)
{
	for (std::vector<std::shared_ptr<UML::Classification::Slot>>::iterator i = _slot.begin();
	  i != _slot.end();
	  i++)
		if (*i == newSlot)
			return;

	_slot.push_back(newSlot);

	addOwnedElement(newSlot);
}

void UML::Classification::InstanceSpecification::removeSlot(std::shared_ptr<UML::Classification::Slot> oldSlot)
{
	removeOwnedElement(oldSlot);

	for (std::vector<std::shared_ptr<UML::Classification::Slot>>::iterator i = _slot.begin();
	  i != _slot.end();
	  i++)
		if (*i == oldSlot)
		{
			_slot.erase(i);
			return;
		}
}

void UML::Classification::InstanceSpecification::clearSlot(void)
{
	for (std::vector<std::shared_ptr<UML::Classification::Slot>>::iterator i = _slot.begin();
	  i != _slot.end();
	  i++)
	{
		removeOwnedElement(*i);
	}

	_slot.clear();
}

std::shared_ptr<UML::Values::ValueSpecification> UML::Classification::InstanceSpecification::getSpecification(void) const
{
	return _specification;
}

void UML::Classification::InstanceSpecification::setSpecification(std::shared_ptr<UML::Values::ValueSpecification> newSpecification)
{
	_specification	= newSpecification;

	addOwnedElement(newSpecification);
}

void UML::Classification::InstanceSpecification::clearSpecification(void)
{
	removeOwnedElement(_specification);

	_specification.reset();
}
