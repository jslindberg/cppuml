///
/// @header UML::Deployments::Node
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class Node
///
/// @description
///
/// A Node is computational resource upon which artifacts may be deployed for execution. Nodes can be interconnected through communication paths to define network structures.
///
/// Rule:  internal_structure
/// Description:
///	The internal structure of a Node (if defined) consists solely of parts of type Node.
/// Body:
///	part->forAll(oclIsKindOf(Node))
///

#include <Node.h>

#include <Node.h>

UML::Deployments::Node::Node(void)
{
}

const std::vector<std::shared_ptr<UML::Deployments::Node>> & UML::Deployments::Node::getNestedNode(void) const
{
	return _nestedNode;
}

void UML::Deployments::Node::addNestedNode(std::shared_ptr<UML::Deployments::Node> newNestedNode)
{
	for (std::vector<std::shared_ptr<UML::Deployments::Node>>::iterator i = _nestedNode.begin();
	  i != _nestedNode.end();
	  i++)
		if (*i == newNestedNode)
			return;

	_nestedNode.push_back(newNestedNode);

	addOwnedMember(newNestedNode);
}

void UML::Deployments::Node::removeNestedNode(std::shared_ptr<UML::Deployments::Node> oldNestedNode)
{
	removeOwnedMember(oldNestedNode);

	for (std::vector<std::shared_ptr<UML::Deployments::Node>>::iterator i = _nestedNode.begin();
	  i != _nestedNode.end();
	  i++)
		if (*i == oldNestedNode)
		{
			_nestedNode.erase(i);
			return;
		}
}

void UML::Deployments::Node::clearNestedNode(void)
{
	for (std::vector<std::shared_ptr<UML::Deployments::Node>>::iterator i = _nestedNode.begin();
	  i != _nestedNode.end();
	  i++)
	{
		removeOwnedMember(*i);
	}

	_nestedNode.clear();
}
