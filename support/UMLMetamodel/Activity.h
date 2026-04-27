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

#ifndef UML_ACTIVITIES_ACTIVITY
#define UML_ACTIVITIES_ACTIVITY

#include <Behavior.h>
#include <ActivitiesEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace Activities
	{
		class ActivityEdge;
		class ActivityGroup;
		class ActivityNode;
		class ActivityPartition;
		class Variable;
	}
	namespace Actions
	{
		class StructuredActivityNode;
	}
}

namespace UML
{
namespace Activities
{

class Activity :
  public virtual UML::CommonBehavior::Behavior
{
protected:
	mutable std::vector<std::shared_ptr<UML::Activities::ActivityEdge>>	_edge;
	///
	/// @var edge
	/// @description
	/// Attribute edge has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// ActivityEdges expressing flow between the nodes of the Activity.
	///

	mutable std::vector<std::shared_ptr<UML::Activities::ActivityGroup>>	_group;
	///
	/// @var group
	/// @description
	/// Attribute group has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// Top-level ActivityGroups in the Activity.
	///

	bool	_isReadOnly;
	///
	/// @var isReadOnly
	/// @description
	/// Attribute isReadOnly has no special properties.
	///
	/// If true, this Activity must not make any changes to objects. The default is false (an Activity may make nonlocal changes). (This is an assertion, not an executable property. It may be used by an execution engine to optimize model execution. If the assertion is violated by the Activity, then the model is ill-formed.) 
	///

	bool	_isSingleExecution;
	///
	/// @var isSingleExecution
	/// @description
	/// Attribute isSingleExecution has no special properties.
	///
	/// If true, all invocations of the Activity are handled by the same execution.
	///

	mutable std::vector<std::shared_ptr<UML::Activities::ActivityNode>>	_node;
	///
	/// @var node
	/// @description
	/// Attribute node has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// ActivityNodes coordinated by the Activity.
	///

	mutable std::vector<std::shared_ptr<UML::Activities::ActivityPartition>>	_partition;
	///
	/// @var partition
	/// @description
	/// Attribute partition has the following properties:
	///   Subsets attribute UML::Activities::Activity::group
	///
	/// Top-level ActivityPartitions in the Activity.
	///

	mutable std::vector<std::shared_ptr<UML::Actions::StructuredActivityNode>>	_structuredNode;
	///
	/// @var structuredNode
	/// @description
	/// Attribute structuredNode has the following properties:
	///   Subsets attribute UML::Activities::Activity::group
	///   Subsets attribute UML::Activities::Activity::node
	///
	/// Top-level StructuredActivityNodes in the Activity.
	///

	mutable std::vector<std::shared_ptr<UML::Activities::Variable>>	_variable;
	///
	/// @var variable
	/// @description
	/// Attribute variable has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///
	/// Top-level Variables defined by the Activity.
	///

public:
	Activity(void);
	///
	/// @var edge
	/// @description
	/// Attribute edge has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// ActivityEdges expressing flow between the nodes of the Activity.
	///
	virtual const std::vector<std::shared_ptr<UML::Activities::ActivityEdge>> & 	getEdge(void) const;

	virtual void	addEdge(std::shared_ptr<UML::Activities::ActivityEdge> newEdge);
	virtual void	removeEdge(std::shared_ptr<UML::Activities::ActivityEdge> oldEdge);
	virtual void	clearEdge(void);

	///
	/// @var group
	/// @description
	/// Attribute group has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// Top-level ActivityGroups in the Activity.
	///
	virtual const std::vector<std::shared_ptr<UML::Activities::ActivityGroup>> & 	getGroup(void) const;

	virtual void	addGroup(std::shared_ptr<UML::Activities::ActivityGroup> newGroup);
	virtual void	removeGroup(std::shared_ptr<UML::Activities::ActivityGroup> oldGroup);
	virtual void	clearGroup(void);

	///
	/// @var isReadOnly
	/// @description
	/// Attribute isReadOnly has no special properties.
	///
	/// If true, this Activity must not make any changes to objects. The default is false (an Activity may make nonlocal changes). (This is an assertion, not an executable property. It may be used by an execution engine to optimize model execution. If the assertion is violated by the Activity, then the model is ill-formed.) 
	///
	virtual bool 	getIsReadOnly(void) const;

	virtual void	setIsReadOnly(bool newIsReadOnly);
	virtual void	clearIsReadOnly(void);

	///
	/// @var isSingleExecution
	/// @description
	/// Attribute isSingleExecution has no special properties.
	///
	/// If true, all invocations of the Activity are handled by the same execution.
	///
	virtual bool 	getIsSingleExecution(void) const;

	virtual void	setIsSingleExecution(bool newIsSingleExecution);
	virtual void	clearIsSingleExecution(void);

	///
	/// @var node
	/// @description
	/// Attribute node has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// ActivityNodes coordinated by the Activity.
	///
	virtual const std::vector<std::shared_ptr<UML::Activities::ActivityNode>> & 	getNode(void) const;

	virtual void	addNode(std::shared_ptr<UML::Activities::ActivityNode> newNode);
	virtual void	removeNode(std::shared_ptr<UML::Activities::ActivityNode> oldNode);
	virtual void	clearNode(void);

	///
	/// @var partition
	/// @description
	/// Attribute partition has the following properties:
	///   Subsets attribute UML::Activities::Activity::group
	///
	/// Top-level ActivityPartitions in the Activity.
	///
	virtual const std::vector<std::shared_ptr<UML::Activities::ActivityPartition>> & 	getPartition(void) const;

	virtual void	addPartition(std::shared_ptr<UML::Activities::ActivityPartition> newPartition);
	virtual void	removePartition(std::shared_ptr<UML::Activities::ActivityPartition> oldPartition);
	virtual void	clearPartition(void);

	///
	/// @var structuredNode
	/// @description
	/// Attribute structuredNode has the following properties:
	///   Subsets attribute UML::Activities::Activity::group
	///   Subsets attribute UML::Activities::Activity::node
	///
	/// Top-level StructuredActivityNodes in the Activity.
	///
	virtual const std::vector<std::shared_ptr<UML::Actions::StructuredActivityNode>> & 	getStructuredNode(void) const;

	virtual void	addStructuredNode(std::shared_ptr<UML::Actions::StructuredActivityNode> newStructuredNode);
	virtual void	removeStructuredNode(std::shared_ptr<UML::Actions::StructuredActivityNode> oldStructuredNode);
	virtual void	clearStructuredNode(void);

	///
	/// @var variable
	/// @description
	/// Attribute variable has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///
	/// Top-level Variables defined by the Activity.
	///
	virtual const std::vector<std::shared_ptr<UML::Activities::Variable>> & 	getVariable(void) const;

	virtual void	addVariable(std::shared_ptr<UML::Activities::Variable> newVariable);
	virtual void	removeVariable(std::shared_ptr<UML::Activities::Variable> oldVariable);
	virtual void	clearVariable(void);

};

} // Activities
} // UML

#endif // UML_ACTIVITIES_ACTIVITY
