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

#ifndef UML_ACTIONS_CONDITIONALNODE
#define UML_ACTIONS_CONDITIONALNODE

#include <StructuredActivityNode.h>
#include <ActionsEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace Actions
	{
		class Clause;
		class OutputPin;
		class Action;
	}
}

namespace UML
{
namespace Actions
{

class ConditionalNode :
  public virtual StructuredActivityNode
{
protected:
	mutable std::vector<std::shared_ptr<UML::Actions::Clause>>	_clause;
	///
	/// @var clause
	/// @description
	/// Attribute clause has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// The set of Clauses composing the ConditionalNode.
	///

	bool	_isAssured;
	///
	/// @var isAssured
	/// @description
	/// Attribute isAssured has no special properties.
	///
	/// If true, the modeler asserts that the test for at least one Clause of the ConditionalNode will succeed.
	///

	bool	_isDeterminate;
	///
	/// @var isDeterminate
	/// @description
	/// Attribute isDeterminate has no special properties.
	///
	/// If true, the modeler asserts that the test for at most one Clause of the ConditionalNode will succeed.
	///

	mutable std::vector<std::shared_ptr<UML::Actions::OutputPin>>	_result;
	///
	/// @var result
	/// @description
	/// Attribute result has the following properties:
	///   Redefines attribute UML::Actions::StructuredActivityNode::_structuredNodeOutput
	///   Ordered
	///
	/// The OutputPins that onto which are moved values from the bodyOutputs of the Clause selected for execution.
	///

public:
	ConditionalNode(void);
	///
	/// @var clause
	/// @description
	/// Attribute clause has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// The set of Clauses composing the ConditionalNode.
	///
	virtual const std::vector<std::shared_ptr<UML::Actions::Clause>> & 	getClause(void) const;

	virtual void	addClause(std::shared_ptr<UML::Actions::Clause> newClause);
	virtual void	removeClause(std::shared_ptr<UML::Actions::Clause> oldClause);
	virtual void	clearClause(void);

	///
	/// @var isAssured
	/// @description
	/// Attribute isAssured has no special properties.
	///
	/// If true, the modeler asserts that the test for at least one Clause of the ConditionalNode will succeed.
	///
	virtual bool 	getIsAssured(void) const;

	virtual void	setIsAssured(bool newIsAssured);
	virtual void	clearIsAssured(void);

	///
	/// @var isDeterminate
	/// @description
	/// Attribute isDeterminate has no special properties.
	///
	/// If true, the modeler asserts that the test for at most one Clause of the ConditionalNode will succeed.
	///
	virtual bool 	getIsDeterminate(void) const;

	virtual void	setIsDeterminate(bool newIsDeterminate);
	virtual void	clearIsDeterminate(void);

	///
	/// @var result
	/// @description
	/// Attribute result has the following properties:
	///   Redefines attribute UML::Actions::StructuredActivityNode::_structuredNodeOutput
	///   Ordered
	///
	/// The OutputPins that onto which are moved values from the bodyOutputs of the Clause selected for execution.
	///
	virtual const std::vector<std::shared_ptr<UML::Actions::OutputPin>> & 	getResult(void) const;

	virtual void	addResult(std::shared_ptr<UML::Actions::OutputPin> newResult);
	virtual void	removeResult(std::shared_ptr<UML::Actions::OutputPin> oldResult);
	virtual void	clearResult(void);


	///
	/// @method allActions
	/// @return std::vector<std::shared_ptr<UML::Actions::Action>>
	/// @description
	///
	/// Return only this ConditionalNode. This prevents Actions within the ConditionalNode from having their OutputPins used as bodyOutputs or decider Pins in containing LoopNodes or ConditionalNodes.
	///
	virtual std::vector<std::shared_ptr<UML::Actions::Action>>	allActions(void);
};

} // Actions
} // UML

#endif // UML_ACTIONS_CONDITIONALNODE
