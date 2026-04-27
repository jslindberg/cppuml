///
/// @header UML::Actions::ConditionalNode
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
/// @class ConditionalNode
///
/// @description
///
/// A ConditionalNode is a StructuredActivityNode that chooses one among some number of alternative collections of ExecutableNodes to execute.
///
/// Rule:  result_no_incoming
/// Description:
///	The result OutputPins have no incoming edges.
/// Body:
///	result.incoming->isEmpty()
///
/// Rule:  no_input_pins
/// Description:
///	A ConditionalNode has no InputPins.
/// Body:
///	input->isEmpty()
///
/// Rule:  one_clause_with_executable_node
/// Description:
///	No ExecutableNode in the ConditionNode may appear in the test or body part of more than one clause of a ConditionalNode.
/// Body:
///	node->select(oclIsKindOf(ExecutableNode)).oclAsType(ExecutableNode)->forAll(n | 
///		self.clause->select(test->union(_'body')->includes(n))->size()=1)
///
/// Rule:  matching_output_pins
/// Description:
///	Each clause of a ConditionalNode must have the same number of bodyOutput pins as the ConditionalNode has result OutputPins, and each clause bodyOutput Pin must be compatible with the corresponding result OutputPin (by positional order) in type, multiplicity, ordering, and uniqueness.
/// Body:
///	clause->forAll(
///		bodyOutput->size()=self.result->size() and
///		Sequence{1..self.result->size()}->forAll(i |
///			bodyOutput->at(i).type.conformsTo(result->at(i).type) and
///			bodyOutput->at(i).isOrdered = result->at(i).isOrdered and
///			bodyOutput->at(i).isUnique = result->at(i).isUnique and
///			bodyOutput->at(i).compatibleWith(result->at(i))))
///
/// Rule:  executable_nodes
/// Description:
///	The union of the ExecutableNodes in the test and body parts of all clauses must be the same as the subset of nodes contained in the ConditionalNode (considered as a StructuredActivityNode) that are ExecutableNodes.
/// Body:
///	clause.test->union(clause._'body') = node->select(oclIsKindOf(ExecutableNode)).oclAsType(ExecutableNode)
///
/// Rule:  clause_no_predecessor
/// Description:
///	No two clauses within a ConditionalNode may be predecessorClauses of each other, either directly or indirectly.
/// Body:
///	clause->closure(predecessorClause)->intersection(clause)->isEmpty()
///

#include <ConditionalNode.h>

#include <Clause.h>
#include <OutputPin.h>
#include <Action.h>

UML::Actions::ConditionalNode::ConditionalNode(void) :
  _isAssured(false),
  _isDeterminate(false)
{
}

const std::vector<std::shared_ptr<UML::Actions::Clause>> & UML::Actions::ConditionalNode::getClause(void) const
{
	return _clause;
}

void UML::Actions::ConditionalNode::addClause(std::shared_ptr<UML::Actions::Clause> newClause)
{
	for (std::vector<std::shared_ptr<UML::Actions::Clause>>::iterator i = _clause.begin();
	  i != _clause.end();
	  i++)
		if (*i == newClause)
			return;

	_clause.push_back(newClause);

	addOwnedElement(newClause);
}

void UML::Actions::ConditionalNode::removeClause(std::shared_ptr<UML::Actions::Clause> oldClause)
{
	removeOwnedElement(oldClause);

	for (std::vector<std::shared_ptr<UML::Actions::Clause>>::iterator i = _clause.begin();
	  i != _clause.end();
	  i++)
		if (*i == oldClause)
		{
			_clause.erase(i);
			return;
		}
}

void UML::Actions::ConditionalNode::clearClause(void)
{
	for (std::vector<std::shared_ptr<UML::Actions::Clause>>::iterator i = _clause.begin();
	  i != _clause.end();
	  i++)
	{
		removeOwnedElement(*i);
	}

	_clause.clear();
}

bool UML::Actions::ConditionalNode::getIsAssured(void) const
{
	return _isAssured;
}

void UML::Actions::ConditionalNode::setIsAssured(bool newIsAssured)
{
	_isAssured	= newIsAssured;
}

void UML::Actions::ConditionalNode::clearIsAssured(void)
{
	_isAssured	= false;
}

bool UML::Actions::ConditionalNode::getIsDeterminate(void) const
{
	return _isDeterminate;
}

void UML::Actions::ConditionalNode::setIsDeterminate(bool newIsDeterminate)
{
	_isDeterminate	= newIsDeterminate;
}

void UML::Actions::ConditionalNode::clearIsDeterminate(void)
{
	_isDeterminate	= false;
}

const std::vector<std::shared_ptr<UML::Actions::OutputPin>> & UML::Actions::ConditionalNode::getResult(void) const
{
	std::vector<std::shared_ptr<UML::Actions::OutputPin>>::size_type maxI(getStructuredNodeOutput().size());
	_result.resize(maxI);
	auto & tempAntecedent(getStructuredNodeOutput());

	for (std::vector<std::shared_ptr<UML::Actions::OutputPin>>::size_type i = 0; i < maxI; i++)
		if (auto t = std::dynamic_pointer_cast<UML::Actions::OutputPin>(tempAntecedent[i]))
			_result[i] = t;

	return _result;
}

void UML::Actions::ConditionalNode::addResult(std::shared_ptr<UML::Actions::OutputPin> newResult)
{
	addStructuredNodeOutput(newResult);
}

void UML::Actions::ConditionalNode::removeResult(std::shared_ptr<UML::Actions::OutputPin> oldResult)
{
	removeStructuredNodeOutput(oldResult);
}

void UML::Actions::ConditionalNode::clearResult(void)
{
	clearStructuredNodeOutput();
}

std::vector<std::shared_ptr<UML::Actions::Action>> UML::Actions::ConditionalNode::allActions(void)
{
	//
	// Behavior:
	//	result = (self->asSet())
	//
	return std::vector<std::shared_ptr<UML::Actions::Action>>();
}
