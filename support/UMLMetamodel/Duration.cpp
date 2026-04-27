///
/// @header UML::Values::Duration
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
/// @class Duration
///
/// @description
///
/// A Duration is a ValueSpecification that specifies the temporal distance between two time instants.
///
/// Rule:  no_expr_requires_observation
/// Description:
///	If a Duration has no expr, then it must have a single observation that is a DurationObservation.
/// Body:
///	expr = null implies (observation->size() = 1 and observation->forAll(oclIsKindOf(DurationObservation)))
///

#include <Duration.h>

#include <ValueSpecification.h>
#include <Observation.h>

UML::Values::Duration::Duration(void)
{
}

std::shared_ptr<UML::Values::ValueSpecification> UML::Values::Duration::getExpr(void) const
{
	return _expr;
}

void UML::Values::Duration::setExpr(std::shared_ptr<UML::Values::ValueSpecification> newExpr)
{
	_expr	= newExpr;

	addOwnedElement(newExpr);
}

void UML::Values::Duration::clearExpr(void)
{
	removeOwnedElement(_expr);

	_expr.reset();
}

const std::vector<std::shared_ptr<UML::Values::Observation>> & UML::Values::Duration::getObservation(void) const
{
	return _observation;
}

void UML::Values::Duration::addObservation(std::shared_ptr<UML::Values::Observation> newObservation)
{
	for (std::vector<std::shared_ptr<UML::Values::Observation>>::iterator i = _observation.begin();
	  i != _observation.end();
	  i++)
		if (*i == newObservation)
			return;

	_observation.push_back(newObservation);
}

void UML::Values::Duration::removeObservation(std::shared_ptr<UML::Values::Observation> oldObservation)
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

void UML::Values::Duration::clearObservation(void)
{
	_observation.clear();
}
