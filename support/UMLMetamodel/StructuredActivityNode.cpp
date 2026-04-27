///
/// @header UML::Actions::StructuredActivityNode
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
/// @class StructuredActivityNode
///
/// @description
///
/// A StructuredActivityNode is an Action that is also an ActivityGroup and whose behavior is specified by the ActivityNodes and ActivityEdges it so contains. Unlike other kinds of ActivityGroup, a StructuredActivityNode owns the ActivityNodes and ActivityEdges it contains, and so a node or edge can only be directly contained in one StructuredActivityNode, though StructuredActivityNodes may be nested.
///
/// Rule:  output_pin_edges
/// Description:
///	The outgoing ActivityEdges of the OutputPins of a StructuredActivityNode must have targets that are not within the StructuredActivityNode.
/// Body:
///	output.outgoing.target->excludesAll(allOwnedNodes()-input)
///
/// Rule:  edges
/// Description:
///	The edges of a StructuredActivityNode are all the ActivityEdges with source and target ActivityNodes contained directly or indirectly within the StructuredActivityNode and at least one of the source or target not contained in any more deeply nested StructuredActivityNode.
/// Body:
///	edge=self.sourceNodes().outgoing->intersection(self.allOwnedNodes().incoming)->
///		union(self.targetNodes().incoming->intersection(self.allOwnedNodes().outgoing))->asSet()
///
/// Rule:  input_pin_edges
/// Description:
///	The incoming ActivityEdges of an InputPin of a StructuredActivityNode must have sources that are not within the StructuredActivityNode.
/// Body:
///	input.incoming.source->excludesAll(allOwnedNodes()-output)
///

#include <StructuredActivityNode.h>

#include <Activity.h>
#include <ActivityEdge.h>
#include <ActivityNode.h>
#include <Variable.h>
#include <InputPin.h>
#include <OutputPin.h>
#include <Action.h>

UML::Actions::StructuredActivityNode::StructuredActivityNode(void) :
  _mustIsolate(false)
{
}

std::shared_ptr<UML::Activities::Activity> UML::Actions::StructuredActivityNode::getActivityRedefined(void) const
{
	if (getInActivity())
		return getInActivity();
	else
		return getActivity();
}

void UML::Actions::StructuredActivityNode::setActivityRedefined(std::shared_ptr<UML::Activities::Activity> newActivity)
{
	UML::Activities::ActivityGroup::setInActivity(newActivity);
	UML::Activities::ActivityNode::setActivity(newActivity);
}

void UML::Actions::StructuredActivityNode::clearActivityRedefined(void)
{
	UML::Activities::ActivityGroup::clearInActivity();
	UML::Activities::ActivityNode::clearActivity();
}

const std::vector<std::shared_ptr<UML::Activities::ActivityEdge>> & UML::Actions::StructuredActivityNode::getEdge(void) const
{
	return _edge;
}

void UML::Actions::StructuredActivityNode::addEdge(std::shared_ptr<UML::Activities::ActivityEdge> newEdge)
{
	for (std::vector<std::shared_ptr<UML::Activities::ActivityEdge>>::iterator i = _edge.begin();
	  i != _edge.end();
	  i++)
		if (*i == newEdge)
			return;

	_edge.push_back(newEdge);

	addContainedEdge(newEdge);
	addOwnedElement(newEdge);
}

void UML::Actions::StructuredActivityNode::removeEdge(std::shared_ptr<UML::Activities::ActivityEdge> oldEdge)
{
	removeContainedEdge(oldEdge);
	removeOwnedElement(oldEdge);

	for (std::vector<std::shared_ptr<UML::Activities::ActivityEdge>>::iterator i = _edge.begin();
	  i != _edge.end();
	  i++)
		if (*i == oldEdge)
		{
			_edge.erase(i);
			return;
		}
}

void UML::Actions::StructuredActivityNode::clearEdge(void)
{
	for (std::vector<std::shared_ptr<UML::Activities::ActivityEdge>>::iterator i = _edge.begin();
	  i != _edge.end();
	  i++)
	{
		removeContainedEdge(*i);
		removeOwnedElement(*i);
	}

	_edge.clear();
}

bool UML::Actions::StructuredActivityNode::getMustIsolate(void) const
{
	return _mustIsolate;
}

void UML::Actions::StructuredActivityNode::setMustIsolate(bool newMustIsolate)
{
	_mustIsolate	= newMustIsolate;
}

void UML::Actions::StructuredActivityNode::clearMustIsolate(void)
{
	_mustIsolate	= false;
}

const std::vector<std::shared_ptr<UML::Activities::ActivityNode>> & UML::Actions::StructuredActivityNode::getNode(void) const
{
	return _node;
}

void UML::Actions::StructuredActivityNode::addNode(std::shared_ptr<UML::Activities::ActivityNode> newNode)
{
	for (std::vector<std::shared_ptr<UML::Activities::ActivityNode>>::iterator i = _node.begin();
	  i != _node.end();
	  i++)
		if (*i == newNode)
			return;

	_node.push_back(newNode);

	addContainedNode(newNode);
	addOwnedElement(newNode);
}

void UML::Actions::StructuredActivityNode::removeNode(std::shared_ptr<UML::Activities::ActivityNode> oldNode)
{
	removeContainedNode(oldNode);
	removeOwnedElement(oldNode);

	for (std::vector<std::shared_ptr<UML::Activities::ActivityNode>>::iterator i = _node.begin();
	  i != _node.end();
	  i++)
		if (*i == oldNode)
		{
			_node.erase(i);
			return;
		}
}

void UML::Actions::StructuredActivityNode::clearNode(void)
{
	for (std::vector<std::shared_ptr<UML::Activities::ActivityNode>>::iterator i = _node.begin();
	  i != _node.end();
	  i++)
	{
		removeContainedNode(*i);
		removeOwnedElement(*i);
	}

	_node.clear();
}

const std::vector<std::shared_ptr<UML::Actions::InputPin>> & UML::Actions::StructuredActivityNode::getStructuredNodeInput(void) const
{
	return _structuredNodeInput;
}

void UML::Actions::StructuredActivityNode::addStructuredNodeInput(std::shared_ptr<UML::Actions::InputPin> newStructuredNodeInput)
{
	for (std::vector<std::shared_ptr<UML::Actions::InputPin>>::iterator i = _structuredNodeInput.begin();
	  i != _structuredNodeInput.end();
	  i++)
		if (*i == newStructuredNodeInput)
			return;

	_structuredNodeInput.push_back(newStructuredNodeInput);

	addInput(newStructuredNodeInput);
}

void UML::Actions::StructuredActivityNode::removeStructuredNodeInput(std::shared_ptr<UML::Actions::InputPin> oldStructuredNodeInput)
{
	removeInput(oldStructuredNodeInput);

	for (std::vector<std::shared_ptr<UML::Actions::InputPin>>::iterator i = _structuredNodeInput.begin();
	  i != _structuredNodeInput.end();
	  i++)
		if (*i == oldStructuredNodeInput)
		{
			_structuredNodeInput.erase(i);
			return;
		}
}

void UML::Actions::StructuredActivityNode::clearStructuredNodeInput(void)
{
	for (std::vector<std::shared_ptr<UML::Actions::InputPin>>::iterator i = _structuredNodeInput.begin();
	  i != _structuredNodeInput.end();
	  i++)
	{
		removeInput(*i);
	}

	_structuredNodeInput.clear();
}

const std::vector<std::shared_ptr<UML::Actions::OutputPin>> & UML::Actions::StructuredActivityNode::getStructuredNodeOutput(void) const
{
	return _structuredNodeOutput;
}

void UML::Actions::StructuredActivityNode::addStructuredNodeOutput(std::shared_ptr<UML::Actions::OutputPin> newStructuredNodeOutput)
{
	for (std::vector<std::shared_ptr<UML::Actions::OutputPin>>::iterator i = _structuredNodeOutput.begin();
	  i != _structuredNodeOutput.end();
	  i++)
		if (*i == newStructuredNodeOutput)
			return;

	_structuredNodeOutput.push_back(newStructuredNodeOutput);

	addOutput(newStructuredNodeOutput);
}

void UML::Actions::StructuredActivityNode::removeStructuredNodeOutput(std::shared_ptr<UML::Actions::OutputPin> oldStructuredNodeOutput)
{
	removeOutput(oldStructuredNodeOutput);

	for (std::vector<std::shared_ptr<UML::Actions::OutputPin>>::iterator i = _structuredNodeOutput.begin();
	  i != _structuredNodeOutput.end();
	  i++)
		if (*i == oldStructuredNodeOutput)
		{
			_structuredNodeOutput.erase(i);
			return;
		}
}

void UML::Actions::StructuredActivityNode::clearStructuredNodeOutput(void)
{
	for (std::vector<std::shared_ptr<UML::Actions::OutputPin>>::iterator i = _structuredNodeOutput.begin();
	  i != _structuredNodeOutput.end();
	  i++)
	{
		removeOutput(*i);
	}

	_structuredNodeOutput.clear();
}

const std::vector<std::shared_ptr<UML::Activities::Variable>> & UML::Actions::StructuredActivityNode::getVariable(void) const
{
	return _variable;
}

void UML::Actions::StructuredActivityNode::addVariable(std::shared_ptr<UML::Activities::Variable> newVariable)
{
	for (std::vector<std::shared_ptr<UML::Activities::Variable>>::iterator i = _variable.begin();
	  i != _variable.end();
	  i++)
		if (*i == newVariable)
			return;

	_variable.push_back(newVariable);

	addOwnedMember(newVariable);
}

void UML::Actions::StructuredActivityNode::removeVariable(std::shared_ptr<UML::Activities::Variable> oldVariable)
{
	removeOwnedMember(oldVariable);

	for (std::vector<std::shared_ptr<UML::Activities::Variable>>::iterator i = _variable.begin();
	  i != _variable.end();
	  i++)
		if (*i == oldVariable)
		{
			_variable.erase(i);
			return;
		}
}

void UML::Actions::StructuredActivityNode::clearVariable(void)
{
	for (std::vector<std::shared_ptr<UML::Activities::Variable>>::iterator i = _variable.begin();
	  i != _variable.end();
	  i++)
	{
		removeOwnedMember(*i);
	}

	_variable.clear();
}

std::vector<std::shared_ptr<UML::Actions::Action>> UML::Actions::StructuredActivityNode::allActions(void)
{
	//
	// Behavior:
	//	result = (node->select(oclIsKindOf(Action)).oclAsType(Action).allActions()->including(self)->asSet())
	//
	return std::vector<std::shared_ptr<UML::Actions::Action>>();
}

std::vector<std::shared_ptr<UML::Activities::ActivityNode>> UML::Actions::StructuredActivityNode::allOwnedNodes(void)
{
	//
	// Behavior:
	//	result = (self.Action::allOwnedNodes()->union(node)->union(node->select(oclIsKindOf(Action)).oclAsType(Action).allOwnedNodes())->asSet())
	//
	return std::vector<std::shared_ptr<UML::Activities::ActivityNode>>();
}

std::vector<std::shared_ptr<UML::Activities::ActivityNode>> UML::Actions::StructuredActivityNode::sourceNodes(void)
{
	//
	// Behavior:
	//	result = (node->union(input.oclAsType(ActivityNode)->asSet())->
	//	    union(node->select(oclIsKindOf(Action)).oclAsType(Action).output)->asSet())
	//
	return std::vector<std::shared_ptr<UML::Activities::ActivityNode>>();
}

std::vector<std::shared_ptr<UML::Activities::ActivityNode>> UML::Actions::StructuredActivityNode::targetNodes(void)
{
	//
	// Behavior:
	//	result = (node->union(output.oclAsType(ActivityNode)->asSet())->
	//	    union(node->select(oclIsKindOf(Action)).oclAsType(Action).input)->asSet())
	//
	return std::vector<std::shared_ptr<UML::Activities::ActivityNode>>();
}

std::shared_ptr<UML::Activities::Activity> UML::Actions::StructuredActivityNode::containingActivity(void)
{
	//
	// Behavior:
	//	result = (self.Action::containingActivity())
	//
	return std::shared_ptr<UML::Activities::Activity>();
}
