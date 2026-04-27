///
/// @header UML::SimpleClassifiers::InterfaceRealization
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
/// @class InterfaceRealization
///
/// @description
///
/// An InterfaceRealization is a specialized realization relationship between a BehavioredClassifier and an Interface. This relationship signifies that the realizing BehavioredClassifier conforms to the contract specified by the Interface.
///

#include <InterfaceRealization.h>

#include <Interface.h>
#include <BehavioredClassifier.h>

UML::SimpleClassifiers::InterfaceRealization::InterfaceRealization(void)
{
}

std::shared_ptr<UML::SimpleClassifiers::Interface> UML::SimpleClassifiers::InterfaceRealization::getContract(void) const
{
	return _contract;
}

void UML::SimpleClassifiers::InterfaceRealization::setContract(std::shared_ptr<UML::SimpleClassifiers::Interface> newContract)
{
	_contract	= newContract;

	addSupplier(newContract);
}

void UML::SimpleClassifiers::InterfaceRealization::clearContract(void)
{
	removeSupplier(_contract);

	_contract.reset();
}

std::shared_ptr<UML::SimpleClassifiers::BehavioredClassifier> UML::SimpleClassifiers::InterfaceRealization::getImplementingClassifier(void) const
{
	return _implementingClassifier;
}

void UML::SimpleClassifiers::InterfaceRealization::setImplementingClassifier(std::shared_ptr<UML::SimpleClassifiers::BehavioredClassifier> newImplementingClassifier)
{
	_implementingClassifier	= newImplementingClassifier;

	addClient(newImplementingClassifier);
	setOwner(newImplementingClassifier);
}

void UML::SimpleClassifiers::InterfaceRealization::clearImplementingClassifier(void)
{
	removeClient(_implementingClassifier);

	_implementingClassifier.reset();
}
