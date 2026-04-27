///
/// @header UML::Activities::ActivityEdge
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
/// @class ActivityEdge
///
/// @description
///
/// An ActivityEdge is an abstract class for directed connections between two ActivityNodes.
///
/// Rule:  source_and_target
/// Description:
///	If an ActivityEdge is directly owned by an Activity, then its source and target must be directly or indirectly contained in the same Activity.
/// Body:
///	activity<>null implies source.containingActivity() = activity and target.containingActivity() = activity
///

#ifndef UML_ACTIVITIES_ACTIVITYEDGE
#define UML_ACTIVITIES_ACTIVITYEDGE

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
		class ActivityPartition;
		class InterruptibleActivityRegion;
		class ActivityEdge;
		class ActivityNode;
	}
	namespace Values
	{
		class ValueSpecification;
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

class ActivityEdge :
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
	/// The Activity containing the ActivityEdge, if it is directly owned by an Activity.
	///

	mutable std::shared_ptr<UML::Values::ValueSpecification>	_guard;
	///
	/// @var guard
	/// @description
	/// Attribute guard has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// A ValueSpecification that is evaluated to determine if a token can traverse the ActivityEdge. If an ActivityEdge has no guard, then there is no restriction on tokens traversing the edge.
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
	/// ActivityGroups containing the ActivityEdge.
	///

	mutable std::vector<std::shared_ptr<UML::Activities::ActivityPartition>>	_inPartition;
	///
	/// @var inPartition
	/// @description
	/// Attribute inPartition has the following properties:
	///   Subsets attribute UML::Activities::ActivityEdge::inGroup
	///
	/// ActivityPartitions containing the ActivityEdge.
	///

	mutable std::shared_ptr<UML::Actions::StructuredActivityNode>	_inStructuredNode;
	///
	/// @var inStructuredNode
	/// @description
	/// Attribute inStructuredNode has the following properties:
	///   Subsets attribute UML::Activities::ActivityEdge::inGroup
	///   Subsets attribute UML::CommonStructure::Element::owner
	///
	/// The StructuredActivityNode containing the ActivityEdge, if it is owned by a StructuredActivityNode.
	///

	mutable std::shared_ptr<UML::Activities::InterruptibleActivityRegion>	_interrupts;
	///
	/// @var interrupts
	/// @description
	/// Attribute interrupts has no special properties.
	///
	/// The InterruptibleActivityRegion for which this ActivityEdge is an interruptingEdge.
	///

	mutable std::vector<std::shared_ptr<UML::Activities::ActivityEdge>>	_redefinedEdge;
	///
	/// @var redefinedEdge
	/// @description
	/// Attribute redefinedEdge has the following properties:
	///   Subsets attribute UML::Classification::RedefinableElement::redefinedElement
	///
	/// ActivityEdges from a generalization of the Activity containing this ActivityEdge that are redefined by this ActivityEdge.
	///

	mutable std::shared_ptr<UML::Activities::ActivityNode>	_source;
	///
	/// @var source
	/// @description
	/// Attribute source has no special properties.
	///
	/// The ActivityNode from which tokens are taken when they traverse the ActivityEdge.
	///

	mutable std::shared_ptr<UML::Activities::ActivityNode>	_target;
	///
	/// @var target
	/// @description
	/// Attribute target has no special properties.
	///
	/// The ActivityNode to which tokens are put when they traverse the ActivityEdge.
	///

	mutable std::shared_ptr<UML::Values::ValueSpecification>	_weight;
	///
	/// @var weight
	/// @description
	/// Attribute weight has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// The minimum number of tokens that must traverse the ActivityEdge at the same time. If no weight is specified, this is equivalent to specifying a constant value of 1.
	///

public:
	ActivityEdge(void);
	///
	/// @var activity
	/// @description
	/// Attribute activity has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::owner
	///
	/// The Activity containing the ActivityEdge, if it is directly owned by an Activity.
	///
	virtual std::shared_ptr<UML::Activities::Activity> 	getActivity(void) const;

	virtual void	setActivity(std::shared_ptr<UML::Activities::Activity> newActivity);
	virtual void	clearActivity(void);

	///
	/// @var guard
	/// @description
	/// Attribute guard has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// A ValueSpecification that is evaluated to determine if a token can traverse the ActivityEdge. If an ActivityEdge has no guard, then there is no restriction on tokens traversing the edge.
	///
	virtual std::shared_ptr<UML::Values::ValueSpecification> 	getGuard(void) const;

	virtual void	setGuard(std::shared_ptr<UML::Values::ValueSpecification> newGuard);
	virtual void	clearGuard(void);

	///
	/// @var inGroup
	/// @description
	/// Attribute inGroup has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///   Derived Union
	///
	/// ActivityGroups containing the ActivityEdge.
	///
	virtual const std::vector<std::shared_ptr<UML::Activities::ActivityGroup>> & 	getInGroup(void) const;

protected:
	virtual void	addInGroup(std::shared_ptr<UML::Activities::ActivityGroup> newInGroup);
	virtual void	removeInGroup(std::shared_ptr<UML::Activities::ActivityGroup> oldInGroup);
	virtual void	clearInGroup(void);
public:
	///
	/// @var inPartition
	/// @description
	/// Attribute inPartition has the following properties:
	///   Subsets attribute UML::Activities::ActivityEdge::inGroup
	///
	/// ActivityPartitions containing the ActivityEdge.
	///
	virtual const std::vector<std::shared_ptr<UML::Activities::ActivityPartition>> & 	getInPartition(void) const;

	virtual void	addInPartition(std::shared_ptr<UML::Activities::ActivityPartition> newInPartition);
	virtual void	removeInPartition(std::shared_ptr<UML::Activities::ActivityPartition> oldInPartition);
	virtual void	clearInPartition(void);

	///
	/// @var inStructuredNode
	/// @description
	/// Attribute inStructuredNode has the following properties:
	///   Subsets attribute UML::Activities::ActivityEdge::inGroup
	///   Subsets attribute UML::CommonStructure::Element::owner
	///
	/// The StructuredActivityNode containing the ActivityEdge, if it is owned by a StructuredActivityNode.
	///
	virtual std::shared_ptr<UML::Actions::StructuredActivityNode> 	getInStructuredNode(void) const;

	virtual void	setInStructuredNode(std::shared_ptr<UML::Actions::StructuredActivityNode> newInStructuredNode);
	virtual void	clearInStructuredNode(void);

	///
	/// @var interrupts
	/// @description
	/// Attribute interrupts has no special properties.
	///
	/// The InterruptibleActivityRegion for which this ActivityEdge is an interruptingEdge.
	///
	virtual std::shared_ptr<UML::Activities::InterruptibleActivityRegion> 	getInterrupts(void) const;

	virtual void	setInterrupts(std::shared_ptr<UML::Activities::InterruptibleActivityRegion> newInterrupts);
	virtual void	clearInterrupts(void);

	///
	/// @var redefinedEdge
	/// @description
	/// Attribute redefinedEdge has the following properties:
	///   Subsets attribute UML::Classification::RedefinableElement::redefinedElement
	///
	/// ActivityEdges from a generalization of the Activity containing this ActivityEdge that are redefined by this ActivityEdge.
	///
	virtual const std::vector<std::shared_ptr<UML::Activities::ActivityEdge>> & 	getRedefinedEdge(void) const;

	virtual void	addRedefinedEdge(std::shared_ptr<UML::Activities::ActivityEdge> newRedefinedEdge);
	virtual void	removeRedefinedEdge(std::shared_ptr<UML::Activities::ActivityEdge> oldRedefinedEdge);
	virtual void	clearRedefinedEdge(void);

	///
	/// @var source
	/// @description
	/// Attribute source has no special properties.
	///
	/// The ActivityNode from which tokens are taken when they traverse the ActivityEdge.
	///
	virtual std::shared_ptr<UML::Activities::ActivityNode> 	getSource(void) const;

	virtual void	setSource(std::shared_ptr<UML::Activities::ActivityNode> newSource);
	virtual void	clearSource(void);

	///
	/// @var target
	/// @description
	/// Attribute target has no special properties.
	///
	/// The ActivityNode to which tokens are put when they traverse the ActivityEdge.
	///
	virtual std::shared_ptr<UML::Activities::ActivityNode> 	getTarget(void) const;

	virtual void	setTarget(std::shared_ptr<UML::Activities::ActivityNode> newTarget);
	virtual void	clearTarget(void);

	///
	/// @var weight
	/// @description
	/// Attribute weight has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// The minimum number of tokens that must traverse the ActivityEdge at the same time. If no weight is specified, this is equivalent to specifying a constant value of 1.
	///
	virtual std::shared_ptr<UML::Values::ValueSpecification> 	getWeight(void) const;

	virtual void	setWeight(std::shared_ptr<UML::Values::ValueSpecification> newWeight);
	virtual void	clearWeight(void);


	///
	/// @method isConsistentWith
	/// @return bool
	/// @param redefiningElement : const std::shared_ptr<UML::Classification::RedefinableElement> &
	///
	virtual bool	isConsistentWith(const std::shared_ptr<UML::Classification::RedefinableElement> & redefiningElement);
};

} // Activities
} // UML

#endif // UML_ACTIVITIES_ACTIVITYEDGE
