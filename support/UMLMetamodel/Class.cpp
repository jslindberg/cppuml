///
/// @header UML::StructuredClassifiers::Class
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
/// @class Class
///
/// @description
///
/// A Class classifies a set of objects and specifies the features that characterize the structure and behavior of those objects.  A Class may have an internal structure and Ports.
/// 
///
/// Rule:  passive_class
/// Description:
///	Only an active Class may own Receptions and have a classifierBehavior.
/// Body:
///	not isActive implies (ownedReception->isEmpty() and classifierBehavior = null)
///

#include <Class.h>

#include <Extension.h>
#include <Classifier.h>
#include <Property.h>
#include <Operation.h>
#include <Reception.h>
#include <Class.h>

UML::StructuredClassifiers::Class::Class(void) :
  _isActive(false)
{
	_isAbstract	= false;
}

const std::vector<std::shared_ptr<UML::Packages::Extension>> & UML::StructuredClassifiers::Class::getExtension(void) const
{
	return _extension;
}

void UML::StructuredClassifiers::Class::addExtension(std::shared_ptr<UML::Packages::Extension> newExtension)
{
	for (std::vector<std::shared_ptr<UML::Packages::Extension>>::iterator i = _extension.begin();
	  i != _extension.end();
	  i++)
		if (*i == newExtension)
			return;

	_extension.push_back(newExtension);
}

void UML::StructuredClassifiers::Class::removeExtension(std::shared_ptr<UML::Packages::Extension> oldExtension)
{
	for (std::vector<std::shared_ptr<UML::Packages::Extension>>::iterator i = _extension.begin();
	  i != _extension.end();
	  i++)
		if (*i == oldExtension)
		{
			_extension.erase(i);
			return;
		}
}

void UML::StructuredClassifiers::Class::clearExtension(void)
{
	_extension.clear();
}

bool UML::StructuredClassifiers::Class::getIsActive(void) const
{
	return _isActive;
}

void UML::StructuredClassifiers::Class::setIsActive(bool newIsActive)
{
	_isActive	= newIsActive;
}

void UML::StructuredClassifiers::Class::clearIsActive(void)
{
	_isActive	= false;
}

const std::vector<std::shared_ptr<UML::Classification::Classifier>> & UML::StructuredClassifiers::Class::getNestedClassifier(void) const
{
	return _nestedClassifier;
}

void UML::StructuredClassifiers::Class::addNestedClassifier(std::shared_ptr<UML::Classification::Classifier> newNestedClassifier)
{
	for (std::vector<std::shared_ptr<UML::Classification::Classifier>>::iterator i = _nestedClassifier.begin();
	  i != _nestedClassifier.end();
	  i++)
		if (*i == newNestedClassifier)
			return;

	_nestedClassifier.push_back(newNestedClassifier);

	addOwnedMember(newNestedClassifier);
	// Attribute NestedClassifier subsets the unnavigable association redefinableElement
}

void UML::StructuredClassifiers::Class::removeNestedClassifier(std::shared_ptr<UML::Classification::Classifier> oldNestedClassifier)
{
	removeOwnedMember(oldNestedClassifier);
	// Attribute NestedClassifier subsets the unnavigable association redefinableElement

	for (std::vector<std::shared_ptr<UML::Classification::Classifier>>::iterator i = _nestedClassifier.begin();
	  i != _nestedClassifier.end();
	  i++)
		if (*i == oldNestedClassifier)
		{
			_nestedClassifier.erase(i);
			return;
		}
}

void UML::StructuredClassifiers::Class::clearNestedClassifier(void)
{
	for (std::vector<std::shared_ptr<UML::Classification::Classifier>>::iterator i = _nestedClassifier.begin();
	  i != _nestedClassifier.end();
	  i++)
	{
		removeOwnedMember(*i);
		// Attribute NestedClassifier subsets the unnavigable association redefinableElement
	}

	_nestedClassifier.clear();
}

const std::vector<std::shared_ptr<UML::Classification::Property>> & UML::StructuredClassifiers::Class::getOwnedAttributeRedefined(void) const
{
	std::vector<std::shared_ptr<UML::Classification::Property>>::size_type maxI(getOwnedAttribute().size());
	_ownedAttributeRedefined.resize(maxI);
	auto & tempAntecedent(getOwnedAttribute());

	for (std::vector<std::shared_ptr<UML::Classification::Property>>::size_type i = 0; i < maxI; i++)
		if (auto t = std::dynamic_pointer_cast<UML::Classification::Property>(tempAntecedent[i]))
			_ownedAttributeRedefined[i] = t;

	return _ownedAttributeRedefined;
}

void UML::StructuredClassifiers::Class::addOwnedAttributeRedefined(std::shared_ptr<UML::Classification::Property> newOwnedAttribute)
{
	UML::StructuredClassifiers::StructuredClassifier::addOwnedAttribute(newOwnedAttribute);
}

void UML::StructuredClassifiers::Class::removeOwnedAttributeRedefined(std::shared_ptr<UML::Classification::Property> oldOwnedAttribute)
{
	UML::StructuredClassifiers::StructuredClassifier::removeOwnedAttribute(oldOwnedAttribute);
}

void UML::StructuredClassifiers::Class::clearOwnedAttributeRedefined(void)
{
	UML::StructuredClassifiers::StructuredClassifier::clearOwnedAttribute();
}

const std::vector<std::shared_ptr<UML::Classification::Operation>> & UML::StructuredClassifiers::Class::getOwnedOperation(void) const
{
	return _ownedOperation;
}

void UML::StructuredClassifiers::Class::addOwnedOperation(std::shared_ptr<UML::Classification::Operation> newOwnedOperation)
{
	for (std::vector<std::shared_ptr<UML::Classification::Operation>>::iterator i = _ownedOperation.begin();
	  i != _ownedOperation.end();
	  i++)
		if (*i == newOwnedOperation)
			return;

	_ownedOperation.push_back(newOwnedOperation);

	addFeature(newOwnedOperation);
	addOwnedMember(newOwnedOperation);
	// Attribute OwnedOperation subsets the unnavigable association redefinableElement
}

void UML::StructuredClassifiers::Class::removeOwnedOperation(std::shared_ptr<UML::Classification::Operation> oldOwnedOperation)
{
	removeFeature(oldOwnedOperation);
	removeOwnedMember(oldOwnedOperation);
	// Attribute OwnedOperation subsets the unnavigable association redefinableElement

	for (std::vector<std::shared_ptr<UML::Classification::Operation>>::iterator i = _ownedOperation.begin();
	  i != _ownedOperation.end();
	  i++)
		if (*i == oldOwnedOperation)
		{
			_ownedOperation.erase(i);
			return;
		}
}

void UML::StructuredClassifiers::Class::clearOwnedOperation(void)
{
	for (std::vector<std::shared_ptr<UML::Classification::Operation>>::iterator i = _ownedOperation.begin();
	  i != _ownedOperation.end();
	  i++)
	{
		removeFeature(*i);
		removeOwnedMember(*i);
		// Attribute OwnedOperation subsets the unnavigable association redefinableElement
	}

	_ownedOperation.clear();
}

const std::vector<std::shared_ptr<UML::SimpleClassifiers::Reception>> & UML::StructuredClassifiers::Class::getOwnedReception(void) const
{
	return _ownedReception;
}

void UML::StructuredClassifiers::Class::addOwnedReception(std::shared_ptr<UML::SimpleClassifiers::Reception> newOwnedReception)
{
	for (std::vector<std::shared_ptr<UML::SimpleClassifiers::Reception>>::iterator i = _ownedReception.begin();
	  i != _ownedReception.end();
	  i++)
		if (*i == newOwnedReception)
			return;

	_ownedReception.push_back(newOwnedReception);

	addFeature(newOwnedReception);
	addOwnedMember(newOwnedReception);
}

void UML::StructuredClassifiers::Class::removeOwnedReception(std::shared_ptr<UML::SimpleClassifiers::Reception> oldOwnedReception)
{
	removeFeature(oldOwnedReception);
	removeOwnedMember(oldOwnedReception);

	for (std::vector<std::shared_ptr<UML::SimpleClassifiers::Reception>>::iterator i = _ownedReception.begin();
	  i != _ownedReception.end();
	  i++)
		if (*i == oldOwnedReception)
		{
			_ownedReception.erase(i);
			return;
		}
}

void UML::StructuredClassifiers::Class::clearOwnedReception(void)
{
	for (std::vector<std::shared_ptr<UML::SimpleClassifiers::Reception>>::iterator i = _ownedReception.begin();
	  i != _ownedReception.end();
	  i++)
	{
		removeFeature(*i);
		removeOwnedMember(*i);
	}

	_ownedReception.clear();
}

const std::vector<std::shared_ptr<UML::StructuredClassifiers::Class>> & UML::StructuredClassifiers::Class::getSuperClass(void) const
{
	std::vector<std::shared_ptr<UML::StructuredClassifiers::Class>>::size_type maxI(getGeneral().size());
	_superClass.resize(maxI);
	auto & tempAntecedent(getGeneral());

	for (std::vector<std::shared_ptr<UML::StructuredClassifiers::Class>>::size_type i = 0; i < maxI; i++)
		if (auto t = std::dynamic_pointer_cast<UML::StructuredClassifiers::Class>(tempAntecedent[i]))
			_superClass[i] = t;

	return _superClass;
}

void UML::StructuredClassifiers::Class::addSuperClass(std::shared_ptr<UML::StructuredClassifiers::Class> newSuperClass)
{
	addGeneral(newSuperClass);
}

void UML::StructuredClassifiers::Class::removeSuperClass(std::shared_ptr<UML::StructuredClassifiers::Class> oldSuperClass)
{
	removeGeneral(oldSuperClass);
}

void UML::StructuredClassifiers::Class::clearSuperClass(void)
{
	clearGeneral();
}

std::vector<std::shared_ptr<UML::Packages::Extension>> UML::StructuredClassifiers::Class::extension(void)
{
	//
	// Behavior:
	//	result = (Extension.allInstances()->select(ext | 
	//	    let endTypes : Sequence(Classifier) = ext.memberEnd->collect(type.oclAsType(Classifier)) in
	//	    endTypes->includes(self) or endTypes.allParents()->includes(self) ))
	//
	return std::vector<std::shared_ptr<UML::Packages::Extension>>();
}

std::vector<std::shared_ptr<UML::StructuredClassifiers::Class>> UML::StructuredClassifiers::Class::superClass(void)
{
	//
	// Behavior:
	//	result = (self.general()->select(oclIsKindOf(Class))->collect(oclAsType(Class))->asSet())
	//
	return std::vector<std::shared_ptr<UML::StructuredClassifiers::Class>>();
}
