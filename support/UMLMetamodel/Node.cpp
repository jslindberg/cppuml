///
/// @header UML::Deployments::Node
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
