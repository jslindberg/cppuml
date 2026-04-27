///
/// @header UML::Interactions::InteractionConstraint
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

#include <InteractionConstraint.h>

#include <ValueSpecification.h>

UML::Interactions::InteractionConstraint::InteractionConstraint(void)
{
}

std::shared_ptr<UML::Values::ValueSpecification> UML::Interactions::InteractionConstraint::getMaxint(void) const
{
	return _maxint;
}

void UML::Interactions::InteractionConstraint::setMaxint(std::shared_ptr<UML::Values::ValueSpecification> newMaxint)
{
	_maxint	= newMaxint;

	addOwnedElement(newMaxint);
}

void UML::Interactions::InteractionConstraint::clearMaxint(void)
{
	removeOwnedElement(_maxint);

	_maxint.reset();
}

std::shared_ptr<UML::Values::ValueSpecification> UML::Interactions::InteractionConstraint::getMinint(void) const
{
	return _minint;
}

void UML::Interactions::InteractionConstraint::setMinint(std::shared_ptr<UML::Values::ValueSpecification> newMinint)
{
	_minint	= newMinint;

	addOwnedElement(newMinint);
}

void UML::Interactions::InteractionConstraint::clearMinint(void)
{
	removeOwnedElement(_minint);

	_minint.reset();
}
