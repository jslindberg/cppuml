///
/// @header UML::SimpleClassifiers::Enumeration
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
/// @class Enumeration
///
/// @description
///
/// An Enumeration is a DataType whose values are enumerated in the model as EnumerationLiterals.
///
/// Rule:  immutable
/// Body:
///	ownedAttribute->forAll(isReadOnly)
///

#include <Enumeration.h>

#include <EnumerationLiteral.h>

UML::SimpleClassifiers::Enumeration::Enumeration(void)
{
}

const std::vector<std::shared_ptr<UML::SimpleClassifiers::EnumerationLiteral>> & UML::SimpleClassifiers::Enumeration::getOwnedLiteral(void) const
{
	return _ownedLiteral;
}

void UML::SimpleClassifiers::Enumeration::addOwnedLiteral(std::shared_ptr<UML::SimpleClassifiers::EnumerationLiteral> newOwnedLiteral)
{
	for (std::vector<std::shared_ptr<UML::SimpleClassifiers::EnumerationLiteral>>::iterator i = _ownedLiteral.begin();
	  i != _ownedLiteral.end();
	  i++)
		if (*i == newOwnedLiteral)
			return;

	_ownedLiteral.push_back(newOwnedLiteral);

	addOwnedMember(newOwnedLiteral);
}

void UML::SimpleClassifiers::Enumeration::removeOwnedLiteral(std::shared_ptr<UML::SimpleClassifiers::EnumerationLiteral> oldOwnedLiteral)
{
	removeOwnedMember(oldOwnedLiteral);

	for (std::vector<std::shared_ptr<UML::SimpleClassifiers::EnumerationLiteral>>::iterator i = _ownedLiteral.begin();
	  i != _ownedLiteral.end();
	  i++)
		if (*i == oldOwnedLiteral)
		{
			_ownedLiteral.erase(i);
			return;
		}
}

void UML::SimpleClassifiers::Enumeration::clearOwnedLiteral(void)
{
	for (std::vector<std::shared_ptr<UML::SimpleClassifiers::EnumerationLiteral>>::iterator i = _ownedLiteral.begin();
	  i != _ownedLiteral.end();
	  i++)
	{
		removeOwnedMember(*i);
	}

	_ownedLiteral.clear();
}
