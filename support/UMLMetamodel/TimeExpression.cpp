///
/// @header UML::Values::TimeExpression
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class TimeExpression
///
/// @description
///
/// A TimeExpression is a ValueSpecification that represents a time value.
///
/// Rule:  no_expr_requires_observation
/// Description:
///	If a TimeExpression has no expr, then it must have a single observation that is a TimeObservation.
/// Body:
///	expr = null implies (observation->size() = 1 and observation->forAll(oclIsKindOf(TimeObservation)))
///

#include <TimeExpression.h>

#include <ValueSpecification.h>
#include <Observation.h>

UML::Values::TimeExpression::TimeExpression(void)
{
}

std::shared_ptr<UML::Values::ValueSpecification> UML::Values::TimeExpression::getExpr(void) const
{
	return _expr;
}

void UML::Values::TimeExpression::setExpr(std::shared_ptr<UML::Values::ValueSpecification> newExpr)
{
	_expr	= newExpr;

	addOwnedElement(newExpr);
}

void UML::Values::TimeExpression::clearExpr(void)
{
	removeOwnedElement(_expr);

	_expr.reset();
}

const std::vector<std::shared_ptr<UML::Values::Observation>> & UML::Values::TimeExpression::getObservation(void) const
{
	return _observation;
}

void UML::Values::TimeExpression::addObservation(std::shared_ptr<UML::Values::Observation> newObservation)
{
	for (std::vector<std::shared_ptr<UML::Values::Observation>>::iterator i = _observation.begin();
	  i != _observation.end();
	  i++)
		if (*i == newObservation)
			return;

	_observation.push_back(newObservation);
}

void UML::Values::TimeExpression::removeObservation(std::shared_ptr<UML::Values::Observation> oldObservation)
{
	for (std::vector<std::shared_ptr<UML::Values::Observation>>::iterator i = _observation.begin();
	  i != _observation.end();
	  i++)
		if (*i == oldObservation)
		{
			_observation.erase(i);
			return;
		}
}

void UML::Values::TimeExpression::clearObservation(void)
{
	_observation.clear();
}
