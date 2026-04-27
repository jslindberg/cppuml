///
/// @header UML::Activities::ActivityGroup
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
/// @class ActivityGroup
///
/// @description
///
/// ActivityGroup is an abstract class for defining sets of ActivityNodes and ActivityEdges in an Activity.
///
/// Rule:  nodes_and_edges
/// Description:
///	All containedNodes and containeEdges of an ActivityGroup must be in the same Activity as the group.
/// Body:
///	containedNode->forAll(activity = self.containingActivity()) and 
///	containedEdge->forAll(activity = self.containingActivity())
///
/// Rule:  not_contained
/// Description:
///	No containedNode or containedEdge of an ActivityGroup may be contained by its subgroups or its superGroups, transitively.
/// Body:
///	subgroup->closure(subgroup).containedNode->excludesAll(containedNode) and
///	superGroup->closure(superGroup).containedNode->excludesAll(containedNode) and 
///	subgroup->closure(subgroup).containedEdge->excludesAll(containedEdge) and 
///	superGroup->closure(superGroup).containedEdge->excludesAll(containedEdge)
///

#ifndef UML_ACTIVITIES_ACTIVITYGROUP
#define UML_ACTIVITIES_ACTIVITYGROUP

#include <NamedElement.h>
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
		class Activity;
		class ActivityGroup;
	}
}

namespace UML
{
namespace Activities
{

class ActivityGroup :
  public virtual UML::CommonStructure::NamedElement
{
protected:
	mutable std::vector<std::shared_ptr<UML::Activities::ActivityEdge>>	_containedEdge;
	///
	/// @var containedEdge
	/// @description
	/// Attribute containedEdge has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///   Derived Union
	///
	/// ActivityEdges immediately contained in the ActivityGroup.
	///

	mutable std::vector<std::shared_ptr<UML::Activities::ActivityNode>>	_containedNode;
	///
	/// @var containedNode
	/// @description
	/// Attribute containedNode has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///   Derived Union
	///
	/// ActivityNodes immediately contained in the ActivityGroup.
	///

	mutable std::shared_ptr<UML::Activities::Activity>	_inActivity;
	///
	/// @var inActivity
	/// @description
	/// Attribute inActivity has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::owner
	///
	/// The Activity containing the ActivityGroup, if it is directly owned by an Activity.
	///

	mutable std::vector<std::shared_ptr<UML::Activities::ActivityGroup>>	_subgroup;
	///
	/// @var subgroup
	/// @description
	/// Attribute subgroup has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///   Derived
	///   Read Only
	///   Derived Union
	///
	/// Other ActivityGroups immediately contained in this ActivityGroup.
	///

	mutable std::shared_ptr<UML::Activities::ActivityGroup>	_superGroup;
	///
	/// @var superGroup
	/// @description
	/// Attribute superGroup has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::owner
	///   Derived
	///   Read Only
	///   Derived Union
	///
	/// The ActivityGroup immediately containing this ActivityGroup, if it is directly owned by another ActivityGroup.
	///

public:
	ActivityGroup(void);
	///
	/// @var containedEdge
	/// @description
	/// Attribute containedEdge has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///   Derived Union
	///
	/// ActivityEdges immediately contained in the ActivityGroup.
	///
	virtual const std::vector<std::shared_ptr<UML::Activities::ActivityEdge>> & 	getContainedEdge(void) const;

protected:
	virtual void	addContainedEdge(std::shared_ptr<UML::Activities::ActivityEdge> newContainedEdge);
	virtual void	removeContainedEdge(std::shared_ptr<UML::Activities::ActivityEdge> oldContainedEdge);
	virtual void	clearContainedEdge(void);
public:
	///
	/// @var containedNode
	/// @description
	/// Attribute containedNode has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///   Derived Union
	///
	/// ActivityNodes immediately contained in the ActivityGroup.
	///
	virtual const std::vector<std::shared_ptr<UML::Activities::ActivityNode>> & 	getContainedNode(void) const;

protected:
	virtual void	addContainedNode(std::shared_ptr<UML::Activities::ActivityNode> newContainedNode);
	virtual void	removeContainedNode(std::shared_ptr<UML::Activities::ActivityNode> oldContainedNode);
	virtual void	clearContainedNode(void);
public:
	///
	/// @var inActivity
	/// @description
	/// Attribute inActivity has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::owner
	///
	/// The Activity containing the ActivityGroup, if it is directly owned by an Activity.
	///
	virtual std::shared_ptr<UML::Activities::Activity> 	getInActivity(void) const;

	virtual void	setInActivity(std::shared_ptr<UML::Activities::Activity> newInActivity);
	virtual void	clearInActivity(void);

	///
	/// @var subgroup
	/// @description
	/// Attribute subgroup has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///   Derived
	///   Read Only
	///   Derived Union
	///
	/// Other ActivityGroups immediately contained in this ActivityGroup.
	///
	virtual const std::vector<std::shared_ptr<UML::Activities::ActivityGroup>> & 	getSubgroup(void) const;

protected:
	virtual void	addSubgroup(std::shared_ptr<UML::Activities::ActivityGroup> newSubgroup);
	virtual void	removeSubgroup(std::shared_ptr<UML::Activities::ActivityGroup> oldSubgroup);
	virtual void	clearSubgroup(void);
public:
	///
	/// @var superGroup
	/// @description
	/// Attribute superGroup has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::owner
	///   Derived
	///   Read Only
	///   Derived Union
	///
	/// The ActivityGroup immediately containing this ActivityGroup, if it is directly owned by another ActivityGroup.
	///
	virtual std::shared_ptr<UML::Activities::ActivityGroup> 	getSuperGroup(void) const;

protected:
	virtual void	setSuperGroup(std::shared_ptr<UML::Activities::ActivityGroup> newSuperGroup);
	virtual void	clearSuperGroup(void);
public:

	///
	/// @method containingActivity
	/// @return std::shared_ptr<UML::Activities::Activity>
	/// @description
	///
	/// The Activity that directly or indirectly contains this ActivityGroup.
	///
	virtual std::shared_ptr<UML::Activities::Activity>	containingActivity(void);
};

} // Activities
} // UML

#endif // UML_ACTIVITIES_ACTIVITYGROUP
