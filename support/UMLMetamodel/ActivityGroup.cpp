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

#include <ActivityGroup.h>

#include <ActivityEdge.h>
#include <ActivityNode.h>
#include <Activity.h>
#include <ActivityGroup.h>

UML::Activities::ActivityGroup::ActivityGroup(void)
{
}

const std::vector<std::shared_ptr<UML::Activities::ActivityEdge>> & UML::Activities::ActivityGroup::getContainedEdge(void) const
{
	return _containedEdge;
}

void UML::Activities::ActivityGroup::addContainedEdge(std::shared_ptr<UML::Activities::ActivityEdge> newContainedEdge)
{
	for (std::vector<std::shared_ptr<UML::Activities::ActivityEdge>>::iterator i = _containedEdge.begin();
	  i != _containedEdge.end();
	  i++)
		if (*i == newContainedEdge)
			return;

	_containedEdge.push_back(newContainedEdge);
}

void UML::Activities::ActivityGroup::removeContainedEdge(std::shared_ptr<UML::Activities::ActivityEdge> oldContainedEdge)
{
	for (std::vector<std::shared_ptr<UML::Activities::ActivityEdge>>::iterator i = _containedEdge.begin();
	  i != _containedEdge.end();
	  i++)
		if (*i == oldContainedEdge)
		{
			_containedEdge.erase(i);
			return;
		}
}

void UML::Activities::ActivityGroup::clearContainedEdge(void)
{
	_containedEdge.clear();
}

const std::vector<std::shared_ptr<UML::Activities::ActivityNode>> & UML::Activities::ActivityGroup::getContainedNode(void) const
{
	return _containedNode;
}

void UML::Activities::ActivityGroup::addContainedNode(std::shared_ptr<UML::Activities::ActivityNode> newContainedNode)
{
	for (std::vector<std::shared_ptr<UML::Activities::ActivityNode>>::iterator i = _containedNode.begin();
	  i != _containedNode.end();
	  i++)
		if (*i == newContainedNode)
			return;

	_containedNode.push_back(newContainedNode);
}

void UML::Activities::ActivityGroup::removeContainedNode(std::shared_ptr<UML::Activities::ActivityNode> oldContainedNode)
{
	for (std::vector<std::shared_ptr<UML::Activities::ActivityNode>>::iterator i = _containedNode.begin();
	  i != _containedNode.end();
	  i++)
		if (*i == oldContainedNode)
		{
			_containedNode.erase(i);
			return;
		}
}

void UML::Activities::ActivityGroup::clearContainedNode(void)
{
	_containedNode.clear();
}

std::shared_ptr<UML::Activities::Activity> UML::Activities::ActivityGroup::getInActivity(void) const
{
	return _inActivity;
}

void UML::Activities::ActivityGroup::setInActivity(std::shared_ptr<UML::Activities::Activity> newInActivity)
{
	_inActivity	= newInActivity;

	setOwner(newInActivity);
}

void UML::Activities::ActivityGroup::clearInActivity(void)
{

	_inActivity.reset();
}

const std::vector<std::shared_ptr<UML::Activities::ActivityGroup>> & UML::Activities::ActivityGroup::getSubgroup(void) const
{
	return _subgroup;
}

void UML::Activities::ActivityGroup::addSubgroup(std::shared_ptr<UML::Activities::ActivityGroup> newSubgroup)
{
	for (std::vector<std::shared_ptr<UML::Activities::ActivityGroup>>::iterator i = _subgroup.begin();
	  i != _subgroup.end();
	  i++)
		if (*i == newSubgroup)
			return;

	_subgroup.push_back(newSubgroup);

	addOwnedElement(newSubgroup);
}

void UML::Activities::ActivityGroup::removeSubgroup(std::shared_ptr<UML::Activities::ActivityGroup> oldSubgroup)
{
	removeOwnedElement(oldSubgroup);

	for (std::vector<std::shared_ptr<UML::Activities::ActivityGroup>>::iterator i = _subgroup.begin();
	  i != _subgroup.end();
	  i++)
		if (*i == oldSubgroup)
		{
			_subgroup.erase(i);
			return;
		}
}

void UML::Activities::ActivityGroup::clearSubgroup(void)
{
	for (std::vector<std::shared_ptr<UML::Activities::ActivityGroup>>::iterator i = _subgroup.begin();
	  i != _subgroup.end();
	  i++)
	{
		removeOwnedElement(*i);
	}

	_subgroup.clear();
}

std::shared_ptr<UML::Activities::ActivityGroup> UML::Activities::ActivityGroup::getSuperGroup(void) const
{
	return _superGroup;
}

void UML::Activities::ActivityGroup::setSuperGroup(std::shared_ptr<UML::Activities::ActivityGroup> newSuperGroup)
{
	_superGroup	= newSuperGroup;

	setOwner(newSuperGroup);
}

void UML::Activities::ActivityGroup::clearSuperGroup(void)
{

	_superGroup.reset();
}

std::shared_ptr<UML::Activities::Activity> UML::Activities::ActivityGroup::containingActivity(void)
{
	//
	// Behavior:
	//	result = (if superGroup<>null then superGroup.containingActivity()
	//	  else inActivity
	//	  endif)
	//
	return std::shared_ptr<UML::Activities::Activity>();
}
