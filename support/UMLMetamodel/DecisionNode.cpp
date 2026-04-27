///
/// @header UML::Activities::DecisionNode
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
/// @class DecisionNode
///
/// @description
///
/// A DecisionNode is a ControlNode that chooses between outgoing ActivityEdges for the routing of tokens.
///
/// Rule:  zero_input_parameters
/// Description:
///	If the DecisionNode has no decisionInputFlow and an incoming ControlFlow, then any decisionInput Behavior has no in parameters.
/// Body:
///	(decisionInput<>null and decisionInputFlow=null and incoming->exists(oclIsKindOf(ControlFlow))) implies
///	   decisionInput.inputParameters()->isEmpty()
///
/// Rule:  edges
/// Description:
///	The ActivityEdges incoming to and outgoing from a DecisionNode, other than the decisionInputFlow (if any), must be either all ObjectFlows or all ControlFlows.
/// Body:
///	let allEdges: Set(ActivityEdge) = incoming->union(outgoing) in
///	let allRelevantEdges: Set(ActivityEdge) = if decisionInputFlow->notEmpty() then allEdges->excluding(decisionInputFlow) else allEdges endif in
///	allRelevantEdges->forAll(oclIsKindOf(ControlFlow)) or allRelevantEdges->forAll(oclIsKindOf(ObjectFlow))
///
/// Rule:  decision_input_flow_incoming
/// Description:
///	The decisionInputFlow of a DecisionNode must be an incoming ActivityEdge of the DecisionNode.
/// Body:
///	incoming->includes(decisionInputFlow)
///
/// Rule:  two_input_parameters
/// Description:
///	If the DecisionNode has a decisionInputFlow and an second incoming ObjectFlow, then any decisionInput has two in Parameters, the first of which has a type that is the same as or a supertype of the type of object tokens offered on the non-decisionInputFlow and the second of which has a type that is the same as or a supertype of the type of object tokens offered on the decisionInputFlow.
/// Body:
///	(decisionInput<>null and decisionInputFlow<>null and incoming->forAll(oclIsKindOf(ObjectFlow))) implies
///		decisionInput.inputParameters()->size()=2
///
/// Rule:  incoming_outgoing_edges
/// Description:
///	A DecisionNode has one or two incoming ActivityEdges and at least one outgoing ActivityEdge.
/// Body:
///	(incoming->size() = 1 or incoming->size() = 2) and outgoing->size() > 0
///
/// Rule:  incoming_control_one_input_parameter
/// Description:
///	If the DecisionNode has a decisionInputFlow and an incoming ControlFlow, then any decisionInput Behavior has one in Parameter whose type is the same as or a supertype of the type of object tokens offered on the decisionInputFlow.
/// Body:
///	(decisionInput<>null and decisionInputFlow<>null and incoming->exists(oclIsKindOf(ControlFlow))) implies
///		decisionInput.inputParameters()->size()=1
///
/// Rule:  parameters
/// Description:
///	A decisionInput Behavior has no out parameters, no inout parameters, and one return parameter.
/// Body:
///	decisionInput<>null implies 
///	  (decisionInput.ownedParameter->forAll(par | 
///	     par.direction <> ParameterDirectionKind::out and 
///	     par.direction <> ParameterDirectionKind::inout ) and
///	   decisionInput.ownedParameter->one(par | 
///	     par.direction <> ParameterDirectionKind::return))
///	     
///
/// Rule:  incoming_object_one_input_parameter
/// Description:
///	If the DecisionNode has no decisionInputFlow and an incoming ObjectFlow, then any decisionInput Behavior has one in Parameter whose type is the same as or a supertype of the type of object tokens offered on the incoming ObjectFlow.
/// Body:
///	(decisionInput<>null and decisionInputFlow=null and incoming->forAll(oclIsKindOf(ObjectFlow))) implies
///		decisionInput.inputParameters()->size()=1
///

#include <DecisionNode.h>

#include <Behavior.h>
#include <ObjectFlow.h>

UML::Activities::DecisionNode::DecisionNode(void)
{
}

std::shared_ptr<UML::CommonBehavior::Behavior> UML::Activities::DecisionNode::getDecisionInput(void) const
{
	return _decisionInput;
}

void UML::Activities::DecisionNode::setDecisionInput(std::shared_ptr<UML::CommonBehavior::Behavior> newDecisionInput)
{
	_decisionInput	= newDecisionInput;
}

void UML::Activities::DecisionNode::clearDecisionInput(void)
{
	_decisionInput.reset();
}

std::shared_ptr<UML::Activities::ObjectFlow> UML::Activities::DecisionNode::getDecisionInputFlow(void) const
{
	return _decisionInputFlow;
}

void UML::Activities::DecisionNode::setDecisionInputFlow(std::shared_ptr<UML::Activities::ObjectFlow> newDecisionInputFlow)
{
	_decisionInputFlow	= newDecisionInputFlow;
}

void UML::Activities::DecisionNode::clearDecisionInputFlow(void)
{
	_decisionInputFlow.reset();
}
