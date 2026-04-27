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

#ifndef UML_ACTIVITIES_ACTIVITYPARTITION
#define UML_ACTIVITIES_ACTIVITYPARTITION

#include <ActivityGroup.h>
#include <ActivitiesEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace Activities
	{
		class ActivityEdge;
		class ActivityNode;
		class ActivityPartition;
	}
	namespace CommonStructure
	{
		class Element;
	}
}

namespace UML
{
namespace Activities
{

class ActivityPartition :
  public virtual ActivityGroup
{
protected:
	mutable std::vector<std::shared_ptr<UML::Activities::ActivityEdge>>	_edge;
	///
	/// @var edge
	/// @description
	/// Attribute edge has the following properties:
	///   Subsets attribute UML::Activities::ActivityGroup::containedEdge
	///
	/// ActivityEdges immediately contained in the ActivityPartition.
	///

	bool	_isDimension;
	///
	/// @var isDimension
	/// @description
	/// Attribute isDimension has no special properties.
	///
	/// Indicates whether the ActivityPartition groups other ActivityPartitions along a dimension.
	///

	bool	_isExternal;
	///
	/// @var isExternal
	/// @description
	/// Attribute isExternal has no special properties.
	///
	/// Indicates whether the ActivityPartition represents an entity to which the partitioning structure does not apply.
	///

	mutable std::vector<std::shared_ptr<UML::Activities::ActivityNode>>	_node;
	///
	/// @var node
	/// @description
	/// Attribute node has the following properties:
	///   Subsets attribute UML::Activities::ActivityGroup::containedNode
	///
	/// ActivityNodes immediately contained in the ActivityPartition.
	///

	mutable std::shared_ptr<UML::CommonStructure::Element>	_represents;
	///
	/// @var represents
	/// @description
	/// Attribute represents has no special properties.
	///
	/// An Element represented by the functionality modeled within the ActivityPartition.
	///

	mutable std::vector<std::shared_ptr<UML::Activities::ActivityPartition>>	_subpartition;
	///
	/// @var subpartition
	/// @description
	/// Attribute subpartition has the following properties:
	///   Subsets attribute UML::Activities::ActivityGroup::subgroup
	///
	/// Other ActivityPartitions immediately contained in this ActivityPartition (as its subgroups).
	///

	mutable std::shared_ptr<UML::Activities::ActivityPartition>	_superPartition;
	///
	/// @var superPartition
	/// @description
	/// Attribute superPartition has the following properties:
	///   Subsets attribute UML::Activities::ActivityGroup::superGroup
	///
	/// Other ActivityPartitions immediately containing this ActivityPartition (as its superGroups).
	///

public:
	ActivityPartition(void);
	///
	/// @var edge
	/// @description
	/// Attribute edge has the following properties:
	///   Subsets attribute UML::Activities::ActivityGroup::containedEdge
	///
	/// ActivityEdges immediately contained in the ActivityPartition.
	///
	virtual const std::vector<std::shared_ptr<UML::Activities::ActivityEdge>> & 	getEdge(void) const;

	virtual void	addEdge(std::shared_ptr<UML::Activities::ActivityEdge> newEdge);
	virtual void	removeEdge(std::shared_ptr<UML::Activities::ActivityEdge> oldEdge);
	virtual void	clearEdge(void);

	///
	/// @var isDimension
	/// @description
	/// Attribute isDimension has no special properties.
	///
	/// Indicates whether the ActivityPartition groups other ActivityPartitions along a dimension.
	///
	virtual bool 	getIsDimension(void) const;

	virtual void	setIsDimension(bool newIsDimension);
	virtual void	clearIsDimension(void);

	///
	/// @var isExternal
	/// @description
	/// Attribute isExternal has no special properties.
	///
	/// Indicates whether the ActivityPartition represents an entity to which the partitioning structure does not apply.
	///
	virtual bool 	getIsExternal(void) const;

	virtual void	setIsExternal(bool newIsExternal);
	virtual void	clearIsExternal(void);

	///
	/// @var node
	/// @description
	/// Attribute node has the following properties:
	///   Subsets attribute UML::Activities::ActivityGroup::containedNode
	///
	/// ActivityNodes immediately contained in the ActivityPartition.
	///
	virtual const std::vector<std::shared_ptr<UML::Activities::ActivityNode>> & 	getNode(void) const;

	virtual void	addNode(std::shared_ptr<UML::Activities::ActivityNode> newNode);
	virtual void	removeNode(std::shared_ptr<UML::Activities::ActivityNode> oldNode);
	virtual void	clearNode(void);

	///
	/// @var represents
	/// @description
	/// Attribute represents has no special properties.
	///
	/// An Element represented by the functionality modeled within the ActivityPartition.
	///
	virtual std::shared_ptr<UML::CommonStructure::Element> 	getRepresents(void) const;

	virtual void	setRepresents(std::shared_ptr<UML::CommonStructure::Element> newRepresents);
	virtual void	clearRepresents(void);

	///
	/// @var subpartition
	/// @description
	/// Attribute subpartition has the following properties:
	///   Subsets attribute UML::Activities::ActivityGroup::subgroup
	///
	/// Other ActivityPartitions immediately contained in this ActivityPartition (as its subgroups).
	///
	virtual const std::vector<std::shared_ptr<UML::Activities::ActivityPartition>> & 	getSubpartition(void) const;

	virtual void	addSubpartition(std::shared_ptr<UML::Activities::ActivityPartition> newSubpartition);
	virtual void	removeSubpartition(std::shared_ptr<UML::Activities::ActivityPartition> oldSubpartition);
	virtual void	clearSubpartition(void);

	///
	/// @var superPartition
	/// @description
	/// Attribute superPartition has the following properties:
	///   Subsets attribute UML::Activities::ActivityGroup::superGroup
	///
	/// Other ActivityPartitions immediately containing this ActivityPartition (as its superGroups).
	///
	virtual std::shared_ptr<UML::Activities::ActivityPartition> 	getSuperPartition(void) const;

	virtual void	setSuperPartition(std::shared_ptr<UML::Activities::ActivityPartition> newSuperPartition);
	virtual void	clearSuperPartition(void);

};

} // Activities
} // UML

#endif // UML_ACTIVITIES_ACTIVITYPARTITION
