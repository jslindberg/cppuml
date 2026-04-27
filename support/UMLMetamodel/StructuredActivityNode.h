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

#ifndef UML_ACTIONS_STRUCTUREDACTIVITYNODE
#define UML_ACTIONS_STRUCTUREDACTIVITYNODE

#include <Namespace.h>
#include <ActivityGroup.h>
#include <Action.h>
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
		class Activity;
		class ActivityEdge;
		class ActivityNode;
		class Variable;
	}
	namespace Actions
	{
		class InputPin;
		class OutputPin;
		class Action;
	}
}

namespace UML
{
namespace Actions
{

class StructuredActivityNode :
  public virtual UML::CommonStructure::Namespace,
  public virtual UML::Activities::ActivityGroup,
  public virtual Action
{
protected:
	mutable std::shared_ptr<UML::Activities::Activity>	_activity;
	///
	/// @var activity
	/// @description
	/// Attribute activity has the following properties:
	///   Redefines attribute UML::Activities::ActivityGroup::_inActivity
	///   Redefines attribute UML::Activities::ActivityNode::_activity
	///
	/// The Activity immediately containing the StructuredActivityNode, if it is not contained in another StructuredActivityNode.
	///

	mutable std::vector<std::shared_ptr<UML::Activities::ActivityEdge>>	_edge;
	///
	/// @var edge
	/// @description
	/// Attribute edge has the following properties:
	///   Subsets attribute UML::Activities::ActivityGroup::containedEdge
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// The ActivityEdges immediately contained in the StructuredActivityNode.
	///

	bool	_mustIsolate;
	///
	/// @var mustIsolate
	/// @description
	/// Attribute mustIsolate has no special properties.
	///
	/// If true, then any object used by an Action within the StructuredActivityNode cannot be accessed by any Action outside the node until the StructuredActivityNode as a whole completes. Any concurrent Actions that would result in accessing such objects are required to have their execution deferred until the completion of the StructuredActivityNode.

	///

	mutable std::vector<std::shared_ptr<UML::Activities::ActivityNode>>	_node;
	///
	/// @var node
	/// @description
	/// Attribute node has the following properties:
	///   Subsets attribute UML::Activities::ActivityGroup::containedNode
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// The ActivityNodes immediately contained in the StructuredActivityNode.
	///

	mutable std::vector<std::shared_ptr<UML::Actions::InputPin>>	_structuredNodeInput;
	///
	/// @var structuredNodeInput
	/// @description
	/// Attribute structuredNodeInput has the following properties:
	///   Subsets attribute UML::Actions::Action::input
	///
	/// The InputPins owned by the StructuredActivityNode.
	///

	mutable std::vector<std::shared_ptr<UML::Actions::OutputPin>>	_structuredNodeOutput;
	///
	/// @var structuredNodeOutput
	/// @description
	/// Attribute structuredNodeOutput has the following properties:
	///   Subsets attribute UML::Actions::Action::output
	///
	/// The OutputPins owned by the StructuredActivityNode.
	///

	mutable std::vector<std::shared_ptr<UML::Activities::Variable>>	_variable;
	///
	/// @var variable
	/// @description
	/// Attribute variable has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///
	/// The Variables defined in the scope of the StructuredActivityNode.
	///

public:
	StructuredActivityNode(void);
	///
	/// @var activity
	/// @description
	/// Attribute activity has the following properties:
	///   Redefines attribute UML::Activities::ActivityGroup::_inActivity
	///   Redefines attribute UML::Activities::ActivityNode::_activity
	///
	/// The Activity immediately containing the StructuredActivityNode, if it is not contained in another StructuredActivityNode.
	///
	virtual std::shared_ptr<UML::Activities::Activity> 	getActivityRedefined(void) const;

	virtual void	setActivityRedefined(std::shared_ptr<UML::Activities::Activity> newActivity);
	virtual void	clearActivityRedefined(void);

	///
	/// @var edge
	/// @description
	/// Attribute edge has the following properties:
	///   Subsets attribute UML::Activities::ActivityGroup::containedEdge
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// The ActivityEdges immediately contained in the StructuredActivityNode.
	///
	virtual const std::vector<std::shared_ptr<UML::Activities::ActivityEdge>> & 	getEdge(void) const;

	virtual void	addEdge(std::shared_ptr<UML::Activities::ActivityEdge> newEdge);
	virtual void	removeEdge(std::shared_ptr<UML::Activities::ActivityEdge> oldEdge);
	virtual void	clearEdge(void);

	///
	/// @var mustIsolate
	/// @description
	/// Attribute mustIsolate has no special properties.
	///
	/// If true, then any object used by an Action within the StructuredActivityNode cannot be accessed by any Action outside the node until the StructuredActivityNode as a whole completes. Any concurrent Actions that would result in accessing such objects are required to have their execution deferred until the completion of the StructuredActivityNode.

	///
	virtual bool 	getMustIsolate(void) const;

	virtual void	setMustIsolate(bool newMustIsolate);
	virtual void	clearMustIsolate(void);

	///
	/// @var node
	/// @description
	/// Attribute node has the following properties:
	///   Subsets attribute UML::Activities::ActivityGroup::containedNode
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// The ActivityNodes immediately contained in the StructuredActivityNode.
	///
	virtual const std::vector<std::shared_ptr<UML::Activities::ActivityNode>> & 	getNode(void) const;

	virtual void	addNode(std::shared_ptr<UML::Activities::ActivityNode> newNode);
	virtual void	removeNode(std::shared_ptr<UML::Activities::ActivityNode> oldNode);
	virtual void	clearNode(void);

	///
	/// @var structuredNodeInput
	/// @description
	/// Attribute structuredNodeInput has the following properties:
	///   Subsets attribute UML::Actions::Action::input
	///
	/// The InputPins owned by the StructuredActivityNode.
	///
	virtual const std::vector<std::shared_ptr<UML::Actions::InputPin>> & 	getStructuredNodeInput(void) const;

	virtual void	addStructuredNodeInput(std::shared_ptr<UML::Actions::InputPin> newStructuredNodeInput);
	virtual void	removeStructuredNodeInput(std::shared_ptr<UML::Actions::InputPin> oldStructuredNodeInput);
	virtual void	clearStructuredNodeInput(void);

	///
	/// @var structuredNodeOutput
	/// @description
	/// Attribute structuredNodeOutput has the following properties:
	///   Subsets attribute UML::Actions::Action::output
	///
	/// The OutputPins owned by the StructuredActivityNode.
	///
	virtual const std::vector<std::shared_ptr<UML::Actions::OutputPin>> & 	getStructuredNodeOutput(void) const;

	virtual void	addStructuredNodeOutput(std::shared_ptr<UML::Actions::OutputPin> newStructuredNodeOutput);
	virtual void	removeStructuredNodeOutput(std::shared_ptr<UML::Actions::OutputPin> oldStructuredNodeOutput);
	virtual void	clearStructuredNodeOutput(void);

	///
	/// @var variable
	/// @description
	/// Attribute variable has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///
	/// The Variables defined in the scope of the StructuredActivityNode.
	///
	virtual const std::vector<std::shared_ptr<UML::Activities::Variable>> & 	getVariable(void) const;

	virtual void	addVariable(std::shared_ptr<UML::Activities::Variable> newVariable);
	virtual void	removeVariable(std::shared_ptr<UML::Activities::Variable> oldVariable);
	virtual void	clearVariable(void);


	///
	/// @method allActions
	/// @return std::vector<std::shared_ptr<UML::Actions::Action>>
	/// @description
	///
	/// Returns this StructuredActivityNode and all Actions contained in it.
	///
	virtual std::vector<std::shared_ptr<UML::Actions::Action>>	allActions(void);

	///
	/// @method allOwnedNodes
	/// @return std::vector<std::shared_ptr<UML::Activities::ActivityNode>>
	/// @description
	///
	/// Returns all the ActivityNodes contained directly or indirectly within this StructuredActivityNode, in addition to the Pins of the StructuredActivityNode.
	///
	virtual std::vector<std::shared_ptr<UML::Activities::ActivityNode>>	allOwnedNodes(void);

	///
	/// @method sourceNodes
	/// @return std::vector<std::shared_ptr<UML::Activities::ActivityNode>>
	/// @description
	///
	/// Return those ActivityNodes contained immediately within the StructuredActivityNode that may act as sources of edges owned by the StructuredActivityNode.
	///
	virtual std::vector<std::shared_ptr<UML::Activities::ActivityNode>>	sourceNodes(void);

	///
	/// @method targetNodes
	/// @return std::vector<std::shared_ptr<UML::Activities::ActivityNode>>
	/// @description
	///
	/// Return those ActivityNodes contained immediately within the StructuredActivityNode that may act as targets of edges owned by the StructuredActivityNode.
	///
	virtual std::vector<std::shared_ptr<UML::Activities::ActivityNode>>	targetNodes(void);

	///
	/// @method containingActivity
	/// @return std::shared_ptr<UML::Activities::Activity>
	/// @description
	///
	/// The Activity that directly or indirectly contains this StructuredActivityNode (considered as an Action).
	///
	virtual std::shared_ptr<UML::Activities::Activity>	containingActivity(void);
};

} // Actions
} // UML

#endif // UML_ACTIONS_STRUCTUREDACTIVITYNODE
