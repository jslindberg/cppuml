///
/// @header UML::StructuredClassifiers::Association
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
/// @class Association
///
/// @description
///
/// A link is a tuple of values that refer to typed objects.  An Association classifies a set of links, each of which is an instance of the Association.  Each value in the link refers to an instance of the type of the corresponding end of the Association.
/// 
///
/// Rule:  specialized_end_number
/// Description:
///	An Association specializing another Association has the same number of ends as the other Association.
/// Body:
///	parents()->select(oclIsKindOf(Association)).oclAsType(Association)->forAll(p | p.memberEnd->size() = self.memberEnd->size())
///
/// Rule:  specialized_end_types
/// Description:
///	When an Association specializes another Association, every end of the specific Association corresponds to an end of the general Association, and the specific end reaches the same type or a subtype of the corresponding general end.
/// Body:
///	Sequence{1..memberEnd->size()}->
///		forAll(i | general->select(oclIsKindOf(Association)).oclAsType(Association)->
///			forAll(ga | self.memberEnd->at(i).type.conformsTo(ga.memberEnd->at(i).type)))
///
/// Rule:  binary_associations
/// Description:
///	Only binary Associations can be aggregations.
/// Body:
///	memberEnd->exists(aggregation <> AggregationKind::none) implies (memberEnd->size() = 2 and memberEnd->exists(aggregation = AggregationKind::none))
///
/// Rule:  association_ends
/// Description:
///	Ends of Associations with more than two ends must be owned by the Association itself.
/// Body:
///	memberEnd->size() > 2 implies ownedEnd->includesAll(memberEnd)
///
/// Rule:  ends_must_be_typed
/// Body:
///	memberEnd->forAll(type->notEmpty())
///

#include <Association.h>

#include <Type.h>
#include <Property.h>

UML::StructuredClassifiers::Association::Association(void) :
  _isDerived(false)
{
}

const std::vector<std::shared_ptr<UML::CommonStructure::Type>> & UML::StructuredClassifiers::Association::getEndType(void) const
{
	return _endType;
}

void UML::StructuredClassifiers::Association::addEndType(std::shared_ptr<UML::CommonStructure::Type> newEndType)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::Type>>::iterator i = _endType.begin();
	  i != _endType.end();
	  i++)
		if (*i == newEndType)
			return;

	_endType.push_back(newEndType);

	addRelatedElement(newEndType);
}

void UML::StructuredClassifiers::Association::removeEndType(std::shared_ptr<UML::CommonStructure::Type> oldEndType)
{
	removeRelatedElement(oldEndType);

	for (std::vector<std::shared_ptr<UML::CommonStructure::Type>>::iterator i = _endType.begin();
	  i != _endType.end();
	  i++)
		if (*i == oldEndType)
		{
			_endType.erase(i);
			return;
		}
}

void UML::StructuredClassifiers::Association::clearEndType(void)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::Type>>::iterator i = _endType.begin();
	  i != _endType.end();
	  i++)
	{
		removeRelatedElement(*i);
	}

	_endType.clear();
}

bool UML::StructuredClassifiers::Association::getIsDerived(void) const
{
	return _isDerived;
}

void UML::StructuredClassifiers::Association::setIsDerived(bool newIsDerived)
{
	_isDerived	= newIsDerived;
}

void UML::StructuredClassifiers::Association::clearIsDerived(void)
{
	_isDerived	= false;
}

const std::vector<std::shared_ptr<UML::Classification::Property>> & UML::StructuredClassifiers::Association::getMemberEnd(void) const
{
	return _memberEnd;
}

void UML::StructuredClassifiers::Association::addMemberEnd(std::shared_ptr<UML::Classification::Property> newMemberEnd)
{
	for (std::vector<std::shared_ptr<UML::Classification::Property>>::iterator i = _memberEnd.begin();
	  i != _memberEnd.end();
	  i++)
		if (*i == newMemberEnd)
			return;

	_memberEnd.push_back(newMemberEnd);

	addMember(newMemberEnd);
}

void UML::StructuredClassifiers::Association::removeMemberEnd(std::shared_ptr<UML::Classification::Property> oldMemberEnd)
{
	removeMember(oldMemberEnd);

	for (std::vector<std::shared_ptr<UML::Classification::Property>>::iterator i = _memberEnd.begin();
	  i != _memberEnd.end();
	  i++)
		if (*i == oldMemberEnd)
		{
			_memberEnd.erase(i);
			return;
		}
}

void UML::StructuredClassifiers::Association::clearMemberEnd(void)
{
	for (std::vector<std::shared_ptr<UML::Classification::Property>>::iterator i = _memberEnd.begin();
	  i != _memberEnd.end();
	  i++)
	{
		removeMember(*i);
	}

	_memberEnd.clear();
}

const std::vector<std::shared_ptr<UML::Classification::Property>> & UML::StructuredClassifiers::Association::getNavigableOwnedEnd(void) const
{
	return _navigableOwnedEnd;
}

void UML::StructuredClassifiers::Association::addNavigableOwnedEnd(std::shared_ptr<UML::Classification::Property> newNavigableOwnedEnd)
{
	for (std::vector<std::shared_ptr<UML::Classification::Property>>::iterator i = _navigableOwnedEnd.begin();
	  i != _navigableOwnedEnd.end();
	  i++)
		if (*i == newNavigableOwnedEnd)
			return;

	_navigableOwnedEnd.push_back(newNavigableOwnedEnd);

	addOwnedEnd(newNavigableOwnedEnd);
}

void UML::StructuredClassifiers::Association::removeNavigableOwnedEnd(std::shared_ptr<UML::Classification::Property> oldNavigableOwnedEnd)
{
	removeOwnedEnd(oldNavigableOwnedEnd);

	for (std::vector<std::shared_ptr<UML::Classification::Property>>::iterator i = _navigableOwnedEnd.begin();
	  i != _navigableOwnedEnd.end();
	  i++)
		if (*i == oldNavigableOwnedEnd)
		{
			_navigableOwnedEnd.erase(i);
			return;
		}
}

void UML::StructuredClassifiers::Association::clearNavigableOwnedEnd(void)
{
	for (std::vector<std::shared_ptr<UML::Classification::Property>>::iterator i = _navigableOwnedEnd.begin();
	  i != _navigableOwnedEnd.end();
	  i++)
	{
		removeOwnedEnd(*i);
	}

	_navigableOwnedEnd.clear();
}

const std::vector<std::shared_ptr<UML::Classification::Property>> & UML::StructuredClassifiers::Association::getOwnedEnd(void) const
{
	return _ownedEnd;
}

void UML::StructuredClassifiers::Association::addOwnedEnd(std::shared_ptr<UML::Classification::Property> newOwnedEnd)
{
	for (std::vector<std::shared_ptr<UML::Classification::Property>>::iterator i = _ownedEnd.begin();
	  i != _ownedEnd.end();
	  i++)
		if (*i == newOwnedEnd)
			return;

	_ownedEnd.push_back(newOwnedEnd);

	addMemberEnd(newOwnedEnd);
	addFeature(newOwnedEnd);
	addOwnedMember(newOwnedEnd);
	// Attribute OwnedEnd subsets the unnavigable association redefinableElement
}

void UML::StructuredClassifiers::Association::removeOwnedEnd(std::shared_ptr<UML::Classification::Property> oldOwnedEnd)
{
	removeMemberEnd(oldOwnedEnd);
	removeFeature(oldOwnedEnd);
	removeOwnedMember(oldOwnedEnd);
	// Attribute OwnedEnd subsets the unnavigable association redefinableElement

	for (std::vector<std::shared_ptr<UML::Classification::Property>>::iterator i = _ownedEnd.begin();
	  i != _ownedEnd.end();
	  i++)
		if (*i == oldOwnedEnd)
		{
			_ownedEnd.erase(i);
			return;
		}
}

void UML::StructuredClassifiers::Association::clearOwnedEnd(void)
{
	for (std::vector<std::shared_ptr<UML::Classification::Property>>::iterator i = _ownedEnd.begin();
	  i != _ownedEnd.end();
	  i++)
	{
		removeMemberEnd(*i);
		removeFeature(*i);
		removeOwnedMember(*i);
		// Attribute OwnedEnd subsets the unnavigable association redefinableElement
	}

	_ownedEnd.clear();
}

std::vector<std::shared_ptr<UML::CommonStructure::Type>> UML::StructuredClassifiers::Association::endType(void)
{
	//
	// Behavior:
	//	result = (memberEnd->collect(type)->asSet())
	//
	return std::vector<std::shared_ptr<UML::CommonStructure::Type>>();
}
