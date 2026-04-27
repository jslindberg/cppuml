///
/// @header UML::Actions::Clause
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
/// @class Clause
///
/// @description
///
/// A Clause is an Element that represents a single branch of a ConditionalNode, including a test and a body section. The body section is executed only if (but not necessarily if) the test section evaluates to true.
///
/// Rule:  body_output_pins
/// Description:
///	The bodyOutput Pins are OutputPins on Actions in the body of the Clause.
/// Body:
///	_'body'.oclAsType(Action).allActions().output->includesAll(bodyOutput)
///
/// Rule:  decider_output
/// Description:
///	The decider Pin must be on an Action in the test section of the Clause and must be of type Boolean with multiplicity 1..1.
/// Body:
///	test.oclAsType(Action).allActions().output->includes(decider) and
///	decider.type = Boolean and
///	decider.is(1,1)
///
/// Rule:  test_and_body
/// Description:
///	The test and body parts of a ConditionalNode must be disjoint with each other.
/// Body:
///	test->intersection(_'body')->isEmpty()
///

#include <Clause.h>

#include <ExecutableNode.h>
#include <OutputPin.h>
#include <Clause.h>

UML::Actions::Clause::Clause(void)
{
}

const std::vector<std::shared_ptr<UML::Activities::ExecutableNode>> & UML::Actions::Clause::getBody(void) const
{
	return _body;
}

void UML::Actions::Clause::addBody(std::shared_ptr<UML::Activities::ExecutableNode> newBody)
{
	for (std::vector<std::shared_ptr<UML::Activities::ExecutableNode>>::iterator i = _body.begin();
	  i != _body.end();
	  i++)
		if (*i == newBody)
			return;

	_body.push_back(newBody);
}

void UML::Actions::Clause::removeBody(std::shared_ptr<UML::Activities::ExecutableNode> oldBody)
{
	for (std::vector<std::shared_ptr<UML::Activities::ExecutableNode>>::iterator i = _body.begin();
	  i != _body.end();
	  i++)
		if (*i == oldBody)
		{
			_body.erase(i);
			return;
		}
}

void UML::Actions::Clause::clearBody(void)
{
	_body.clear();
}

const std::vector<std::shared_ptr<UML::Actions::OutputPin>> & UML::Actions::Clause::getBodyOutput(void) const
{
	return _bodyOutput;
}

void UML::Actions::Clause::addBodyOutput(std::shared_ptr<UML::Actions::OutputPin> newBodyOutput)
{
	for (std::vector<std::shared_ptr<UML::Actions::OutputPin>>::iterator i = _bodyOutput.begin();
	  i != _bodyOutput.end();
	  i++)
		if (*i == newBodyOutput)
			return;

	_bodyOutput.push_back(newBodyOutput);
}

void UML::Actions::Clause::removeBodyOutput(std::shared_ptr<UML::Actions::OutputPin> oldBodyOutput)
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

void UML::Actions::Clause::clearBodyOutput(void)
{
	_bodyOutput.clear();
}

std::shared_ptr<UML::Actions::OutputPin> UML::Actions::Clause::getDecider(void) const
{
	return _decider;
}

void UML::Actions::Clause::setDecider(std::shared_ptr<UML::Actions::OutputPin> newDecider)
{
	_decider	= newDecider;
}

void UML::Actions::Clause::clearDecider(void)
{
	_decider.reset();
}

const std::vector<std::shared_ptr<UML::Actions::Clause>> & UML::Actions::Clause::getPredecessorClause(void) const
{
	return _predecessorClause;
}

void UML::Actions::Clause::addPredecessorClause(std::shared_ptr<UML::Actions::Clause> newPredecessorClause)
{
	for (std::vector<std::shared_ptr<UML::Actions::Clause>>::iterator i = _predecessorClause.begin();
	  i != _predecessorClause.end();
	  i++)
		if (*i == newPredecessorClause)
			return;

	_predecessorClause.push_back(newPredecessorClause);
}

void UML::Actions::Clause::removePredecessorClause(std::shared_ptr<UML::Actions::Clause> oldPredecessorClause)
{
	for (std::vector<std::shared_ptr<UML::Actions::Clause>>::iterator i = _predecessorClause.begin();
	  i != _predecessorClause.end();
	  i++)
		if (*i == oldPredecessorClause)
		{
			_predecessorClause.erase(i);
			return;
		}
}

void UML::Actions::Clause::clearPredecessorClause(void)
{
	_predecessorClause.clear();
}

const std::vector<std::shared_ptr<UML::Actions::Clause>> & UML::Actions::Clause::getSuccessorClause(void) const
{
	return _successorClause;
}

void UML::Actions::Clause::addSuccessorClause(std::shared_ptr<UML::Actions::Clause> newSuccessorClause)
{
	for (std::vector<std::shared_ptr<UML::Actions::Clause>>::iterator i = _successorClause.begin();
	  i != _successorClause.end();
	  i++)
		if (*i == newSuccessorClause)
			return;

	_successorClause.push_back(newSuccessorClause);
}

void UML::Actions::Clause::removeSuccessorClause(std::shared_ptr<UML::Actions::Clause> oldSuccessorClause)
{
	for (std::vector<std::shared_ptr<UML::Actions::Clause>>::iterator i = _successorClause.begin();
	  i != _successorClause.end();
	  i++)
		if (*i == oldSuccessorClause)
		{
			_successorClause.erase(i);
			return;
		}
}

void UML::Actions::Clause::clearSuccessorClause(void)
{
	_successorClause.clear();
}

const std::vector<std::shared_ptr<UML::Activities::ExecutableNode>> & UML::Actions::Clause::getTest(void) const
{
	return _test;
}

void UML::Actions::Clause::addTest(std::shared_ptr<UML::Activities::ExecutableNode> newTest)
{
	for (std::vector<std::shared_ptr<UML::Activities::ExecutableNode>>::iterator i = _test.begin();
	  i != _test.end();
	  i++)
		if (*i == newTest)
			return;

	_test.push_back(newTest);
}

void UML::Actions::Clause::removeTest(std::shared_ptr<UML::Activities::ExecutableNode> oldTest)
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

void UML::Actions::Clause::clearTest(void)
{
	_test.clear();
}
