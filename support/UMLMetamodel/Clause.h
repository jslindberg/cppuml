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

#ifndef UML_ACTIONS_CLAUSE
#define UML_ACTIONS_CLAUSE

#include <Element.h>
#include <ActionsEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace Activities
	{
		class ExecutableNode;
	}
	namespace Actions
	{
		class OutputPin;
		class Clause;
	}
}

namespace UML
{
namespace Actions
{

class Clause :
  public virtual UML::CommonStructure::Element
{
protected:
	mutable std::vector<std::shared_ptr<UML::Activities::ExecutableNode>>	_body;
	///
	/// @var body
	/// @description
	/// Attribute body has no special properties.
	///
	/// The set of ExecutableNodes that are executed if the test evaluates to true and the Clause is chosen over other Clauses within the ConditionalNode that also have tests that evaluate to true.
	///

	mutable std::vector<std::shared_ptr<UML::Actions::OutputPin>>	_bodyOutput;
	///
	/// @var bodyOutput
	/// @description
	/// Attribute bodyOutput has the following properties:
	///   Ordered
	///
	/// The OutputPins on Actions within the body section whose values are moved to the result OutputPins of the containing ConditionalNode after execution of the body.
	///

	mutable std::shared_ptr<UML::Actions::OutputPin>	_decider;
	///
	/// @var decider
	/// @description
	/// Attribute decider has no special properties.
	///
	/// An OutputPin on an Action in the test section whose Boolean value determines the result of the test.
	///

	mutable std::vector<std::shared_ptr<UML::Actions::Clause>>	_predecessorClause;
	///
	/// @var predecessorClause
	/// @description
	/// Attribute predecessorClause has no special properties.
	///
	/// A set of Clauses whose tests must all evaluate to false before this Clause can evaluate its test.
	///

	mutable std::vector<std::shared_ptr<UML::Actions::Clause>>	_successorClause;
	///
	/// @var successorClause
	/// @description
	/// Attribute successorClause has no special properties.
	///
	/// A set of Clauses that may not evaluate their tests unless the test for this Clause evaluates to false.
	///

	mutable std::vector<std::shared_ptr<UML::Activities::ExecutableNode>>	_test;
	///
	/// @var test
	/// @description
	/// Attribute test has no special properties.
	///
	/// The set of ExecutableNodes that are executed in order to provide a test result for the Clause.
	///

public:
	Clause(void);
	///
	/// @var body
	/// @description
	/// Attribute body has no special properties.
	///
	/// The set of ExecutableNodes that are executed if the test evaluates to true and the Clause is chosen over other Clauses within the ConditionalNode that also have tests that evaluate to true.
	///
	virtual const std::vector<std::shared_ptr<UML::Activities::ExecutableNode>> & 	getBody(void) const;

	virtual void	addBody(std::shared_ptr<UML::Activities::ExecutableNode> newBody);
	virtual void	removeBody(std::shared_ptr<UML::Activities::ExecutableNode> oldBody);
	virtual void	clearBody(void);

	///
	/// @var bodyOutput
	/// @description
	/// Attribute bodyOutput has the following properties:
	///   Ordered
	///
	/// The OutputPins on Actions within the body section whose values are moved to the result OutputPins of the containing ConditionalNode after execution of the body.
	///
	virtual const std::vector<std::shared_ptr<UML::Actions::OutputPin>> & 	getBodyOutput(void) const;

	virtual void	addBodyOutput(std::shared_ptr<UML::Actions::OutputPin> newBodyOutput);
	virtual void	removeBodyOutput(std::shared_ptr<UML::Actions::OutputPin> oldBodyOutput);
	virtual void	clearBodyOutput(void);

	///
	/// @var decider
	/// @description
	/// Attribute decider has no special properties.
	///
	/// An OutputPin on an Action in the test section whose Boolean value determines the result of the test.
	///
	virtual std::shared_ptr<UML::Actions::OutputPin> 	getDecider(void) const;

	virtual void	setDecider(std::shared_ptr<UML::Actions::OutputPin> newDecider);
	virtual void	clearDecider(void);

	///
	/// @var predecessorClause
	/// @description
	/// Attribute predecessorClause has no special properties.
	///
	/// A set of Clauses whose tests must all evaluate to false before this Clause can evaluate its test.
	///
	virtual const std::vector<std::shared_ptr<UML::Actions::Clause>> & 	getPredecessorClause(void) const;

	virtual void	addPredecessorClause(std::shared_ptr<UML::Actions::Clause> newPredecessorClause);
	virtual void	removePredecessorClause(std::shared_ptr<UML::Actions::Clause> oldPredecessorClause);
	virtual void	clearPredecessorClause(void);

	///
	/// @var successorClause
	/// @description
	/// Attribute successorClause has no special properties.
	///
	/// A set of Clauses that may not evaluate their tests unless the test for this Clause evaluates to false.
	///
	virtual const std::vector<std::shared_ptr<UML::Actions::Clause>> & 	getSuccessorClause(void) const;

	virtual void	addSuccessorClause(std::shared_ptr<UML::Actions::Clause> newSuccessorClause);
	virtual void	removeSuccessorClause(std::shared_ptr<UML::Actions::Clause> oldSuccessorClause);
	virtual void	clearSuccessorClause(void);

	///
	/// @var test
	/// @description
	/// Attribute test has no special properties.
	///
	/// The set of ExecutableNodes that are executed in order to provide a test result for the Clause.
	///
	virtual const std::vector<std::shared_ptr<UML::Activities::ExecutableNode>> & 	getTest(void) const;

	virtual void	addTest(std::shared_ptr<UML::Activities::ExecutableNode> newTest);
	virtual void	removeTest(std::shared_ptr<UML::Activities::ExecutableNode> oldTest);
	virtual void	clearTest(void);

};

} // Actions
} // UML

#endif // UML_ACTIONS_CLAUSE
