///
/// @header UML::SimpleClassifiers::DataType
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class DataType
///
/// @description
///
/// A DataType is a type whose instances are identified only by their value.
///

#include <DataType.h>

#include <Property.h>
#include <Operation.h>

UML::SimpleClassifiers::DataType::DataType(void)
{
}

const std::vector<std::shared_ptr<UML::Classification::Property>> & UML::SimpleClassifiers::DataType::getOwnedAttribute(void) const
{
	return _ownedAttribute;
}

void UML::SimpleClassifiers::DataType::addOwnedAttribute(std::shared_ptr<UML::Classification::Property> newOwnedAttribute)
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

void UML::SimpleClassifiers::DataType::removeOwnedAttribute(std::shared_ptr<UML::Classification::Property> oldOwnedAttribute)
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

void UML::SimpleClassifiers::DataType::clearOwnedAttribute(void)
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

const std::vector<std::shared_ptr<UML::Classification::Operation>> & UML::SimpleClassifiers::DataType::getOwnedOperation(void) const
{
	return _ownedOperation;
}

void UML::SimpleClassifiers::DataType::addOwnedOperation(std::shared_ptr<UML::Classification::Operation> newOwnedOperation)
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

void UML::SimpleClassifiers::DataType::removeOwnedOperation(std::shared_ptr<UML::Classification::Operation> oldOwnedOperation)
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

void UML::SimpleClassifiers::DataType::clearOwnedOperation(void)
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
