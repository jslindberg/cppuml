///
/// @header UML::Activities::ActivityPartition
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
/// @class ActivityPartition
///
/// @description
///
/// An ActivityPartition is a kind of ActivityGroup for identifying ActivityNodes that have some characteristic in common.
///
/// Rule:  represents_classifier
/// Description:
///	If a non-external ActivityPartition represents a Classifier and has a superPartition, then the superPartition must represent a Classifier, and the Classifier of the subpartition must be nested (nestedClassifier or ownedBehavior) in the Classifier represented by the superPartition, or be at the contained end of a composition Association with the Classifier represented by the superPartition.
/// Body:
///	(not isExternal and represents.oclIsKindOf(Classifier) and superPartition->notEmpty()) implies
///	(
///	   let representedClassifier : Classifier = represents.oclAsType(Classifier) in
///	     superPartition.represents.oclIsKindOf(Classifier) and
///	      let representedSuperClassifier : Classifier = superPartition.represents.oclAsType(Classifier) in
///	       (representedSuperClassifier.oclIsKindOf(BehavioredClassifier) and representedClassifier.oclIsKindOf(Behavior) and 
///	        representedSuperClassifier.oclAsType(BehavioredClassifier).ownedBehavior->includes(representedClassifier.oclAsType(Behavior))) 
///	       or
///	       (representedSuperClassifier.oclIsKindOf(Class) and  representedSuperClassifier.oclAsType(Class).nestedClassifier->includes(representedClassifier))
///	       or
///	       (Association.allInstances()->exists(a | a.memberEnd->exists(end1 | end1.isComposite and end1.type = representedClassifier and 
///	                                                                      a.memberEnd->exists(end2 | end1<>end2 and end2.type = representedSuperClassifier))))
///	)
///
/// Rule:  represents_property_and_is_contained
/// Description:
///	If an ActivityPartition represents a Property and has a superPartition, then the Property must be of a Classifier represented by the superPartition, or of a Classifier that is the type of a Property represented by the superPartition.
/// Body:
///	(represents.oclIsKindOf(Property) and superPartition->notEmpty()) implies
///	(
///	  (superPartition.represents.oclIsKindOf(Classifier) and represents.owner = superPartition.represents) or 
///	  (superPartition.represents.oclIsKindOf(Property) and represents.owner = superPartition.represents.oclAsType(Property).type)
///	)
///
/// Rule:  represents_property
/// Description:
///	If an ActivityPartition represents a Property and has a superPartition representing a Classifier, then all the other non-external subpartitions of the superPartition must represent Properties directly owned by the same Classifier.
/// Body:
///	(represents.oclIsKindOf(Property) and superPartition->notEmpty() and superPartition.represents.oclIsKindOf(Classifier)) implies
///	(
///	  let representedClassifier : Classifier = superPartition.represents.oclAsType(Classifier)
///	  in
///	    superPartition.subpartition->reject(isExternal)->forAll(p | 
///	       p.represents.oclIsKindOf(Property) and p.owner=representedClassifier)
///	)
///
/// Rule:  dimension_not_contained
/// Description:
///	An ActvivityPartition with isDimension = true may not be contained by another ActivityPartition.
/// Body:
///	isDimension implies superPartition->isEmpty()
///

#include <ActivityPartition.h>

#include <ActivityEdge.h>
#include <ActivityNode.h>
#include <ActivityPartition.h>
#include <Element.h>

UML::Activities::ActivityPartition::ActivityPartition(void) :
  _isDimension(false),
  _isExternal(false)
{
}

const std::vector<std::shared_ptr<UML::Activities::ActivityEdge>> & UML::Activities::ActivityPartition::getEdge(void) const
{
	return _edge;
}

void UML::Activities::ActivityPartition::addEdge(std::shared_ptr<UML::Activities::ActivityEdge> newEdge)
{
	for (std::vector<std::shared_ptr<UML::Activities::ActivityEdge>>::iterator i = _edge.begin();
	  i != _edge.end();
	  i++)
		if (*i == newEdge)
			return;

	_edge.push_back(newEdge);

	addContainedEdge(newEdge);
}

void UML::Activities::ActivityPartition::removeEdge(std::shared_ptr<UML::Activities::ActivityEdge> oldEdge)
{
	removeContainedEdge(oldEdge);

	for (std::vector<std::shared_ptr<UML::Activities::ActivityEdge>>::iterator i = _edge.begin();
	  i != _edge.end();
	  i++)
		if (*i == oldEdge)
		{
			_edge.erase(i);
			return;
		}
}

void UML::Activities::ActivityPartition::clearEdge(void)
{
	for (std::vector<std::shared_ptr<UML::Activities::ActivityEdge>>::iterator i = _edge.begin();
	  i != _edge.end();
	  i++)
	{
		removeContainedEdge(*i);
	}

	_edge.clear();
}

bool UML::Activities::ActivityPartition::getIsDimension(void) const
{
	return _isDimension;
}

void UML::Activities::ActivityPartition::setIsDimension(bool newIsDimension)
{
	_isDimension	= newIsDimension;
}

void UML::Activities::ActivityPartition::clearIsDimension(void)
{
	_isDimension	= false;
}

bool UML::Activities::ActivityPartition::getIsExternal(void) const
{
	return _isExternal;
}

void UML::Activities::ActivityPartition::setIsExternal(bool newIsExternal)
{
	_isExternal	= newIsExternal;
}

void UML::Activities::ActivityPartition::clearIsExternal(void)
{
	_isExternal	= false;
}

const std::vector<std::shared_ptr<UML::Activities::ActivityNode>> & UML::Activities::ActivityPartition::getNode(void) const
{
	return _node;
}

void UML::Activities::ActivityPartition::addNode(std::shared_ptr<UML::Activities::ActivityNode> newNode)
{
	for (std::vector<std::shared_ptr<UML::Activities::ActivityNode>>::iterator i = _node.begin();
	  i != _node.end();
	  i++)
		if (*i == newNode)
			return;

	_node.push_back(newNode);

	addContainedNode(newNode);
}

void UML::Activities::ActivityPartition::removeNode(std::shared_ptr<UML::Activities::ActivityNode> oldNode)
{
	removeContainedNode(oldNode);

	for (std::vector<std::shared_ptr<UML::Activities::ActivityNode>>::iterator i = _node.begin();
	  i != _node.end();
	  i++)
		if (*i == oldNode)
		{
			_node.erase(i);
			return;
		}
}

void UML::Activities::ActivityPartition::clearNode(void)
{
	for (std::vector<std::shared_ptr<UML::Activities::ActivityNode>>::iterator i = _node.begin();
	  i != _node.end();
	  i++)
	{
		removeContainedNode(*i);
	}

	_node.clear();
}

std::shared_ptr<UML::CommonStructure::Element> UML::Activities::ActivityPartition::getRepresents(void) const
{
	return _represents;
}

void UML::Activities::ActivityPartition::setRepresents(std::shared_ptr<UML::CommonStructure::Element> newRepresents)
{
	_represents	= newRepresents;
}

void UML::Activities::ActivityPartition::clearRepresents(void)
{
	_represents.reset();
}

const std::vector<std::shared_ptr<UML::Activities::ActivityPartition>> & UML::Activities::ActivityPartition::getSubpartition(void) const
{
	return _subpartition;
}

void UML::Activities::ActivityPartition::addSubpartition(std::shared_ptr<UML::Activities::ActivityPartition> newSubpartition)
{
	for (std::vector<std::shared_ptr<UML::Activities::ActivityPartition>>::iterator i = _subpartition.begin();
	  i != _subpartition.end();
	  i++)
		if (*i == newSubpartition)
			return;

	_subpartition.push_back(newSubpartition);

	addSubgroup(newSubpartition);
}

void UML::Activities::ActivityPartition::removeSubpartition(std::shared_ptr<UML::Activities::ActivityPartition> oldSubpartition)
{
	removeSubgroup(oldSubpartition);

	for (std::vector<std::shared_ptr<UML::Activities::ActivityPartition>>::iterator i = _subpartition.begin();
	  i != _subpartition.end();
	  i++)
		if (*i == oldSubpartition)
		{
			_subpartition.erase(i);
			return;
		}
}

void UML::Activities::ActivityPartition::clearSubpartition(void)
{
	for (std::vector<std::shared_ptr<UML::Activities::ActivityPartition>>::iterator i = _subpartition.begin();
	  i != _subpartition.end();
	  i++)
	{
		removeSubgroup(*i);
	}

	_subpartition.clear();
}

std::shared_ptr<UML::Activities::ActivityPartition> UML::Activities::ActivityPartition::getSuperPartition(void) const
{
	return _superPartition;
}

void UML::Activities::ActivityPartition::setSuperPartition(std::shared_ptr<UML::Activities::ActivityPartition> newSuperPartition)
{
	_superPartition	= newSuperPartition;

	setSuperGroup(newSuperPartition);
}

void UML::Activities::ActivityPartition::clearSuperPartition(void)
{

	_superPartition.reset();
}
