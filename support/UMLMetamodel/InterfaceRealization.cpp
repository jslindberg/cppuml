///
/// @header UML::SimpleClassifiers::InterfaceRealization
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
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
