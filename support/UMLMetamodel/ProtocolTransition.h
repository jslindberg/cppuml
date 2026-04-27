///
/// @header UML::StateMachines::ProtocolTransition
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
/// @class ProtocolTransition
///
/// @description
///
/// A ProtocolTransition specifies a legal Transition for an Operation. Transitions of ProtocolStateMachines have the following information: a pre-condition (guard), a Trigger, and a post-condition. Every ProtocolTransition is associated with at most one BehavioralFeature belonging to the context Classifier of the ProtocolStateMachine.
///
/// Rule:  refers_to_operation
/// Description:
///	If a ProtocolTransition refers to an Operation (i.e., has a CallEvent trigger corresponding to an Operation), then that Operation should apply to the context Classifier of the StateMachine of the ProtocolTransition.
/// Body:
///	if (referred()->notEmpty() and containingStateMachine()._'context'->notEmpty()) then 
///	    containingStateMachine()._'context'.oclAsType(BehavioredClassifier).allFeatures()->includesAll(referred())
///	else true endif
///
/// Rule:  associated_actions
/// Description:
///	A ProtocolTransition never has associated Behaviors.
/// Body:
///	effect = null
///
/// Rule:  belongs_to_psm
/// Description:
///	A ProtocolTransition always belongs to a ProtocolStateMachine.
/// Body:
///	container.belongsToPSM()
///

#ifndef UML_STATEMACHINES_PROTOCOLTRANSITION
#define UML_STATEMACHINES_PROTOCOLTRANSITION

#include <Transition.h>
#include <StateMachinesEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace CommonStructure
	{
		class Constraint;
	}
	namespace Classification
	{
		class Operation;
	}
}

namespace UML
{
namespace StateMachines
{

class ProtocolTransition :
  public virtual Transition
{
protected:
	mutable std::shared_ptr<UML::CommonStructure::Constraint>	_postCondition;
	///
	/// @var postCondition
	/// @description
	/// Attribute postCondition has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedRule
	///
	/// Specifies the post condition of the Transition which is the Condition that should be obtained once the Transition is triggered. This post condition is part of the post condition of the Operation connected to the Transition.
	///

	mutable std::shared_ptr<UML::CommonStructure::Constraint>	_preCondition;
	///
	/// @var preCondition
	/// @description
	/// Attribute preCondition has the following properties:
	///   Subsets attribute UML::StateMachines::Transition::guard
	///
	/// Specifies the precondition of the Transition. It specifies the Condition that should be verified before triggering the Transition. This guard condition added to the source State will be evaluated as part of the precondition of the Operation referred by the Transition if any.
	///

	mutable std::vector<std::shared_ptr<UML::Classification::Operation>>	_referred;
	///
	/// @var referred
	/// @description
	/// Attribute referred has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///
	/// This association refers to the associated Operation. It is derived from the Operation of the CallEvent Trigger when applicable.
	///

public:
	ProtocolTransition(void);
	///
	/// @var postCondition
	/// @description
	/// Attribute postCondition has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedRule
	///
	/// Specifies the post condition of the Transition which is the Condition that should be obtained once the Transition is triggered. This post condition is part of the post condition of the Operation connected to the Transition.
	///
	virtual std::shared_ptr<UML::CommonStructure::Constraint> 	getPostCondition(void) const;

	virtual void	setPostCondition(std::shared_ptr<UML::CommonStructure::Constraint> newPostCondition);
	virtual void	clearPostCondition(void);

	///
	/// @var preCondition
	/// @description
	/// Attribute preCondition has the following properties:
	///   Subsets attribute UML::StateMachines::Transition::guard
	///
	/// Specifies the precondition of the Transition. It specifies the Condition that should be verified before triggering the Transition. This guard condition added to the source State will be evaluated as part of the precondition of the Operation referred by the Transition if any.
	///
	virtual std::shared_ptr<UML::CommonStructure::Constraint> 	getPreCondition(void) const;

	virtual void	setPreCondition(std::shared_ptr<UML::CommonStructure::Constraint> newPreCondition);
	virtual void	clearPreCondition(void);

	///
	/// @var referred
	/// @description
	/// Attribute referred has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///
	/// This association refers to the associated Operation. It is derived from the Operation of the CallEvent Trigger when applicable.
	///
	virtual const std::vector<std::shared_ptr<UML::Classification::Operation>> & 	getReferred(void) const;

protected:
	virtual void	addReferred(std::shared_ptr<UML::Classification::Operation> newReferred);
	virtual void	removeReferred(std::shared_ptr<UML::Classification::Operation> oldReferred);
	virtual void	clearReferred(void);
public:

	///
	/// @method referred
	/// @return std::vector<std::shared_ptr<UML::Classification::Operation>>
	/// @description
	///
	/// Derivation for ProtocolTransition::/referred
	///
	virtual std::vector<std::shared_ptr<UML::Classification::Operation>>	referred(void);
};

} // StateMachines
} // UML

#endif // UML_STATEMACHINES_PROTOCOLTRANSITION
