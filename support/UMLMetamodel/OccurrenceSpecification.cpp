///
/// @header UML::Interactions::OccurrenceSpecification
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class OccurrenceSpecification
///
/// @description
///
/// An OccurrenceSpecification is the basic semantic unit of Interactions. The sequences of occurrences specified by them are the meanings of Interactions.
///

#include <OccurrenceSpecification.h>

#include <Lifeline.h>
#include <GeneralOrdering.h>

UML::Interactions::OccurrenceSpecification::OccurrenceSpecification(void)
{
}

std::shared_ptr<UML::Interactions::Lifeline> UML::Interactions::OccurrenceSpecification::getCoveredRedefined(void) const
{
	return std::dynamic_pointer_cast<UML::Interactions::Lifeline>(getCovered().empty() ?
	  nullptr : getCovered()[0]);
}

void UML::Interactions::OccurrenceSpecification::setCoveredRedefined(std::shared_ptr<UML::Interactions::Lifeline> newCovered)
{
	UML::Interactions::InteractionFragment::clearCovered();
	UML::Interactions::InteractionFragment::addCovered(newCovered);
}

void UML::Interactions::OccurrenceSpecification::clearCoveredRedefined(void)
{
	UML::Interactions::InteractionFragment::clearCovered();
}

const std::vector<std::shared_ptr<UML::Interactions::GeneralOrdering>> & UML::Interactions::OccurrenceSpecification::getToAfter(void) const
{
	return _toAfter;
}

void UML::Interactions::OccurrenceSpecification::addToAfter(std::shared_ptr<UML::Interactions::GeneralOrdering> newToAfter)
{
	for (std::vector<std::shared_ptr<UML::Interactions::GeneralOrdering>>::iterator i = _toAfter.begin();
	  i != _toAfter.end();
	  i++)
		if (*i == newToAfter)
			return;

	_toAfter.push_back(newToAfter);
}

void UML::Interactions::OccurrenceSpecification::removeToAfter(std::shared_ptr<UML::Interactions::GeneralOrdering> oldToAfter)
{
	for (std::vector<std::shared_ptr<UML::Interactions::GeneralOrdering>>::iterator i = _toAfter.begin();
	  i != _toAfter.end();
	  i++)
		if (*i == oldToAfter)
		{
			_toAfter.erase(i);
			return;
		}
}

void UML::Interactions::OccurrenceSpecification::clearToAfter(void)
{
	_toAfter.clear();
}

const std::vector<std::shared_ptr<UML::Interactions::GeneralOrdering>> & UML::Interactions::OccurrenceSpecification::getToBefore(void) const
{
	return _toBefore;
}

void UML::Interactions::OccurrenceSpecification::addToBefore(std::shared_ptr<UML::Interactions::GeneralOrdering> newToBefore)
{
	for (std::vector<std::shared_ptr<UML::Interactions::GeneralOrdering>>::iterator i = _toBefore.begin();
	  i != _toBefore.end();
	  i++)
		if (*i == newToBefore)
			return;

	_toBefore.push_back(newToBefore);
}

void UML::Interactions::OccurrenceSpecification::removeToBefore(std::shared_ptr<UML::Interactions::GeneralOrdering> oldToBefore)
{
	for (std::vector<std::shared_ptr<UML::Interactions::GeneralOrdering>>::iterator i = _toBefore.begin();
	  i != _toBefore.end();
	  i++)
		if (*i == oldToBefore)
		{
			_toBefore.erase(i);
			return;
		}
}

void UML::Interactions::OccurrenceSpecification::clearToBefore(void)
{
	_toBefore.clear();
}
