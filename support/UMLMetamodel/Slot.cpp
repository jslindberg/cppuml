///
/// @header UML::Classification::Slot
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
/// @class Slot
///
/// @description
///
/// A Slot designates that an entity modeled by an InstanceSpecification has a value or values for a specific StructuralFeature.
///

#include <Slot.h>

#include <StructuralFeature.h>
#include <InstanceSpecification.h>
#include <ValueSpecification.h>

UML::Classification::Slot::Slot(void)
{
}

std::shared_ptr<UML::Classification::StructuralFeature> UML::Classification::Slot::getDefiningFeature(void) const
{
	return _definingFeature;
}

void UML::Classification::Slot::setDefiningFeature(std::shared_ptr<UML::Classification::StructuralFeature> newDefiningFeature)
{
	_definingFeature	= newDefiningFeature;
}

void UML::Classification::Slot::clearDefiningFeature(void)
{
	_definingFeature.reset();
}

std::shared_ptr<UML::Classification::InstanceSpecification> UML::Classification::Slot::getOwningInstance(void) const
{
	return _owningInstance;
}

void UML::Classification::Slot::setOwningInstance(std::shared_ptr<UML::Classification::InstanceSpecification> newOwningInstance)
{
	_owningInstance	= newOwningInstance;

	setOwner(newOwningInstance);
}

void UML::Classification::Slot::clearOwningInstance(void)
{

	_owningInstance.reset();
}

const std::vector<std::shared_ptr<UML::Values::ValueSpecification>> & UML::Classification::Slot::getValue(void) const
{
	return _value;
}

void UML::Classification::Slot::addValue(std::shared_ptr<UML::Values::ValueSpecification> newValue)
{
	for (std::vector<std::shared_ptr<UML::Values::ValueSpecification>>::iterator i = _value.begin();
	  i != _value.end();
	  i++)
		if (*i == newValue)
			return;

	_value.push_back(newValue);

	addOwnedElement(newValue);
}

void UML::Classification::Slot::removeValue(std::shared_ptr<UML::Values::ValueSpecification> oldValue)
{
	removeOwnedElement(oldValue);

	for (std::vector<std::shared_ptr<UML::Values::ValueSpecification>>::iterator i = _value.begin();
	  i != _value.end();
	  i++)
		if (*i == oldValue)
		{
			_value.erase(i);
			return;
		}
}

void UML::Classification::Slot::clearValue(void)
{
	for (std::vector<std::shared_ptr<UML::Values::ValueSpecification>>::iterator i = _value.begin();
	  i != _value.end();
	  i++)
	{
		removeOwnedElement(*i);
	}

	_value.clear();
}
