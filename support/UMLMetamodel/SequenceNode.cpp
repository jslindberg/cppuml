///
/// @header UML::Actions::SequenceNode
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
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
