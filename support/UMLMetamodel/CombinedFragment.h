///
/// @header UML::Interactions::CombinedFragment
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class CombinedFragment
///
/// @description
///
/// A CombinedFragment defines an expression of InteractionFragments. A CombinedFragment is defined by an interaction operator and corresponding InteractionOperands. Through the use of CombinedFragments the user will be able to describe a number of traces in a compact and concise manner.
///
/// Rule:  break
/// Description:
///	If the interactionOperator is break, the corresponding InteractionOperand must cover all Lifelines covered by the enclosing InteractionFragment.
/// Body:
///	interactionOperator=InteractionOperatorKind::break  implies   
///	enclosingInteraction.oclAsType(InteractionFragment)->asSet()->union(
///	   enclosingOperand.oclAsType(InteractionFragment)->asSet()).covered->asSet() = self.covered->asSet()
///
/// Rule:  consider_and_ignore
/// Description:
///	The interaction operators 'consider' and 'ignore' can only be used for the ConsiderIgnoreFragment subtype of CombinedFragment
/// Body:
///	((interactionOperator = InteractionOperatorKind::consider) or (interactionOperator =  InteractionOperatorKind::ignore)) implies oclIsKindOf(ConsiderIgnoreFragment)
///
/// Rule:  opt_loop_break_neg
/// Description:
///	If the interactionOperator is opt, loop, break, assert or neg, there must be exactly one operand.
/// Body:
///	(interactionOperator =  InteractionOperatorKind::opt or interactionOperator = InteractionOperatorKind::loop or
///	interactionOperator = InteractionOperatorKind::break or interactionOperator = InteractionOperatorKind::assert or
///	interactionOperator = InteractionOperatorKind::neg)
///	implies operand->size()=1
///

#ifndef UML_INTERACTIONS_COMBINEDFRAGMENT
#define UML_INTERACTIONS_COMBINEDFRAGMENT

#include <InteractionFragment.h>
#include <InteractionsEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace Interactions
	{
		class Gate;
		class InteractionOperand;
	}
}

namespace UML
{
namespace Interactions
{

class CombinedFragment :
  public virtual InteractionFragment
{
protected:
	mutable std::vector<std::shared_ptr<UML::Interactions::Gate>>	_cfragmentGate;
	///
	/// @var cfragmentGate
	/// @description
	/// Attribute cfragmentGate has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// Specifies the gates that form the interface between this CombinedFragment and its surroundings
	///

	InteractionOperatorKind	_interactionOperator;
	///
	/// @var interactionOperator
	/// @description
	/// Attribute interactionOperator has no special properties.
	///
	/// Specifies the operation which defines the semantics of this combination of InteractionFragments.
	///

	mutable std::vector<std::shared_ptr<UML::Interactions::InteractionOperand>>	_operand;
	///
	/// @var operand
	/// @description
	/// Attribute operand has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///   Ordered
	///
	/// The set of operands of the combined fragment.
	///

public:
	CombinedFragment(void);
	///
	/// @var cfragmentGate
	/// @description
	/// Attribute cfragmentGate has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// Specifies the gates that form the interface between this CombinedFragment and its surroundings
	///
	virtual const std::vector<std::shared_ptr<UML::Interactions::Gate>> & 	getCfragmentGate(void) const;

	virtual void	addCfragmentGate(std::shared_ptr<UML::Interactions::Gate> newCfragmentGate);
	virtual void	removeCfragmentGate(std::shared_ptr<UML::Interactions::Gate> oldCfragmentGate);
	virtual void	clearCfragmentGate(void);

	///
	/// @var interactionOperator
	/// @description
	/// Attribute interactionOperator has no special properties.
	///
	/// Specifies the operation which defines the semantics of this combination of InteractionFragments.
	///
	virtual InteractionOperatorKind 	getInteractionOperator(void) const;

	virtual void	setInteractionOperator(InteractionOperatorKind newInteractionOperator);

	///
	/// @var operand
	/// @description
	/// Attribute operand has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///   Ordered
	///
	/// The set of operands of the combined fragment.
	///
	virtual const std::vector<std::shared_ptr<UML::Interactions::InteractionOperand>> & 	getOperand(void) const;

	virtual void	addOperand(std::shared_ptr<UML::Interactions::InteractionOperand> newOperand);
	virtual void	removeOperand(std::shared_ptr<UML::Interactions::InteractionOperand> oldOperand);
	virtual void	clearOperand(void);

};

} // Interactions
} // UML

#endif // UML_INTERACTIONS_COMBINEDFRAGMENT