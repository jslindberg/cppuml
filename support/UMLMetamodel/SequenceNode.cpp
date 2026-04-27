///
/// @header UML::Actions::SequenceNode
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
/// @class SequenceNode
///
/// @description
///
/// A SequenceNode is a StructuredActivityNode that executes a sequence of ExecutableNodes in order.
///

#include <SequenceNode.h>

#include <ExecutableNode.h>

UML::Actions::SequenceNode::SequenceNode(void)
{
}

const std::vector<std::shared_ptr<UML::Activities::ExecutableNode>> & UML::Actions::SequenceNode::getExecutableNode(void) const
{
	std::vector<std::shared_ptr<UML::Activities::ExecutableNode>>::size_type maxI(getNode().size());
	_executableNode.resize(maxI);
	auto & tempAntecedent(getNode());

	for (std::vector<std::shared_ptr<UML::Activities::ExecutableNode>>::size_type i = 0; i < maxI; i++)
		if (auto t = std::dynamic_pointer_cast<UML::Activities::ExecutableNode>(tempAntecedent[i]))
			_executableNode[i] = t;

	return _executableNode;
}

void UML::Actions::SequenceNode::addExecutableNode(std::shared_ptr<UML::Activities::ExecutableNode> newExecutableNode)
{
	addNode(newExecutableNode);
}

void UML::Actions::SequenceNode::removeExecutableNode(std::shared_ptr<UML::Activities::ExecutableNode> oldExecutableNode)
{
	removeNode(oldExecutableNode);
}

void UML::Actions::SequenceNode::clearExecutableNode(void)
{
	clearNode();
}
