///
/// @header UML::Activities::InterruptibleActivityRegion
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class InterruptibleActivityRegion
///
/// @description
///
/// An InterruptibleActivityRegion is an ActivityGroup that supports the termination of tokens flowing in the portions of an activity within it.
///
/// Rule:  interrupting_edges
/// Description:
///	The interruptingEdges of an InterruptibleActivityRegion must have their source in the region and their target outside the region, but within the same Activity containing the region.
/// Body:
///	interruptingEdge->forAll(edge | 
///	  node->includes(edge.source) and node->excludes(edge.target) and edge.target.containingActivity() = inActivity)
///

#include <InterruptibleActivityRegion.h>

#include <ActivityEdge.h>
#include <ActivityNode.h>

UML::Activities::InterruptibleActivityRegion::InterruptibleActivityRegion(void)
{
}

const std::vector<std::shared_ptr<UML::Activities::ActivityEdge>> & UML::Activities::InterruptibleActivityRegion::getInterruptingEdge(void) const
{
	return _interruptingEdge;
}

void UML::Activities::InterruptibleActivityRegion::addInterruptingEdge(std::shared_ptr<UML::Activities::ActivityEdge> newInterruptingEdge)
{
	for (std::vector<std::shared_ptr<UML::Activities::ActivityEdge>>::iterator i = _interruptingEdge.begin();
	  i != _interruptingEdge.end();
	  i++)
		if (*i == newInterruptingEdge)
			return;

	_interruptingEdge.push_back(newInterruptingEdge);
}

void UML::Activities::InterruptibleActivityRegion::removeInterruptingEdge(std::shared_ptr<UML::Activities::ActivityEdge> oldInterruptingEdge)
{
	for (std::vector<std::shared_ptr<UML::Activities::ActivityEdge>>::iterator i = _interruptingEdge.begin();
	  i != _interruptingEdge.end();
	  i++)
		if (*i == oldInterruptingEdge)
		{
			_interruptingEdge.erase(i);
			return;
		}
}

void UML::Activities::InterruptibleActivityRegion::clearInterruptingEdge(void)
{
	_interruptingEdge.clear();
}

const std::vector<std::shared_ptr<UML::Activities::ActivityNode>> & UML::Activities::InterruptibleActivityRegion::getNode(void) const
{
	return _node;
}

void UML::Activities::InterruptibleActivityRegion::addNode(std::shared_ptr<UML::Activities::ActivityNode> newNode)
{
	for (std::vector<std::shared_ptr<UML::Activities::ActivityNode>>::iterator i = _node.begin();
	  i != _node.end();
	  i++)
		if (*i == newNode)
			return;

	_node.push_back(newNode);

	addContainedNode(newNode);
}

void UML::Activities::InterruptibleActivityRegion::removeNode(std::shared_ptr<UML::Activities::ActivityNode> oldNode)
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

void UML::Activities::InterruptibleActivityRegion::clearNode(void)
{
	for (std::vector<std::shared_ptr<UML::Activities::ActivityNode>>::iterator i = _node.begin();
	  i != _node.end();
	  i++)
	{
		removeContainedNode(*i);
	}

	_node.clear();
}
