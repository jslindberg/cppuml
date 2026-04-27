///
/// @header UML::Actions::LoopNode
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
/// @class LoopNode
///
/// @description
///
/// A LoopNode is a StructuredActivityNode that represents an iterative loop with setup, test, and body sections.
///
/// Rule:  result_no_incoming
/// Description:
///	The result OutputPins have no incoming edges.
/// Body:
///	result.incoming->isEmpty()
///
/// Rule:  input_edges
/// Description:
///	The loopVariableInputs must not have outgoing edges.
/// Body:
///	loopVariableInput.outgoing->isEmpty()
///
/// Rule:  executable_nodes
/// Description:
///	The union of the ExecutableNodes in the setupPart, test and bodyPart of a LoopNode must be the same as the subset of nodes contained in the LoopNode (considered as a StructuredActivityNode) that are ExecutableNodes.
/// Body:
///	setupPart->union(test)->union(bodyPart)=node->select(oclIsKindOf(ExecutableNode)).oclAsType(ExecutableNode)->asSet()
///
/// Rule:  body_output_pins
/// Description:
///	The bodyOutput pins are OutputPins on Actions in the body of the LoopNode.
/// Body:
///	bodyPart.oclAsType(Action).allActions().output->includesAll(bodyOutput)
///
/// Rule:  setup_test_and_body
/// Description:
///	The test and body parts of a ConditionalNode must be disjoint with each other.
/// Body:
///	setupPart->intersection(test)->isEmpty() and
///	setupPart->intersection(bodyPart)->isEmpty() and
///	test->intersection(bodyPart)->isEmpty()
///
/// Rule:  matching_output_pins
/// Description:
///	A LoopNode must have the same number of bodyOutput Pins as loopVariables, and each bodyOutput Pin must be compatible with the corresponding loopVariable (by positional order) in type, multiplicity, ordering and uniqueness.
/// Body:
///	bodyOutput->size()=loopVariable->size() and
///	Sequence{1..loopVariable->size()}->forAll(i |
///		bodyOutput->at(i).type.conformsTo(loopVariable->at(i).type) and
///		bodyOutput->at(i).isOrdered = loopVariable->at(i).isOrdered and
///		bodyOutput->at(i).isUnique = loopVariable->at(i).isUnique and
///		loopVariable->at(i).includesMultiplicity(bodyOutput->at(i)))
///
/// Rule:  matching_loop_variables
/// Description:
///	A LoopNode must have the same number of loopVariableInputs and loopVariables, and they must match in type, uniqueness and multiplicity.
/// Body:
///	loopVariableInput->size()=loopVariable->size() and
///	loopVariableInput.type=loopVariable.type and
///	loopVariableInput.isUnique=loopVariable.isUnique and
///	loopVariableInput.lower=loopVariable.lower and
///	loopVariableInput.upper=loopVariable.upper
///
/// Rule:  matching_result_pins
/// Description:
///	A LoopNode must have the same number of result OutputPins and loopVariables, and they must match in type, uniqueness and multiplicity.
/// Body:
///	result->size()=loopVariable->size() and
///	result.type=loopVariable.type and
///	result.isUnique=loopVariable.isUnique and
///	result.lower=loopVariable.lower and
///	result.upper=loopVariable.upper
///
/// Rule:  loop_variable_outgoing
/// Description:
///	All ActivityEdges outgoing from loopVariable OutputPins must have targets within the LoopNode.
/// Body:
///	allOwnedNodes()->includesAll(loopVariable.outgoing.target)
///

#ifndef UML_ACTIONS_LOOPNODE
#define UML_ACTIONS_LOOPNODE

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
		class OutputPin;
		class InputPin;
		class Action;
	}
	namespace Activities
	{
		class ExecutableNode;
		class ActivityNode;
	}
}

namespace UML
{
namespace Actions
{

class LoopNode :
  public virtual StructuredActivityNode
{
protected:
	mutable std::vector<std::shared_ptr<UML::Actions::OutputPin>>	_bodyOutput;
	///
	/// @var bodyOutput
	/// @description
	/// Attribute bodyOutput has the following properties:
	///   Ordered
	///
	/// The OutputPins on Actions within the bodyPart, the values of which are moved to the loopVariable OutputPins after the completion of each execution of the bodyPart, before the next iteration of the loop begins or before the loop exits.
	///

	mutable std::vector<std::shared_ptr<UML::Activities::ExecutableNode>>	_bodyPart;
	///
	/// @var bodyPart
	/// @description
	/// Attribute bodyPart has no special properties.
	///
	/// The set of ExecutableNodes that perform the repetitive computations of the loop. The bodyPart is executed as long as the test section produces a true value.
	///

	mutable std::shared_ptr<UML::Actions::OutputPin>	_decider;
	///
	/// @var decider
	/// @description
	/// Attribute decider has no special properties.
	///
	/// An OutputPin on an Action in the test section whose Boolean value determines whether to continue executing the loop bodyPart.
	///

	bool	_isTestedFirst;
	///
	/// @var isTestedFirst
	/// @description
	/// Attribute isTestedFirst has no special properties.
	///
	/// If true, the test is performed before the first execution of the bodyPart. If false, the bodyPart is executed once before the test is performed.
	///

	mutable std::vector<std::shared_ptr<UML::Actions::OutputPin>>	_loopVariable;
	///
	/// @var loopVariable
	/// @description
	/// Attribute loopVariable has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///   Ordered
	///
	/// A list of OutputPins that hold the values of the loop variables during an execution of the loop. When the test fails, the values are moved to the result OutputPins of the loop.
	///

	mutable std::vector<std::shared_ptr<UML::Actions::InputPin>>	_loopVariableInput;
	///
	/// @var loopVariableInput
	/// @description
	/// Attribute loopVariableInput has the following properties:
	///   Redefines attribute UML::Actions::StructuredActivityNode::_structuredNodeInput
	///   Ordered
	///
	/// A list of InputPins whose values are moved into the loopVariable Pins before the first iteration of the loop.
	///

	mutable std::vector<std::shared_ptr<UML::Actions::OutputPin>>	_result;
	///
	/// @var result
	/// @description
	/// Attribute result has the following properties:
	///   Redefines attribute UML::Actions::StructuredActivityNode::_structuredNodeOutput
	///   Ordered
	///
	/// A list of OutputPins that receive the loopVariable values after the last iteration of the loop and constitute the output of the LoopNode.
	///

	mutable std::vector<std::shared_ptr<UML::Activities::ExecutableNode>>	_setupPart;
	///
	/// @var setupPart
	/// @description
	/// Attribute setupPart has no special properties.
	///
	/// The set of ExecutableNodes executed before the first iteration of the loop, in order to initialize values or perform other setup computations.
	///

	mutable std::vector<std::shared_ptr<UML::Activities::ExecutableNode>>	_test;
	///
	/// @var test
	/// @description
	/// Attribute test has no special properties.
	///
	/// The set of ExecutableNodes executed in order to provide the test result for the loop.
	///

public:
	LoopNode(void);
	///
	/// @var bodyOutput
	/// @description
	/// Attribute bodyOutput has the following properties:
	///   Ordered
	///
	/// The OutputPins on Actions within the bodyPart, the values of which are moved to the loopVariable OutputPins after the completion of each execution of the bodyPart, before the next iteration of the loop begins or before the loop exits.
	///
	virtual const std::vector<std::shared_ptr<UML::Actions::OutputPin>> & 	getBodyOutput(void) const;

	virtual void	addBodyOutput(std::shared_ptr<UML::Actions::OutputPin> newBodyOutput);
	virtual void	removeBodyOutput(std::shared_ptr<UML::Actions::OutputPin> oldBodyOutput);
	virtual void	clearBodyOutput(void);

	///
	/// @var bodyPart
	/// @description
	/// Attribute bodyPart has no special properties.
	///
	/// The set of ExecutableNodes that perform the repetitive computations of the loop. The bodyPart is executed as long as the test section produces a true value.
	///
	virtual const std::vector<std::shared_ptr<UML::Activities::ExecutableNode>> & 	getBodyPart(void) const;

	virtual void	addBodyPart(std::shared_ptr<UML::Activities::ExecutableNode> newBodyPart);
	virtual void	removeBodyPart(std::shared_ptr<UML::Activities::ExecutableNode> oldBodyPart);
	virtual void	clearBodyPart(void);

	///
	/// @var decider
	/// @description
	/// Attribute decider has no special properties.
	///
	/// An OutputPin on an Action in the test section whose Boolean value determines whether to continue executing the loop bodyPart.
	///
	virtual std::shared_ptr<UML::Actions::OutputPin> 	getDecider(void) const;

	virtual void	setDecider(std::shared_ptr<UML::Actions::OutputPin> newDecider);
	virtual void	clearDecider(void);

	///
	/// @var isTestedFirst
	/// @description
	/// Attribute isTestedFirst has no special properties.
	///
	/// If true, the test is performed before the first execution of the bodyPart. If false, the bodyPart is executed once before the test is performed.
	///
	virtual bool 	getIsTestedFirst(void) const;

	virtual void	setIsTestedFirst(bool newIsTestedFirst);
	virtual void	clearIsTestedFirst(void);

	///
	/// @var loopVariable
	/// @description
	/// Attribute loopVariable has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///   Ordered
	///
	/// A list of OutputPins that hold the values of the loop variables during an execution of the loop. When the test fails, the values are moved to the result OutputPins of the loop.
	///
	virtual const std::vector<std::shared_ptr<UML::Actions::OutputPin>> & 	getLoopVariable(void) const;

	virtual void	addLoopVariable(std::shared_ptr<UML::Actions::OutputPin> newLoopVariable);
	virtual void	removeLoopVariable(std::shared_ptr<UML::Actions::OutputPin> oldLoopVariable);
	virtual void	clearLoopVariable(void);

	///
	/// @var loopVariableInput
	/// @description
	/// Attribute loopVariableInput has the following properties:
	///   Redefines attribute UML::Actions::StructuredActivityNode::_structuredNodeInput
	///   Ordered
	///
	/// A list of InputPins whose values are moved into the loopVariable Pins before the first iteration of the loop.
	///
	virtual const std::vector<std::shared_ptr<UML::Actions::InputPin>> & 	getLoopVariableInput(void) const;

	virtual void	addLoopVariableInput(std::shared_ptr<UML::Actions::InputPin> newLoopVariableInput);
	virtual void	removeLoopVariableInput(std::shared_ptr<UML::Actions::InputPin> oldLoopVariableInput);
	virtual void	clearLoopVariableInput(void);

	///
	/// @var result
	/// @description
	/// Attribute result has the following properties:
	///   Redefines attribute UML::Actions::StructuredActivityNode::_structuredNodeOutput
	///   Ordered
	///
	/// A list of OutputPins that receive the loopVariable values after the last iteration of the loop and constitute the output of the LoopNode.
	///
	virtual const std::vector<std::shared_ptr<UML::Actions::OutputPin>> & 	getResult(void) const;

	virtual void	addResult(std::shared_ptr<UML::Actions::OutputPin> newResult);
	virtual void	removeResult(std::shared_ptr<UML::Actions::OutputPin> oldResult);
	virtual void	clearResult(void);

	///
	/// @var setupPart
	/// @description
	/// Attribute setupPart has no special properties.
	///
	/// The set of ExecutableNodes executed before the first iteration of the loop, in order to initialize values or perform other setup computations.
	///
	virtual const std::vector<std::shared_ptr<UML::Activities::ExecutableNode>> & 	getSetupPart(void) const;

	virtual void	addSetupPart(std::shared_ptr<UML::Activities::ExecutableNode> newSetupPart);
	virtual void	removeSetupPart(std::shared_ptr<UML::Activities::ExecutableNode> oldSetupPart);
	virtual void	clearSetupPart(void);

	///
	/// @var test
	/// @description
	/// Attribute test has no special properties.
	///
	/// The set of ExecutableNodes executed in order to provide the test result for the loop.
	///
	virtual const std::vector<std::shared_ptr<UML::Activities::ExecutableNode>> & 	getTest(void) const;

	virtual void	addTest(std::shared_ptr<UML::Activities::ExecutableNode> newTest);
	virtual void	removeTest(std::shared_ptr<UML::Activities::ExecutableNode> oldTest);
	virtual void	clearTest(void);


	///
	/// @method allActions
	/// @return std::vector<std::shared_ptr<UML::Actions::Action>>
	/// @description
	///
	/// Return only this LoopNode. This prevents Actions within the LoopNode from having their OutputPins used as bodyOutputs or decider Pins in containing LoopNodes or ConditionalNodes.
	///
	virtual std::vector<std::shared_ptr<UML::Actions::Action>>	allActions(void);

	///
	/// @method sourceNodes
	/// @return std::vector<std::shared_ptr<UML::Activities::ActivityNode>>
	/// @description
	///
	/// Return the loopVariable OutputPins in addition to other source nodes for the LoopNode as a StructuredActivityNode.
	///
	virtual std::vector<std::shared_ptr<UML::Activities::ActivityNode>>	sourceNodes(void);
};

} // Actions
} // UML

#endif // UML_ACTIONS_LOOPNODE
