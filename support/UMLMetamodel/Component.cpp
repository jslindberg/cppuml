///
/// @header UML::StructuredClassifiers::Component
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
/// @class Component
///
/// @description
///
/// A Component represents a modular part of a system that encapsulates its contents and whose manifestation is replaceable within its environment.  
///
/// Rule:  no_nested_classifiers
/// Description:
///	A Component cannot nest Classifiers.
/// Body:
///	nestedClassifier->isEmpty()
///
/// Rule:  no_packaged_elements
/// Description:
///	A Component nested in a Class cannot have any packaged elements.
/// Body:
///	nestingClass <> null implies packagedElement->isEmpty()
///

#include <Component.h>

#include <PackageableElement.h>
#include <Interface.h>
#include <ComponentRealization.h>

UML::StructuredClassifiers::Component::Component(void) :
  _isIndirectlyInstantiated(false)
{
}

bool UML::StructuredClassifiers::Component::getIsIndirectlyInstantiated(void) const
{
	return _isIndirectlyInstantiated;
}

void UML::StructuredClassifiers::Component::setIsIndirectlyInstantiated(bool newIsIndirectlyInstantiated)
{
	_isIndirectlyInstantiated	= newIsIndirectlyInstantiated;
}

void UML::StructuredClassifiers::Component::clearIsIndirectlyInstantiated(void)
{
	_isIndirectlyInstantiated	= false;
}

const std::vector<std::shared_ptr<UML::CommonStructure::PackageableElement>> & UML::StructuredClassifiers::Component::getPackagedElement(void) const
{
	return _packagedElement;
}

void UML::StructuredClassifiers::Component::addPackagedElement(std::shared_ptr<UML::CommonStructure::PackageableElement> newPackagedElement)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::PackageableElement>>::iterator i = _packagedElement.begin();
	  i != _packagedElement.end();
	  i++)
		if (*i == newPackagedElement)
			return;

	_packagedElement.push_back(newPackagedElement);

	addOwnedMember(newPackagedElement);
}

void UML::StructuredClassifiers::Component::removePackagedElement(std::shared_ptr<UML::CommonStructure::PackageableElement> oldPackagedElement)
{
	removeOwnedMember(oldPackagedElement);

	for (std::vector<std::shared_ptr<UML::CommonStructure::PackageableElement>>::iterator i = _packagedElement.begin();
	  i != _packagedElement.end();
	  i++)
		if (*i == oldPackagedElement)
		{
			_packagedElement.erase(i);
			return;
		}
}

void UML::StructuredClassifiers::Component::clearPackagedElement(void)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::PackageableElement>>::iterator i = _packagedElement.begin();
	  i != _packagedElement.end();
	  i++)
	{
		removeOwnedMember(*i);
	}

	_packagedElement.clear();
}

const std::vector<std::shared_ptr<UML::SimpleClassifiers::Interface>> & UML::StructuredClassifiers::Component::getProvided(void) const
{
	return _provided;
}

void UML::StructuredClassifiers::Component::addProvided(std::shared_ptr<UML::SimpleClassifiers::Interface> newProvided)
{
	for (std::vector<std::shared_ptr<UML::SimpleClassifiers::Interface>>::iterator i = _provided.begin();
	  i != _provided.end();
	  i++)
		if (*i == newProvided)
			return;

	_provided.push_back(newProvided);
}

void UML::StructuredClassifiers::Component::removeProvided(std::shared_ptr<UML::SimpleClassifiers::Interface> oldProvided)
{
	for (std::vector<std::shared_ptr<UML::SimpleClassifiers::Interface>>::iterator i = _provided.begin();
	  i != _provided.end();
	  i++)
		if (*i == oldProvided)
		{
			_provided.erase(i);
			return;
		}
}

void UML::StructuredClassifiers::Component::clearProvided(void)
{
	_provided.clear();
}

const std::vector<std::shared_ptr<UML::StructuredClassifiers::ComponentRealization>> & UML::StructuredClassifiers::Component::getRealization(void) const
{
	return _realization;
}

void UML::StructuredClassifiers::Component::addRealization(std::shared_ptr<UML::StructuredClassifiers::ComponentRealization> newRealization)
{
	for (std::vector<std::shared_ptr<UML::StructuredClassifiers::ComponentRealization>>::iterator i = _realization.begin();
	  i != _realization.end();
	  i++)
		if (*i == newRealization)
			return;

	_realization.push_back(newRealization);

	addOwnedElement(newRealization);
	// Attribute Realization subsets the unnavigable association supplierDependency
}

void UML::StructuredClassifiers::Component::removeRealization(std::shared_ptr<UML::StructuredClassifiers::ComponentRealization> oldRealization)
{
	removeOwnedElement(oldRealization);
	// Attribute Realization subsets the unnavigable association supplierDependency

	for (std::vector<std::shared_ptr<UML::StructuredClassifiers::ComponentRealization>>::iterator i = _realization.begin();
	  i != _realization.end();
	  i++)
		if (*i == oldRealization)
		{
			_realization.erase(i);
			return;
		}
}

void UML::StructuredClassifiers::Component::clearRealization(void)
{
	for (std::vector<std::shared_ptr<UML::StructuredClassifiers::ComponentRealization>>::iterator i = _realization.begin();
	  i != _realization.end();
	  i++)
	{
		removeOwnedElement(*i);
		// Attribute Realization subsets the unnavigable association supplierDependency
	}

	_realization.clear();
}

const std::vector<std::shared_ptr<UML::SimpleClassifiers::Interface>> & UML::StructuredClassifiers::Component::getRequired(void) const
{
	return _required;
}

void UML::StructuredClassifiers::Component::addRequired(std::shared_ptr<UML::SimpleClassifiers::Interface> newRequired)
{
	for (std::vector<std::shared_ptr<UML::SimpleClassifiers::Interface>>::iterator i = _required.begin();
	  i != _required.end();
	  i++)
		if (*i == newRequired)
			return;

	_required.push_back(newRequired);
}

void UML::StructuredClassifiers::Component::removeRequired(std::shared_ptr<UML::SimpleClassifiers::Interface> oldRequired)
{
	for (std::vector<std::shared_ptr<UML::SimpleClassifiers::Interface>>::iterator i = _required.begin();
	  i != _required.end();
	  i++)
		if (*i == oldRequired)
		{
			_required.erase(i);
			return;
		}
}

void UML::StructuredClassifiers::Component::clearRequired(void)
{
	_required.clear();
}

std::vector<std::shared_ptr<UML::SimpleClassifiers::Interface>> UML::StructuredClassifiers::Component::provided(void)
{
	//
	// Behavior:
	//	result = (let 	ris : Set(Interface) = allRealizedInterfaces(),
	//	          realizingClassifiers : Set(Classifier) =  self.realization.realizingClassifier->union(self.allParents()->collect(realization.realizingClassifier))->asSet(),
	//	          allRealizingClassifiers : Set(Classifier) = realizingClassifiers->union(realizingClassifiers.allParents())->asSet(),
	//	          realizingClassifierInterfaces : Set(Interface) = allRealizingClassifiers->iterate(c; rci : Set(Interface) = Set{} | rci->union(c.allRealizedInterfaces())),
	//	          ports : Set(Port) = self.ownedPort->union(allParents()->collect(ownedPort))->asSet(),
	//	          providedByPorts : Set(Interface) = ports.provided->asSet()
	//	  in     ris->union(realizingClassifierInterfaces) ->union(providedByPorts)->asSet())
	//
	return std::vector<std::shared_ptr<UML::SimpleClassifiers::Interface>>();
}

std::vector<std::shared_ptr<UML::SimpleClassifiers::Interface>> UML::StructuredClassifiers::Component::required(void)
{
	//
	// Behavior:
	//	result = (let 	uis : Set(Interface) = allUsedInterfaces(),
	//	          realizingClassifiers : Set(Classifier) = self.realization.realizingClassifier->union(self.allParents()->collect(realization.realizingClassifier))->asSet(),
	//	          allRealizingClassifiers : Set(Classifier) = realizingClassifiers->union(realizingClassifiers.allParents())->asSet(),
	//	          realizingClassifierInterfaces : Set(Interface) = allRealizingClassifiers->iterate(c; rci : Set(Interface) = Set{} | rci->union(c.allUsedInterfaces())),
	//	          ports : Set(Port) = self.ownedPort->union(allParents()->collect(ownedPort))->asSet(),
	//	          usedByPorts : Set(Interface) = ports.required->asSet()
	//	  in	    uis->union(realizingClassifierInterfaces)->union(usedByPorts)->asSet()
	//	  )
	//
	return std::vector<std::shared_ptr<UML::SimpleClassifiers::Interface>>();
}
