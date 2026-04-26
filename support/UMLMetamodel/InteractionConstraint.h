///
/// @header UML::Interactions::InteractionConstraint
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class InteractionConstraint
///
/// @description
///
/// An InteractionConstraint is a Boolean expression that guards an operand in a CombinedFragment.
///
/// Rule:  minint_maxint
/// Description:
///	Minint/maxint can only be present if the InteractionConstraint is associated with the operand of a loop CombinedFragment.
/// Body:
///	maxint->notEmpty() or minint->notEmpty() implies
///	interactionOperand.combinedFragment.interactionOperator =
///	InteractionOperatorKind::loop
///
/// Rule:  minint_non_negative
/// Description:
///	If minint is specified, then the expression must evaluate to a non-negative integer.
/// Body:
///	minint->notEmpty() implies 
///	minint->asSequence()->first().integerValue() >= 0
///
/// Rule:  maxint_positive
/// Description:
///	If maxint is specified, then the expression must evaluate to a positive integer.
/// Body:
///	maxint->notEmpty() implies 
///	maxint->asSequence()->first().integerValue() > 0
///
/// Rule:  dynamic_variables
/// Description:
///	The dynamic variables that take part in the constraint must be owned by the ConnectableElement corresponding to the covered Lifeline.
/// Body:
///	<empty>
///
/// Rule:  global_data
/// Description:
///	The constraint may contain references to global data or write-once data.
/// Body:
///	<empty>
///
/// Rule:  maxint_greater_equal_minint
/// Description:
///	If maxint is specified, then minint must be specified and the evaluation of maxint must be >= the evaluation of minint.
/// Body:
///	maxint->notEmpty() implies (minint->notEmpty() and 
///	maxint->asSequence()->first().integerValue() >=
///	minint->asSequence()->first().integerValue() )
///

#ifndef UML_INTERACTIONS_INTERACTIONCONSTRAINT
#define UML_INTERACTIONS_INTERACTIONCONSTRAINT

#include <Constraint.h>
#include <InteractionsEnumerations.h>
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
namespace Interactions
{

class InteractionConstraint :
  public virtual UML::CommonStructure::Constraint
{
protected:
	mutable std::shared_ptr<UML::Values::ValueSpecification>	_maxint;
	///
	/// @var maxint
	/// @description
	/// Attribute maxint has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// The maximum number of iterations of a loop
	///

	mutable std::shared_ptr<UML::Values::ValueSpecification>	_minint;
	///
	/// @var minint
	/// @description
	/// Attribute minint has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// The minimum number of iterations of a loop
	///

public:
	InteractionConstraint(void);
	///
	/// @var maxint
	/// @description
	/// Attribute maxint has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// The maximum number of iterations of a loop
	///
	virtual std::shared_ptr<UML::Values::ValueSpecification> 	getMaxint(void) const;

	virtual void	setMaxint(std::shared_ptr<UML::Values::ValueSpecification> newMaxint);
	virtual void	clearMaxint(void);

	///
	/// @var minint
	/// @description
	/// Attribute minint has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// The minimum number of iterations of a loop
	///
	virtual std::shared_ptr<UML::Values::ValueSpecification> 	getMinint(void) const;

	virtual void	setMinint(std::shared_ptr<UML::Values::ValueSpecification> newMinint);
	virtual void	clearMinint(void);

};

} // Interactions
} // UML

#endif // UML_INTERACTIONS_INTERACTIONCONSTRAINT