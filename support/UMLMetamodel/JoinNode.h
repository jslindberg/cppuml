///
/// @header UML::Activities::JoinNode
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
/// @class JoinNode
///
/// @description
///
/// A JoinNode is a ControlNode that synchronizes multiple flows.
///
/// Rule:  one_outgoing_edge
/// Description:
///	A JoinNode has one outgoing ActivityEdge.
/// Body:
///	outgoing->size() = 1
///
/// Rule:  incoming_object_flow
/// Description:
///	If one of the incoming ActivityEdges of a JoinNode is an ObjectFlow, then its outgoing ActivityEdge must be an ObjectFlow. Otherwise its outgoing ActivityEdge must be a ControlFlow.
/// Body:
///	if incoming->exists(oclIsKindOf(ObjectFlow)) then outgoing->forAll(oclIsKindOf(ObjectFlow))
///	else outgoing->forAll(oclIsKindOf(ControlFlow))
///	endif
///

#ifndef UML_ACTIVITIES_JOINNODE
#define UML_ACTIVITIES_JOINNODE

#include <ControlNode.h>
#include <ActivitiesEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace Values
	{
		class ValueSpecification;
	}
}

namespace UML
{
namespace Activities
{

class JoinNode :
  public virtual ControlNode
{
protected:
	bool	_isCombineDuplicate;
	///
	/// @var isCombineDuplicate
	/// @description
	/// Attribute isCombineDuplicate has no special properties.
	///
	/// Indicates whether incoming tokens having objects with the same identity are combined into one by the JoinNode.
	///

	mutable std::shared_ptr<UML::Values::ValueSpecification>	_joinSpec;
	///
	/// @var joinSpec
	/// @description
	/// Attribute joinSpec has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// A ValueSpecification giving the condition under which the JoinNode will offer a token on its outgoing ActivityEdge. If no joinSpec is specified, then the JoinNode will offer an outgoing token if tokens are offered on all of its incoming ActivityEdges (an "and" condition).
	///

public:
	JoinNode(void);
	///
	/// @var isCombineDuplicate
	/// @description
	/// Attribute isCombineDuplicate has no special properties.
	///
	/// Indicates whether incoming tokens having objects with the same identity are combined into one by the JoinNode.
	///
	virtual bool 	getIsCombineDuplicate(void) const;

	virtual void	setIsCombineDuplicate(bool newIsCombineDuplicate);
	virtual void	clearIsCombineDuplicate(void);

	///
	/// @var joinSpec
	/// @description
	/// Attribute joinSpec has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// A ValueSpecification giving the condition under which the JoinNode will offer a token on its outgoing ActivityEdge. If no joinSpec is specified, then the JoinNode will offer an outgoing token if tokens are offered on all of its incoming ActivityEdges (an "and" condition).
	///
	virtual std::shared_ptr<UML::Values::ValueSpecification> 	getJoinSpec(void) const;

	virtual void	setJoinSpec(std::shared_ptr<UML::Values::ValueSpecification> newJoinSpec);
	virtual void	clearJoinSpec(void);

};

} // Activities
} // UML

#endif // UML_ACTIVITIES_JOINNODE
