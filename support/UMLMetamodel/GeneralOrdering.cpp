///
/// @header UML::Interactions::GeneralOrdering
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
/// @class GeneralOrdering
///
/// @description
///
/// A GeneralOrdering represents a binary relation between two OccurrenceSpecifications, to describe that one OccurrenceSpecification must occur before the other in a valid trace. This mechanism provides the ability to define partial orders of OccurrenceSpecifications that may otherwise not have a specified order.
///
/// Rule:  irreflexive_transitive_closure
/// Description:
///	An occurrence specification must not be ordered relative to itself through a series of general orderings. (In other words, the transitive closure of the general orderings is irreflexive.)
/// Body:
///	after->closure(toAfter.after)->excludes(before)
///

#include <GeneralOrdering.h>

#include <OccurrenceSpecification.h>

UML::Interactions::GeneralOrdering::GeneralOrdering(void)
{
}

std::shared_ptr<UML::Interactions::OccurrenceSpecification> UML::Interactions::GeneralOrdering::getAfter(void) const
{
	return _after;
}

void UML::Interactions::GeneralOrdering::setAfter(std::shared_ptr<UML::Interactions::OccurrenceSpecification> newAfter)
{
	_after	= newAfter;
}

void UML::Interactions::GeneralOrdering::clearAfter(void)
{
	_after.reset();
}

std::shared_ptr<UML::Interactions::OccurrenceSpecification> UML::Interactions::GeneralOrdering::getBefore(void) const
{
	return _before;
}

void UML::Interactions::GeneralOrdering::setBefore(std::shared_ptr<UML::Interactions::OccurrenceSpecification> newBefore)
{
	_before	= newBefore;
}

void UML::Interactions::GeneralOrdering::clearBefore(void)
{
	_before.reset();
}
