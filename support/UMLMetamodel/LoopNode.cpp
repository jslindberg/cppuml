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

#include <LoopNode.h>

#include <OutputPin.h>
#include <InputPin.h>
#include <Action.h>
#include <ExecutableNode.h>
#include <ActivityNode.h>

UML::Actions::LoopNode::LoopNode(void) :
  _isTestedFirst(false)
{
}

const std::vector<std::shared_ptr<UML::Actions::OutputPin>> & UML::Actions::LoopNode::getBodyOutput(void) const
{
	return _bodyOutput;
}

void UML::Actions::LoopNode::addBodyOutput(std::shared_ptr<UML::Actions::OutputPin> newBodyOutput)
{
	for (std::vector<std::shared_ptr<UML::Actions::OutputPin>>::iterator i = _bodyOutput.begin();
	  i != _bodyOutput.end();
	  i++)
		if (*i == newBodyOutput)
			return;

	_bodyOutput.push_back(newBodyOutput);
}

void UML::Actions::LoopNode::removeBodyOutput(std::shared_ptr<UML::Actions::OutputPin> oldBodyOutput)
{
	for (std::vector<std::shared_ptr<UML::Actions::OutputPin>>::iterator i = _bodyOutput.begin();
	  i != _bodyOutput.end();
	  i++)
		if (*i == oldBodyOutput)
		{
			_bodyOutput.erase(i);
			return;
		}
}

void UML::Actions::LoopNode::clearBodyOutput(void)
{
	_bodyOutput.clear();
}

const std::vector<std::shared_ptr<UML::Activities::ExecutableNode>> & UML::Actions::LoopNode::getBodyPart(void) const
{
	return _bodyPart;
}

void UML::Actions::LoopNode::addBodyPart(std::shared_ptr<UML::Activities::ExecutableNode> newBodyPart)
{
	for (std::vector<std::shared_ptr<UML::Activities::ExecutableNode>>::iterator i = _bodyPart.begin();
	  i != _bodyPart.end();
	  i++)
		if (*i == newBodyPart)
			return;

	_bodyPart.push_back(newBodyPart);
}

void UML::Actions::LoopNode::removeBodyPart(std::shared_ptr<UML::Activities::ExecutableNode> oldBodyPart)
{
	for (std::vector<std::shared_ptr<UML::Activities::ExecutableNode>>::iterator i = _bodyPart.begin();
	  i != _bodyPart.end();
	  i++)
		if (*i == oldBodyPart)
		{
			_bodyPart.erase(i);
			return;
		}
}

void UML::Actions::LoopNode::clearBodyPart(void)
{
	_bodyPart.clear();
}

std::shared_ptr<UML::Actions::OutputPin> UML::Actions::LoopNode::getDecider(void) const
{
	return _decider;
}

void UML::Actions::LoopNode::setDecider(std::shared_ptr<UML::Actions::OutputPin> newDecider)
{
	_decider	= newDecider;
}

void UML::Actions::LoopNode::clearDecider(void)
{
	_decider.reset();
}

bool UML::Actions::LoopNode::getIsTestedFirst(void) const
{
	return _isTestedFirst;
}

void UML::Actions::LoopNode::setIsTestedFirst(bool newIsTestedFirst)
{
	_isTestedFirst	= newIsTestedFirst;
}

void UML::Actions::LoopNode::clearIsTestedFirst(void)
{
	_isTestedFirst	= false;
}

const std::vector<std::shared_ptr<UML::Actions::OutputPin>> & UML::Actions::LoopNode::getLoopVariable(void) const
{
	return _loopVariable;
}

void UML::Actions::LoopNode::addLoopVariable(std::shared_ptr<UML::Actions::OutputPin> newLoopVariable)
{
	for (std::vector<std::shared_ptr<UML::Actions::OutputPin>>::iterator i = _loopVariable.begin();
	  i != _loopVariable.end();
	  i++)
		if (*i == newLoopVariable)
			return;

	_loopVariable.push_back(newLoopVariable);

	addOwnedElement(newLoopVariable);
}

void UML::Actions::LoopNode::removeLoopVariable(std::shared_ptr<UML::Actions::OutputPin> oldLoopVariable)
{
	removeOwnedElement(oldLoopVariable);

	for (std::vector<std::shared_ptr<UML::Actions::OutputPin>>::iterator i = _loopVariable.begin();
	  i != _loopVariable.end();
	  i++)
		if (*i == oldLoopVariable)
		{
			_loopVariable.erase(i);
			return;
		}
}

void UML::Actions::LoopNode::clearLoopVariable(void)
{
	for (std::vector<std::shared_ptr<UML::Actions::OutputPin>>::iterator i = _loopVariable.begin();
	  i != _loopVariable.end();
	  i++)
	{
		removeOwnedElement(*i);
	}

	_loopVariable.clear();
}

const std::vector<std::shared_ptr<UML::Actions::InputPin>> & UML::Actions::LoopNode::getLoopVariableInput(void) const
{
	std::vector<std::shared_ptr<UML::Actions::InputPin>>::size_type maxI(getStructuredNodeInput().size());
	_loopVariableInput.resize(maxI);
	auto & tempAntecedent(getStructuredNodeInput());

	for (std::vector<std::shared_ptr<UML::Actions::InputPin>>::size_type i = 0; i < maxI; i++)
		if (auto t = std::dynamic_pointer_cast<UML::Actions::InputPin>(tempAntecedent[i]))
			_loopVariableInput[i] = t;

	return _loopVariableInput;
}

void UML::Actions::LoopNode::addLoopVariableInput(std::shared_ptr<UML::Actions::InputPin> newLoopVariableInput)
{
	addStructuredNodeInput(newLoopVariableInput);
}

void UML::Actions::LoopNode::removeLoopVariableInput(std::shared_ptr<UML::Actions::InputPin> oldLoopVariableInput)
{
	removeStructuredNodeInput(oldLoopVariableInput);
}

void UML::Actions::LoopNode::clearLoopVariableInput(void)
{
	clearStructuredNodeInput();
}

const std::vector<std::shared_ptr<UML::Actions::OutputPin>> & UML::Actions::LoopNode::getResult(void) const
{
	std::vector<std::shared_ptr<UML::Actions::OutputPin>>::size_type maxI(getStructuredNodeOutput().size());
	_result.resize(maxI);
	auto & tempAntecedent(getStructuredNodeOutput());

	for (std::vector<std::shared_ptr<UML::Actions::OutputPin>>::size_type i = 0; i < maxI; i++)
		if (auto t = std::dynamic_pointer_cast<UML::Actions::OutputPin>(tempAntecedent[i]))
			_result[i] = t;

	return _result;
}

void UML::Actions::LoopNode::addResult(std::shared_ptr<UML::Actions::OutputPin> newResult)
{
	addStructuredNodeOutput(newResult);
}

void UML::Actions::LoopNode::removeResult(std::shared_ptr<UML::Actions::OutputPin> oldResult)
{
	removeStructuredNodeOutput(oldResult);
}

void UML::Actions::LoopNode::clearResult(void)
{
	clearStructuredNodeOutput();
}

const std::vector<std::shared_ptr<UML::Activities::ExecutableNode>> & UML::Actions::LoopNode::getSetupPart(void) const
{
	return _setupPart;
}

void UML::Actions::LoopNode::addSetupPart(std::shared_ptr<UML::Activities::ExecutableNode> newSetupPart)
{
	for (std::vector<std::shared_ptr<UML::Activities::ExecutableNode>>::iterator i = _setupPart.begin();
	  i != _setupPart.end();
	  i++)
		if (*i == newSetupPart)
			return;

	_setupPart.push_back(newSetupPart);
}

void UML::Actions::LoopNode::removeSetupPart(std::shared_ptr<UML::Activities::ExecutableNode> oldSetupPart)
{
	for (std::vector<std::shared_ptr<UML::Activities::ExecutableNode>>::iterator i = _setupPart.begin();
	  i != _setupPart.end();
	  i++)
		if (*i == oldSetupPart)
		{
			_setupPart.erase(i);
			return;
		}
}

void UML::Actions::LoopNode::clearSetupPart(void)
{
	_setupPart.clear();
}

const std::vector<std::shared_ptr<UML::Activities::ExecutableNode>> & UML::Actions::LoopNode::getTest(void) const
{
	return _test;
}

void UML::Actions::LoopNode::addTest(std::shared_ptr<UML::Activities::ExecutableNode> newTest)
{
	for (std::vector<std::shared_ptr<UML::Activities::ExecutableNode>>::iterator i = _test.begin();
	  i != _test.end();
	  i++)
		if (*i == newTest)
			return;

	_test.push_back(newTest);
}

void UML::Actions::LoopNode::removeTest(std::shared_ptr<UML::Activities::ExecutableNode> oldTest)
{
	for (std::vector<std::shared_ptr<UML::Activities::ExecutableNode>>::iterator i = _test.begin();
	  i != _test.end();
	  i++)
		if (*i == oldTest)
		{
			_test.erase(i);
			return;
		}
}

void UML::Actions::LoopNode::clearTest(void)
{
	_test.clear();
}

std::vector<std::shared_ptr<UML::Actions::Action>> UML::Actions::LoopNode::allActions(void)
{
	//
	// Behavior:
	//	result = (self->asSet())
	//
	return std::vector<std::shared_ptr<UML::Actions::Action>>();
}

std::vector<std::shared_ptr<UML::Activities::ActivityNode>> UML::Actions::LoopNode::sourceNodes(void)
{
	//
	// Behavior:
	//	result = (self.StructuredActivityNode::sourceNodes()->union(loopVariable))
	//
	return std::vector<std::shared_ptr<UML::Activities::ActivityNode>>();
}
