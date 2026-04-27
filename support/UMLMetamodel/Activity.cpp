///
/// @header UML::Activities::Activity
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
/// @class Activity
///
/// @description
///
/// An Activity is the specification of parameterized Behavior as the coordinated sequencing of subordinate units.
///
/// Rule:  maximum_one_parameter_node
/// Description:
///	A Parameter with direction other than inout must have exactly one ActivityParameterNode in an Activity.
/// Body:
///	ownedParameter->forAll(p | 
///	   p.direction <> ParameterDirectionKind::inout implies node->select(
///	       oclIsKindOf(ActivityParameterNode) and oclAsType(ActivityParameterNode).parameter = p)->size()= 1)
///
/// Rule:  maximum_two_parameter_nodes
/// Description:
///	A Parameter with direction inout must have exactly two ActivityParameterNodes in an Activity, at most one with incoming ActivityEdges and at most one with outgoing ActivityEdges.
/// Body:
///	ownedParameter->forAll(p | 
///	p.direction = ParameterDirectionKind::inout implies
///	let associatedNodes : Set(ActivityNode) = node->select(
///	       oclIsKindOf(ActivityParameterNode) and oclAsType(ActivityParameterNode).parameter = p) in 
///	  associatedNodes->size()=2 and
///	  associatedNodes->select(incoming->notEmpty())->size()<=1 and
///	  associatedNodes->select(outgoing->notEmpty())->size()<=1
///	)
///

#include <Activity.h>

#include <ActivityEdge.h>
#include <ActivityGroup.h>
#include <ActivityNode.h>
#include <ActivityPartition.h>
#include <Variable.h>
#include <StructuredActivityNode.h>

UML::Activities::Activity::Activity(void) :
  _isReadOnly(false),
  _isSingleExecution(false)
{
}

const std::vector<std::shared_ptr<UML::Activities::ActivityEdge>> & UML::Activities::Activity::getEdge(void) const
{
	return _edge;
}

void UML::Activities::Activity::addEdge(std::shared_ptr<UML::Activities::ActivityEdge> newEdge)
{
	for (std::vector<std::shared_ptr<UML::Activities::ActivityEdge>>::iterator i = _edge.begin();
	  i != _edge.end();
	  i++)
		if (*i == newEdge)
			return;

	_edge.push_back(newEdge);

	addOwnedElement(newEdge);
}

void UML::Activities::Activity::removeEdge(std::shared_ptr<UML::Activities::ActivityEdge> oldEdge)
{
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

void UML::Activities::Activity::clearEdge(void)
{
	for (std::vector<std::shared_ptr<UML::Activities::ActivityEdge>>::iterator i = _edge.begin();
	  i != _edge.end();
	  i++)
	{
		removeOwnedElement(*i);
	}

	_edge.clear();
}

const std::vector<std::shared_ptr<UML::Activities::ActivityGroup>> & UML::Activities::Activity::getGroup(void) const
{
	return _group;
}

void UML::Activities::Activity::addGroup(std::shared_ptr<UML::Activities::ActivityGroup> newGroup)
{
	for (std::vector<std::shared_ptr<UML::Activities::ActivityGroup>>::iterator i = _group.begin();
	  i != _group.end();
	  i++)
		if (*i == newGroup)
			return;

	_group.push_back(newGroup);

	addOwnedElement(newGroup);
}

void UML::Activities::Activity::removeGroup(std::shared_ptr<UML::Activities::ActivityGroup> oldGroup)
{
	removeOwnedElement(oldGroup);

	for (std::vector<std::shared_ptr<UML::Activities::ActivityGroup>>::iterator i = _group.begin();
	  i != _group.end();
	  i++)
		if (*i == oldGroup)
		{
			_group.erase(i);
			return;
		}
}

void UML::Activities::Activity::clearGroup(void)
{
	for (std::vector<std::shared_ptr<UML::Activities::ActivityGroup>>::iterator i = _group.begin();
	  i != _group.end();
	  i++)
	{
		removeOwnedElement(*i);
	}

	_group.clear();
}

bool UML::Activities::Activity::getIsReadOnly(void) const
{
	return _isReadOnly;
}

void UML::Activities::Activity::setIsReadOnly(bool newIsReadOnly)
{
	_isReadOnly	= newIsReadOnly;
}

void UML::Activities::Activity::clearIsReadOnly(void)
{
	_isReadOnly	= false;
}

bool UML::Activities::Activity::getIsSingleExecution(void) const
{
	return _isSingleExecution;
}

void UML::Activities::Activity::setIsSingleExecution(bool newIsSingleExecution)
{
	_isSingleExecution	= newIsSingleExecution;
}

void UML::Activities::Activity::clearIsSingleExecution(void)
{
	_isSingleExecution	= false;
}

const std::vector<std::shared_ptr<UML::Activities::ActivityNode>> & UML::Activities::Activity::getNode(void) const
{
	return _node;
}

void UML::Activities::Activity::addNode(std::shared_ptr<UML::Activities::ActivityNode> newNode)
{
	for (std::vector<std::shared_ptr<UML::Activities::ActivityNode>>::iterator i = _node.begin();
	  i != _node.end();
	  i++)
		if (*i == newNode)
			return;

	_node.push_back(newNode);

	addOwnedElement(newNode);
}

void UML::Activities::Activity::removeNode(std::shared_ptr<UML::Activities::ActivityNode> oldNode)
{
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

void UML::Activities::Activity::clearNode(void)
{
	for (std::vector<std::shared_ptr<UML::Activities::ActivityNode>>::iterator i = _node.begin();
	  i != _node.end();
	  i++)
	{
		removeOwnedElement(*i);
	}

	_node.clear();
}

const std::vector<std::shared_ptr<UML::Activities::ActivityPartition>> & UML::Activities::Activity::getPartition(void) const
{
	return _partition;
}

void UML::Activities::Activity::addPartition(std::shared_ptr<UML::Activities::ActivityPartition> newPartition)
{
	for (std::vector<std::shared_ptr<UML::Activities::ActivityPartition>>::iterator i = _partition.begin();
	  i != _partition.end();
	  i++)
		if (*i == newPartition)
			return;

	_partition.push_back(newPartition);

	addGroup(newPartition);
}

void UML::Activities::Activity::removePartition(std::shared_ptr<UML::Activities::ActivityPartition> oldPartition)
{
	removeGroup(oldPartition);

	for (std::vector<std::shared_ptr<UML::Activities::ActivityPartition>>::iterator i = _partition.begin();
	  i != _partition.end();
	  i++)
		if (*i == oldPartition)
		{
			_partition.erase(i);
			return;
		}
}

void UML::Activities::Activity::clearPartition(void)
{
	for (std::vector<std::shared_ptr<UML::Activities::ActivityPartition>>::iterator i = _partition.begin();
	  i != _partition.end();
	  i++)
	{
		removeGroup(*i);
	}

	_partition.clear();
}

const std::vector<std::shared_ptr<UML::Actions::StructuredActivityNode>> & UML::Activities::Activity::getStructuredNode(void) const
{
	return _structuredNode;
}

void UML::Activities::Activity::addStructuredNode(std::shared_ptr<UML::Actions::StructuredActivityNode> newStructuredNode)
{
	for (std::vector<std::shared_ptr<UML::Actions::StructuredActivityNode>>::iterator i = _structuredNode.begin();
	  i != _structuredNode.end();
	  i++)
		if (*i == newStructuredNode)
			return;

	_structuredNode.push_back(newStructuredNode);

	addGroup(newStructuredNode);
	addNode(newStructuredNode);
}

void UML::Activities::Activity::removeStructuredNode(std::shared_ptr<UML::Actions::StructuredActivityNode> oldStructuredNode)
{
	removeGroup(oldStructuredNode);
	removeNode(oldStructuredNode);

	for (std::vector<std::shared_ptr<UML::Actions::StructuredActivityNode>>::iterator i = _structuredNode.begin();
	  i != _structuredNode.end();
	  i++)
		if (*i == oldStructuredNode)
		{
			_structuredNode.erase(i);
			return;
		}
}

void UML::Activities::Activity::clearStructuredNode(void)
{
	for (std::vector<std::shared_ptr<UML::Actions::StructuredActivityNode>>::iterator i = _structuredNode.begin();
	  i != _structuredNode.end();
	  i++)
	{
		removeGroup(*i);
		removeNode(*i);
	}

	_structuredNode.clear();
}

const std::vector<std::shared_ptr<UML::Activities::Variable>> & UML::Activities::Activity::getVariable(void) const
{
	return _variable;
}

void UML::Activities::Activity::addVariable(std::shared_ptr<UML::Activities::Variable> newVariable)
{
	for (std::vector<std::shared_ptr<UML::Activities::Variable>>::iterator i = _variable.begin();
	  i != _variable.end();
	  i++)
		if (*i == newVariable)
			return;

	_variable.push_back(newVariable);

	addOwnedMember(newVariable);
}

void UML::Activities::Activity::removeVariable(std::shared_ptr<UML::Activities::Variable> oldVariable)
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

void UML::Activities::Activity::clearVariable(void)
{
	for (std::vector<std::shared_ptr<UML::Activities::Variable>>::iterator i = _variable.begin();
	  i != _variable.end();
	  i++)
	{
		removeOwnedMember(*i);
	}

	_variable.clear();
}
