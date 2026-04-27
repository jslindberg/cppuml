///
/// @header UML::Activities::ActivityNode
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
/// @class ActivityNode
///
/// @description
///
/// ActivityNode is an abstract class for points in the flow of an Activity connected by ActivityEdges.
///

#ifndef UML_ACTIVITIES_ACTIVITYNODE
#define UML_ACTIVITIES_ACTIVITYNODE

#include <RedefinableElement.h>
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
		class Activity;
		class ActivityGroup;
		class InterruptibleActivityRegion;
		class ActivityPartition;
		class ActivityEdge;
		class ActivityNode;
	}
	namespace Actions
	{
		class StructuredActivityNode;
	}
	namespace Classification
	{
		class RedefinableElement;
	}
}

namespace UML
{
namespace Activities
{

class ActivityNode :
  public virtual UML::Classification::RedefinableElement
{
protected:
	mutable std::shared_ptr<UML::Activities::Activity>	_activity;
	///
	/// @var activity
	/// @description
	/// Attribute activity has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::owner
	///
	/// The Activity containing the ActivityNode, if it is directly owned by an Activity.
	///

	mutable std::vector<std::shared_ptr<UML::Activities::ActivityGroup>>	_inGroup;
	///
	/// @var inGroup
	/// @description
	/// Attribute inGroup has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///   Derived Union
	///
	/// ActivityGroups containing the ActivityNode.
	///

	mutable std::vector<std::shared_ptr<UML::Activities::InterruptibleActivityRegion>>	_inInterruptibleRegion;
	///
	/// @var inInterruptibleRegion
	/// @description
	/// Attribute inInterruptibleRegion has the following properties:
	///   Subsets attribute UML::Activities::ActivityNode::inGroup
	///
	/// InterruptibleActivityRegions containing the ActivityNode.
	///

	mutable std::vector<std::shared_ptr<UML::Activities::ActivityPartition>>	_inPartition;
	///
	/// @var inPartition
	/// @description
	/// Attribute inPartition has the following properties:
	///   Subsets attribute UML::Activities::ActivityNode::inGroup
	///
	/// ActivityPartitions containing the ActivityNode.
	///

	mutable std::shared_ptr<UML::Actions::StructuredActivityNode>	_inStructuredNode;
	///
	/// @var inStructuredNode
	/// @description
	/// Attribute inStructuredNode has the following properties:
	///   Subsets attribute UML::Activities::ActivityNode::inGroup
	///   Subsets attribute UML::CommonStructure::Element::owner
	///
	/// The StructuredActivityNode containing the ActvityNode, if it is directly owned by a StructuredActivityNode.
	///

	mutable std::vector<std::shared_ptr<UML::Activities::ActivityEdge>>	_incoming;
	///
	/// @var incoming
	/// @description
	/// Attribute incoming has no special properties.
	///
	/// ActivityEdges that have the ActivityNode as their target.
	///

	mutable std::vector<std::shared_ptr<UML::Activities::ActivityEdge>>	_outgoing;
	///
	/// @var outgoing
	/// @description
	/// Attribute outgoing has no special properties.
	///
	/// ActivityEdges that have the ActivityNode as their source.
	///

	mutable std::vector<std::shared_ptr<UML::Activities::ActivityNode>>	_redefinedNode;
	///
	/// @var redefinedNode
	/// @description
	/// Attribute redefinedNode has the following properties:
	///   Subsets attribute UML::Classification::RedefinableElement::redefinedElement
	///
	/// ActivityNodes from a generalization of the Activity containining this ActivityNode that are redefined by this ActivityNode.
	///

public:
	ActivityNode(void);
	///
	/// @var activity
	/// @description
	/// Attribute activity has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::owner
	///
	/// The Activity containing the ActivityNode, if it is directly owned by an Activity.
	///
	virtual std::shared_ptr<UML::Activities::Activity> 	getActivity(void) const;

	virtual void	setActivity(std::shared_ptr<UML::Activities::Activity> newActivity);
	virtual void	clearActivity(void);

	///
	/// @var inGroup
	/// @description
	/// Attribute inGroup has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///   Derived Union
	///
	/// ActivityGroups containing the ActivityNode.
	///
	virtual const std::vector<std::shared_ptr<UML::Activities::ActivityGroup>> & 	getInGroup(void) const;

protected:
	virtual void	addInGroup(std::shared_ptr<UML::Activities::ActivityGroup> newInGroup);
	virtual void	removeInGroup(std::shared_ptr<UML::Activities::ActivityGroup> oldInGroup);
	virtual void	clearInGroup(void);
public:
	///
	/// @var inInterruptibleRegion
	/// @description
	/// Attribute inInterruptibleRegion has the following properties:
	///   Subsets attribute UML::Activities::ActivityNode::inGroup
	///
	/// InterruptibleActivityRegions containing the ActivityNode.
	///
	virtual const std::vector<std::shared_ptr<UML::Activities::InterruptibleActivityRegion>> & 	getInInterruptibleRegion(void) const;

	virtual void	addInInterruptibleRegion(std::shared_ptr<UML::Activities::InterruptibleActivityRegion> newInInterruptibleRegion);
	virtual void	removeInInterruptibleRegion(std::shared_ptr<UML::Activities::InterruptibleActivityRegion> oldInInterruptibleRegion);
	virtual void	clearInInterruptibleRegion(void);

	///
	/// @var inPartition
	/// @description
	/// Attribute inPartition has the following properties:
	///   Subsets attribute UML::Activities::ActivityNode::inGroup
	///
	/// ActivityPartitions containing the ActivityNode.
	///
	virtual const std::vector<std::shared_ptr<UML::Activities::ActivityPartition>> & 	getInPartition(void) const;

	virtual void	addInPartition(std::shared_ptr<UML::Activities::ActivityPartition> newInPartition);
	virtual void	removeInPartition(std::shared_ptr<UML::Activities::ActivityPartition> oldInPartition);
	virtual void	clearInPartition(void);

	///
	/// @var inStructuredNode
	/// @description
	/// Attribute inStructuredNode has the following properties:
	///   Subsets attribute UML::Activities::ActivityNode::inGroup
	///   Subsets attribute UML::CommonStructure::Element::owner
	///
	/// The StructuredActivityNode containing the ActvityNode, if it is directly owned by a StructuredActivityNode.
	///
	virtual std::shared_ptr<UML::Actions::StructuredActivityNode> 	getInStructuredNode(void) const;

	virtual void	setInStructuredNode(std::shared_ptr<UML::Actions::StructuredActivityNode> newInStructuredNode);
	virtual void	clearInStructuredNode(void);

	///
	/// @var incoming
	/// @description
	/// Attribute incoming has no special properties.
	///
	/// ActivityEdges that have the ActivityNode as their target.
	///
	virtual const std::vector<std::shared_ptr<UML::Activities::ActivityEdge>> & 	getIncoming(void) const;

	virtual void	addIncoming(std::shared_ptr<UML::Activities::ActivityEdge> newIncoming);
	virtual void	removeIncoming(std::shared_ptr<UML::Activities::ActivityEdge> oldIncoming);
	virtual void	clearIncoming(void);

	///
	/// @var outgoing
	/// @description
	/// Attribute outgoing has no special properties.
	///
	/// ActivityEdges that have the ActivityNode as their source.
	///
	virtual const std::vector<std::shared_ptr<UML::Activities::ActivityEdge>> & 	getOutgoing(void) const;

	virtual void	addOutgoing(std::shared_ptr<UML::Activities::ActivityEdge> newOutgoing);
	virtual void	removeOutgoing(std::shared_ptr<UML::Activities::ActivityEdge> oldOutgoing);
	virtual void	clearOutgoing(void);

	///
	/// @var redefinedNode
	/// @description
	/// Attribute redefinedNode has the following properties:
	///   Subsets attribute UML::Classification::RedefinableElement::redefinedElement
	///
	/// ActivityNodes from a generalization of the Activity containining this ActivityNode that are redefined by this ActivityNode.
	///
	virtual const std::vector<std::shared_ptr<UML::Activities::ActivityNode>> & 	getRedefinedNode(void) const;

	virtual void	addRedefinedNode(std::shared_ptr<UML::Activities::ActivityNode> newRedefinedNode);
	virtual void	removeRedefinedNode(std::shared_ptr<UML::Activities::ActivityNode> oldRedefinedNode);
	virtual void	clearRedefinedNode(void);


	///
	/// @method containingActivity
	/// @return std::shared_ptr<UML::Activities::Activity>
	/// @description
	///
	/// The Activity that directly or indirectly contains this ActivityNode.
	///
	virtual std::shared_ptr<UML::Activities::Activity>	containingActivity(void);

	///
	/// @method isConsistentWith
	/// @return bool
	/// @param redefiningElement : const std::shared_ptr<UML::Classification::RedefinableElement> &
	///
	virtual bool	isConsistentWith(const std::shared_ptr<UML::Classification::RedefinableElement> & redefiningElement);
};

} // Activities
} // UML

#endif // UML_ACTIVITIES_ACTIVITYNODE
