///
/// @header UML::CommonStructure::Dependency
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
/// @class Dependency
///
/// @description
///
/// A Dependency is a Relationship that signifies that a single model Element or a set of model Elements requires other model Elements for their specification or implementation. This means that the complete semantics of the client Element(s) are either semantically or structurally dependent on the definition of the supplier Element(s).
///

#include <Dependency.h>

#include <NamedElement.h>

UML::CommonStructure::Dependency::Dependency(void)
{
}

const std::vector<std::shared_ptr<UML::CommonStructure::NamedElement>> & UML::CommonStructure::Dependency::getClient(void) const
{
	return _client;
}

void UML::CommonStructure::Dependency::addClient(std::shared_ptr<UML::CommonStructure::NamedElement> newClient)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::NamedElement>>::iterator i = _client.begin();
	  i != _client.end();
	  i++)
		if (*i == newClient)
			return;

	_client.push_back(newClient);

	addSource(newClient);
}

void UML::CommonStructure::Dependency::removeClient(std::shared_ptr<UML::CommonStructure::NamedElement> oldClient)
{
	removeSource(oldClient);

	for (std::vector<std::shared_ptr<UML::CommonStructure::NamedElement>>::iterator i = _client.begin();
	  i != _client.end();
	  i++)
		if (*i == oldClient)
		{
			_client.erase(i);
			return;
		}
}

void UML::CommonStructure::Dependency::clearClient(void)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::NamedElement>>::iterator i = _client.begin();
	  i != _client.end();
	  i++)
	{
		removeSource(*i);
	}

	_client.clear();
}

const std::vector<std::shared_ptr<UML::CommonStructure::NamedElement>> & UML::CommonStructure::Dependency::getSupplier(void) const
{
	return _supplier;
}

void UML::CommonStructure::Dependency::addSupplier(std::shared_ptr<UML::CommonStructure::NamedElement> newSupplier)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::NamedElement>>::iterator i = _supplier.begin();
	  i != _supplier.end();
	  i++)
		if (*i == newSupplier)
			return;

	_supplier.push_back(newSupplier);

	addTarget(newSupplier);
}

void UML::CommonStructure::Dependency::removeSupplier(std::shared_ptr<UML::CommonStructure::NamedElement> oldSupplier)
{
	removeTarget(oldSupplier);

	for (std::vector<std::shared_ptr<UML::CommonStructure::NamedElement>>::iterator i = _supplier.begin();
	  i != _supplier.end();
	  i++)
		if (*i == oldSupplier)
		{
			_supplier.erase(i);
			return;
		}
}

void UML::CommonStructure::Dependency::clearSupplier(void)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::NamedElement>>::iterator i = _supplier.begin();
	  i != _supplier.end();
	  i++)
	{
		removeTarget(*i);
	}

	_supplier.clear();
}
