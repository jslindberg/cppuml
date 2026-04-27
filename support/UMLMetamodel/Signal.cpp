///
/// @header UML::SimpleClassifiers::Signal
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
/// @class Signal
///
/// @description
///
/// A Signal is a specification of a kind of communication between objects in which a reaction is asynchronously triggered in the receiver without a reply.
///

#include <Signal.h>

#include <Property.h>

UML::SimpleClassifiers::Signal::Signal(void)
{
}

const std::vector<std::shared_ptr<UML::Classification::Property>> & UML::SimpleClassifiers::Signal::getOwnedAttribute(void) const
{
	return _ownedAttribute;
}

void UML::SimpleClassifiers::Signal::addOwnedAttribute(std::shared_ptr<UML::Classification::Property> newOwnedAttribute)
{
	for (std::vector<std::shared_ptr<UML::Classification::Property>>::iterator i = _ownedAttribute.begin();
	  i != _ownedAttribute.end();
	  i++)
		if (*i == newOwnedAttribute)
			return;

	_ownedAttribute.push_back(newOwnedAttribute);

	addAttribute(newOwnedAttribute);
	addOwnedMember(newOwnedAttribute);
}

void UML::SimpleClassifiers::Signal::removeOwnedAttribute(std::shared_ptr<UML::Classification::Property> oldOwnedAttribute)
{
	removeAttribute(oldOwnedAttribute);
	removeOwnedMember(oldOwnedAttribute);

	for (std::vector<std::shared_ptr<UML::Classification::Property>>::iterator i = _ownedAttribute.begin();
	  i != _ownedAttribute.end();
	  i++)
		if (*i == oldOwnedAttribute)
		{
			_ownedAttribute.erase(i);
			return;
		}
}

void UML::SimpleClassifiers::Signal::clearOwnedAttribute(void)
{
	for (std::vector<std::shared_ptr<UML::Classification::Property>>::iterator i = _ownedAttribute.begin();
	  i != _ownedAttribute.end();
	  i++)
	{
		removeAttribute(*i);
		removeOwnedMember(*i);
	}

	_ownedAttribute.clear();
}
