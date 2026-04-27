///
/// @header UML::Activities::ObjectNode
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
/// @class ObjectNode
///
/// @description
///
/// An ObjectNode is an abstract ActivityNode that may hold tokens within the object flow in an Activity. ObjectNodes also support token selection, limitation on the number of tokens held, specification of the state required for tokens being held, and carrying control values.
/// 
///
/// Rule:  input_output_parameter
/// Description:
///	A selection Behavior has one input Parameter and one output Parameter. The input Parameter must have the same type as  or a supertype of the type of ObjectNode, be non-unique, and have multiplicity 0..*. The output Parameter must be the same or a subtype of the type of ObjectNode. The Behavior cannot have side effects.
/// Body:
///	selection<>null implies
///		selection.inputParameters()->size()=1 and
///		selection.inputParameters()->forAll(p | not p.isUnique and p.is(0,*) and self.type.conformsTo(p.type)) and
///		selection.outputParameters()->size()=1 and
///			selection.inputParameters()->forAll(p | self.type.conformsTo(p.type))
///		
///
/// Rule:  selection_behavior
/// Description:
///	If an ObjectNode has a selection Behavior, then the ordering of the object node is ordered, and vice versa.
/// Body:
///	(selection<>null) = (ordering=ObjectNodeOrderingKind::ordered)
///
/// Rule:  object_flow_edges
/// Description:
///	If isControlType=false, the ActivityEdges incoming to or outgoing from an ObjectNode must all be ObjectFlows.
/// Body:
///	(not isControlType) implies incoming->union(outgoing)->forAll(oclIsKindOf(ObjectFlow))
///

#ifndef UML_ACTIVITIES_OBJECTNODE
#define UML_ACTIVITIES_OBJECTNODE

#include <TypedElement.h>
#include <ActivityNode.h>
#include <ActivitiesEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace StateMachines
	{
		class State;
	}
	namespace CommonBehavior
	{
		class Behavior;
	}
	namespace Values
	{
		class ValueSpecification;
	}
}

namespace UML
{
namespace Activities
{

class ObjectNode :
  public virtual UML::CommonStructure::TypedElement,
  public virtual ActivityNode
{
protected:
	mutable std::vector<std::shared_ptr<UML::StateMachines::State>>	_inState;
	///
	/// @var inState
	/// @description
	/// Attribute inState has no special properties.
	///
	/// The States required to be associated with the values held by tokens on this ObjectNode.
	///

	bool	_isControlType;
	///
	/// @var isControlType
	/// @description
	/// Attribute isControlType has no special properties.
	///
	/// Indicates whether the type of the ObjectNode is to be treated as representing control values that may traverse ControlFlows.
	///

	ObjectNodeOrderingKind	_ordering;
	///
	/// @var ordering
	/// @description
	/// Attribute ordering has no special properties.
	///
	/// Indicates how the tokens held by the ObjectNode are ordered for selection to traverse ActivityEdges outgoing from the ObjectNode.
	///

	mutable std::shared_ptr<UML::CommonBehavior::Behavior>	_selection;
	///
	/// @var selection
	/// @description
	/// Attribute selection has no special properties.
	///
	/// A Behavior used to select tokens to be offered on outgoing ActivityEdges.
	///

	mutable std::shared_ptr<UML::Values::ValueSpecification>	_upperBound;
	///
	/// @var upperBound
	/// @description
	/// Attribute upperBound has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// The maximum number of tokens that may be held by this ObjectNode. Tokens cannot flow into the ObjectNode if the upperBound is reached. If no upperBound is specified, then there is no limit on how many tokens the ObjectNode can hold.
	///

public:
	ObjectNode(void);
	///
	/// @var inState
	/// @description
	/// Attribute inState has no special properties.
	///
	/// The States required to be associated with the values held by tokens on this ObjectNode.
	///
	virtual const std::vector<std::shared_ptr<UML::StateMachines::State>> & 	getInState(void) const;

	virtual void	addInState(std::shared_ptr<UML::StateMachines::State> newInState);
	virtual void	removeInState(std::shared_ptr<UML::StateMachines::State> oldInState);
	virtual void	clearInState(void);

	///
	/// @var isControlType
	/// @description
	/// Attribute isControlType has no special properties.
	///
	/// Indicates whether the type of the ObjectNode is to be treated as representing control values that may traverse ControlFlows.
	///
	virtual bool 	getIsControlType(void) const;

	virtual void	setIsControlType(bool newIsControlType);
	virtual void	clearIsControlType(void);

	///
	/// @var ordering
	/// @description
	/// Attribute ordering has no special properties.
	///
	/// Indicates how the tokens held by the ObjectNode are ordered for selection to traverse ActivityEdges outgoing from the ObjectNode.
	///
	virtual ObjectNodeOrderingKind 	getOrdering(void) const;

	virtual void	setOrdering(ObjectNodeOrderingKind newOrdering);

	///
	/// @var selection
	/// @description
	/// Attribute selection has no special properties.
	///
	/// A Behavior used to select tokens to be offered on outgoing ActivityEdges.
	///
	virtual std::shared_ptr<UML::CommonBehavior::Behavior> 	getSelection(void) const;

	virtual void	setSelection(std::shared_ptr<UML::CommonBehavior::Behavior> newSelection);
	virtual void	clearSelection(void);

	///
	/// @var upperBound
	/// @description
	/// Attribute upperBound has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// The maximum number of tokens that may be held by this ObjectNode. Tokens cannot flow into the ObjectNode if the upperBound is reached. If no upperBound is specified, then there is no limit on how many tokens the ObjectNode can hold.
	///
	virtual std::shared_ptr<UML::Values::ValueSpecification> 	getUpperBound(void) const;

	virtual void	setUpperBound(std::shared_ptr<UML::Values::ValueSpecification> newUpperBound);
	virtual void	clearUpperBound(void);

};

} // Activities
} // UML

#endif // UML_ACTIVITIES_OBJECTNODE
