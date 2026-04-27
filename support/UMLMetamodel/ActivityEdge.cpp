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

#include <ActivityEdge.h>

#include <Activity.h>
#include <ActivityGroup.h>
#include <ActivityPartition.h>
#include <InterruptibleActivityRegion.h>
#include <ActivityEdge.h>
#include <ActivityNode.h>
#include <ValueSpecification.h>
#include <StructuredActivityNode.h>
#include <RedefinableElement.h>

UML::Activities::ActivityEdge::ActivityEdge(void)
{
}

std::shared_ptr<UML::Activities::Activity> UML::Activities::ActivityEdge::getActivity(void) const
{
	return _activity;
}

void UML::Activities::ActivityEdge::setActivity(std::shared_ptr<UML::Activities::Activity> newActivity)
{
	_activity	= newActivity;

	setOwner(newActivity);
}

void UML::Activities::ActivityEdge::clearActivity(void)
{

	_activity.reset();
}

std::shared_ptr<UML::Values::ValueSpecification> UML::Activities::ActivityEdge::getGuard(void) const
{
	return _guard;
}

void UML::Activities::ActivityEdge::setGuard(std::shared_ptr<UML::Values::ValueSpecification> newGuard)
{
	_guard	= newGuard;

	addOwnedElement(newGuard);
}

void UML::Activities::ActivityEdge::clearGuard(void)
{
	removeOwnedElement(_guard);

	_guard.reset();
}

const std::vector<std::shared_ptr<UML::Activities::ActivityGroup>> & UML::Activities::ActivityEdge::getInGroup(void) const
{
	return _inGroup;
}

void UML::Activities::ActivityEdge::addInGroup(std::shared_ptr<UML::Activities::ActivityGroup> newInGroup)
{
	for (std::vector<std::shared_ptr<UML::Activities::ActivityGroup>>::iterator i = _inGroup.begin();
	  i != _inGroup.end();
	  i++)
		if (*i == newInGroup)
			return;

	_inGroup.push_back(newInGroup);
}

void UML::Activities::ActivityEdge::removeInGroup(std::shared_ptr<UML::Activities::ActivityGroup> oldInGroup)
{
	for (std::vector<std::shared_ptr<UML::Activities::ActivityGroup>>::iterator i = _inGroup.begin();
	  i != _inGroup.end();
	  i++)
		if (*i == oldInGroup)
		{
			_inGroup.erase(i);
			return;
		}
}

void UML::Activities::ActivityEdge::clearInGroup(void)
{
	_inGroup.clear();
}

const std::vector<std::shared_ptr<UML::Activities::ActivityPartition>> & UML::Activities::ActivityEdge::getInPartition(void) const
{
	return _inPartition;
}

void UML::Activities::ActivityEdge::addInPartition(std::shared_ptr<UML::Activities::ActivityPartition> newInPartition)
{
	for (std::vector<std::shared_ptr<UML::Activities::ActivityPartition>>::iterator i = _inPartition.begin();
	  i != _inPartition.end();
	  i++)
		if (*i == newInPartition)
			return;

	_inPartition.push_back(newInPartition);

	addInGroup(newInPartition);
}

void UML::Activities::ActivityEdge::removeInPartition(std::shared_ptr<UML::Activities::ActivityPartition> oldInPartition)
{
	removeInGroup(oldInPartition);

	for (std::vector<std::shared_ptr<UML::Activities::ActivityPartition>>::iterator i = _inPartition.begin();
	  i != _inPartition.end();
	  i++)
		if (*i == oldInPartition)
		{
			_inPartition.erase(i);
			return;
		}
}

void UML::Activities::ActivityEdge::clearInPartition(void)
{
	for (std::vector<std::shared_ptr<UML::Activities::ActivityPartition>>::iterator i = _inPartition.begin();
	  i != _inPartition.end();
	  i++)
	{
		removeInGroup(*i);
	}

	_inPartition.clear();
}

std::shared_ptr<UML::Actions::StructuredActivityNode> UML::Activities::ActivityEdge::getInStructuredNode(void) const
{
	return _inStructuredNode;
}

void UML::Activities::ActivityEdge::setInStructuredNode(std::shared_ptr<UML::Actions::StructuredActivityNode> newInStructuredNode)
{
	_inStructuredNode	= newInStructuredNode;

	addInGroup(newInStructuredNode);
	setOwner(newInStructuredNode);
}

void UML::Activities::ActivityEdge::clearInStructuredNode(void)
{
	removeInGroup(_inStructuredNode);

	_inStructuredNode.reset();
}

std::shared_ptr<UML::Activities::InterruptibleActivityRegion> UML::Activities::ActivityEdge::getInterrupts(void) const
{
	return _interrupts;
}

void UML::Activities::ActivityEdge::setInterrupts(std::shared_ptr<UML::Activities::InterruptibleActivityRegion> newInterrupts)
{
	_interrupts	= newInterrupts;
}

void UML::Activities::ActivityEdge::clearInterrupts(void)
{
	_interrupts.reset();
}

const std::vector<std::shared_ptr<UML::Activities::ActivityEdge>> & UML::Activities::ActivityEdge::getRedefinedEdge(void) const
{
	return _redefinedEdge;
}

void UML::Activities::ActivityEdge::addRedefinedEdge(std::shared_ptr<UML::Activities::ActivityEdge> newRedefinedEdge)
{
	for (std::vector<std::shared_ptr<UML::Activities::ActivityEdge>>::iterator i = _redefinedEdge.begin();
	  i != _redefinedEdge.end();
	  i++)
		if (*i == newRedefinedEdge)
			return;

	_redefinedEdge.push_back(newRedefinedEdge);

	addRedefinedElement(newRedefinedEdge);
}

void UML::Activities::ActivityEdge::removeRedefinedEdge(std::shared_ptr<UML::Activities::ActivityEdge> oldRedefinedEdge)
{
	removeRedefinedElement(oldRedefinedEdge);

	for (std::vector<std::shared_ptr<UML::Activities::ActivityEdge>>::iterator i = _redefinedEdge.begin();
	  i != _redefinedEdge.end();
	  i++)
		if (*i == oldRedefinedEdge)
		{
			_redefinedEdge.erase(i);
			return;
		}
}

void UML::Activities::ActivityEdge::clearRedefinedEdge(void)
{
	for (std::vector<std::shared_ptr<UML::Activities::ActivityEdge>>::iterator i = _redefinedEdge.begin();
	  i != _redefinedEdge.end();
	  i++)
	{
		removeRedefinedElement(*i);
	}

	_redefinedEdge.clear();
}

std::shared_ptr<UML::Activities::ActivityNode> UML::Activities::ActivityEdge::getSource(void) const
{
	return _source;
}

void UML::Activities::ActivityEdge::setSource(std::shared_ptr<UML::Activities::ActivityNode> newSource)
{
	_source	= newSource;
}

void UML::Activities::ActivityEdge::clearSource(void)
{
	_source.reset();
}

std::shared_ptr<UML::Activities::ActivityNode> UML::Activities::ActivityEdge::getTarget(void) const
{
	return _target;
}

void UML::Activities::ActivityEdge::setTarget(std::shared_ptr<UML::Activities::ActivityNode> newTarget)
{
	_target	= newTarget;
}

void UML::Activities::ActivityEdge::clearTarget(void)
{
	_target.reset();
}

std::shared_ptr<UML::Values::ValueSpecification> UML::Activities::ActivityEdge::getWeight(void) const
{
	return _weight;
}

void UML::Activities::ActivityEdge::setWeight(std::shared_ptr<UML::Values::ValueSpecification> newWeight)
{
	_weight	= newWeight;

	addOwnedElement(newWeight);
}

void UML::Activities::ActivityEdge::clearWeight(void)
{
	removeOwnedElement(_weight);

	_weight.reset();
}

bool UML::Activities::ActivityEdge::isConsistentWith(const std::shared_ptr<UML::Classification::RedefinableElement> & redefiningElement)
{
	//
	// Behavior:
	//	result = (redefiningElement.oclIsKindOf(ActivityEdge))
	//
	return 0;
}
