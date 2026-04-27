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

#include <ActivityNode.h>

#include <Activity.h>
#include <ActivityGroup.h>
#include <InterruptibleActivityRegion.h>
#include <ActivityPartition.h>
#include <ActivityEdge.h>
#include <ActivityNode.h>
#include <StructuredActivityNode.h>
#include <RedefinableElement.h>

UML::Activities::ActivityNode::ActivityNode(void)
{
}

std::shared_ptr<UML::Activities::Activity> UML::Activities::ActivityNode::getActivity(void) const
{
	return _activity;
}

void UML::Activities::ActivityNode::setActivity(std::shared_ptr<UML::Activities::Activity> newActivity)
{
	_activity	= newActivity;

	setOwner(newActivity);
}

void UML::Activities::ActivityNode::clearActivity(void)
{

	_activity.reset();
}

const std::vector<std::shared_ptr<UML::Activities::ActivityGroup>> & UML::Activities::ActivityNode::getInGroup(void) const
{
	return _inGroup;
}

void UML::Activities::ActivityNode::addInGroup(std::shared_ptr<UML::Activities::ActivityGroup> newInGroup)
{
	for (std::vector<std::shared_ptr<UML::Activities::ActivityGroup>>::iterator i = _inGroup.begin();
	  i != _inGroup.end();
	  i++)
		if (*i == newInGroup)
			return;

	_inGroup.push_back(newInGroup);
}

void UML::Activities::ActivityNode::removeInGroup(std::shared_ptr<UML::Activities::ActivityGroup> oldInGroup)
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

void UML::Activities::ActivityNode::clearInGroup(void)
{
	_inGroup.clear();
}

const std::vector<std::shared_ptr<UML::Activities::InterruptibleActivityRegion>> & UML::Activities::ActivityNode::getInInterruptibleRegion(void) const
{
	return _inInterruptibleRegion;
}

void UML::Activities::ActivityNode::addInInterruptibleRegion(std::shared_ptr<UML::Activities::InterruptibleActivityRegion> newInInterruptibleRegion)
{
	for (std::vector<std::shared_ptr<UML::Activities::InterruptibleActivityRegion>>::iterator i = _inInterruptibleRegion.begin();
	  i != _inInterruptibleRegion.end();
	  i++)
		if (*i == newInInterruptibleRegion)
			return;

	_inInterruptibleRegion.push_back(newInInterruptibleRegion);

	addInGroup(newInInterruptibleRegion);
}

void UML::Activities::ActivityNode::removeInInterruptibleRegion(std::shared_ptr<UML::Activities::InterruptibleActivityRegion> oldInInterruptibleRegion)
{
	removeInGroup(oldInInterruptibleRegion);

	for (std::vector<std::shared_ptr<UML::Activities::InterruptibleActivityRegion>>::iterator i = _inInterruptibleRegion.begin();
	  i != _inInterruptibleRegion.end();
	  i++)
		if (*i == oldInInterruptibleRegion)
		{
			_inInterruptibleRegion.erase(i);
			return;
		}
}

void UML::Activities::ActivityNode::clearInInterruptibleRegion(void)
{
	for (std::vector<std::shared_ptr<UML::Activities::InterruptibleActivityRegion>>::iterator i = _inInterruptibleRegion.begin();
	  i != _inInterruptibleRegion.end();
	  i++)
	{
		removeInGroup(*i);
	}

	_inInterruptibleRegion.clear();
}

const std::vector<std::shared_ptr<UML::Activities::ActivityPartition>> & UML::Activities::ActivityNode::getInPartition(void) const
{
	return _inPartition;
}

void UML::Activities::ActivityNode::addInPartition(std::shared_ptr<UML::Activities::ActivityPartition> newInPartition)
{
	for (std::vector<std::shared_ptr<UML::Activities::ActivityPartition>>::iterator i = _inPartition.begin();
	  i != _inPartition.end();
	  i++)
		if (*i == newInPartition)
			return;

	_inPartition.push_back(newInPartition);

	addInGroup(newInPartition);
}

void UML::Activities::ActivityNode::removeInPartition(std::shared_ptr<UML::Activities::ActivityPartition> oldInPartition)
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

void UML::Activities::ActivityNode::clearInPartition(void)
{
	for (std::vector<std::shared_ptr<UML::Activities::ActivityPartition>>::iterator i = _inPartition.begin();
	  i != _inPartition.end();
	  i++)
	{
		removeInGroup(*i);
	}

	_inPartition.clear();
}

std::shared_ptr<UML::Actions::StructuredActivityNode> UML::Activities::ActivityNode::getInStructuredNode(void) const
{
	return _inStructuredNode;
}

void UML::Activities::ActivityNode::setInStructuredNode(std::shared_ptr<UML::Actions::StructuredActivityNode> newInStructuredNode)
{
	_inStructuredNode	= newInStructuredNode;

	addInGroup(newInStructuredNode);
	setOwner(newInStructuredNode);
}

void UML::Activities::ActivityNode::clearInStructuredNode(void)
{
	removeInGroup(_inStructuredNode);

	_inStructuredNode.reset();
}

const std::vector<std::shared_ptr<UML::Activities::ActivityEdge>> & UML::Activities::ActivityNode::getIncoming(void) const
{
	return _incoming;
}

void UML::Activities::ActivityNode::addIncoming(std::shared_ptr<UML::Activities::ActivityEdge> newIncoming)
{
	for (std::vector<std::shared_ptr<UML::Activities::ActivityEdge>>::iterator i = _incoming.begin();
	  i != _incoming.end();
	  i++)
		if (*i == newIncoming)
			return;

	_incoming.push_back(newIncoming);
}

void UML::Activities::ActivityNode::removeIncoming(std::shared_ptr<UML::Activities::ActivityEdge> oldIncoming)
{
	for (std::vector<std::shared_ptr<UML::Activities::ActivityEdge>>::iterator i = _incoming.begin();
	  i != _incoming.end();
	  i++)
		if (*i == oldIncoming)
		{
			_incoming.erase(i);
			return;
		}
}

void UML::Activities::ActivityNode::clearIncoming(void)
{
	_incoming.clear();
}

const std::vector<std::shared_ptr<UML::Activities::ActivityEdge>> & UML::Activities::ActivityNode::getOutgoing(void) const
{
	return _outgoing;
}

void UML::Activities::ActivityNode::addOutgoing(std::shared_ptr<UML::Activities::ActivityEdge> newOutgoing)
{
	for (std::vector<std::shared_ptr<UML::Activities::ActivityEdge>>::iterator i = _outgoing.begin();
	  i != _outgoing.end();
	  i++)
		if (*i == newOutgoing)
			return;

	_outgoing.push_back(newOutgoing);
}

void UML::Activities::ActivityNode::removeOutgoing(std::shared_ptr<UML::Activities::ActivityEdge> oldOutgoing)
{
	for (std::vector<std::shared_ptr<UML::Activities::ActivityEdge>>::iterator i = _outgoing.begin();
	  i != _outgoing.end();
	  i++)
		if (*i == oldOutgoing)
		{
			_outgoing.erase(i);
			return;
		}
}

void UML::Activities::ActivityNode::clearOutgoing(void)
{
	_outgoing.clear();
}

const std::vector<std::shared_ptr<UML::Activities::ActivityNode>> & UML::Activities::ActivityNode::getRedefinedNode(void) const
{
	return _redefinedNode;
}

void UML::Activities::ActivityNode::addRedefinedNode(std::shared_ptr<UML::Activities::ActivityNode> newRedefinedNode)
{
	for (std::vector<std::shared_ptr<UML::Activities::ActivityNode>>::iterator i = _redefinedNode.begin();
	  i != _redefinedNode.end();
	  i++)
		if (*i == newRedefinedNode)
			return;

	_redefinedNode.push_back(newRedefinedNode);

	addRedefinedElement(newRedefinedNode);
}

void UML::Activities::ActivityNode::removeRedefinedNode(std::shared_ptr<UML::Activities::ActivityNode> oldRedefinedNode)
{
	removeRedefinedElement(oldRedefinedNode);

	for (std::vector<std::shared_ptr<UML::Activities::ActivityNode>>::iterator i = _redefinedNode.begin();
	  i != _redefinedNode.end();
	  i++)
		if (*i == oldRedefinedNode)
		{
			_redefinedNode.erase(i);
			return;
		}
}

void UML::Activities::ActivityNode::clearRedefinedNode(void)
{
	for (std::vector<std::shared_ptr<UML::Activities::ActivityNode>>::iterator i = _redefinedNode.begin();
	  i != _redefinedNode.end();
	  i++)
	{
		removeRedefinedElement(*i);
	}

	_redefinedNode.clear();
}

std::shared_ptr<UML::Activities::Activity> UML::Activities::ActivityNode::containingActivity(void)
{
	//
	// Behavior:
	//	result = (if inStructuredNode<>null then inStructuredNode.containingActivity()
	//	  else activity
	//	  endif)
	//
	return std::shared_ptr<UML::Activities::Activity>();
}

bool UML::Activities::ActivityNode::isConsistentWith(const std::shared_ptr<UML::Classification::RedefinableElement> & redefiningElement)
{
	//
	// Behavior:
	//	result = (redefiningElement.oclIsKindOf(ActivityNode))
	//
	return 0;
}
