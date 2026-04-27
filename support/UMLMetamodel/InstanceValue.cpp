///
/// @header UML::Classification::InstanceValue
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
/// @class InstanceValue
///
/// @description
///
/// An InstanceValue is a ValueSpecification that identifies an instance.
///

#include <InstanceValue.h>

#include <InstanceSpecification.h>

UML::Classification::InstanceValue::InstanceValue(void)
{
}

std::shared_ptr<UML::Classification::InstanceSpecification> UML::Classification::InstanceValue::getInstance(void) const
{
	return _instance;
}

void UML::Classification::InstanceValue::setInstance(std::shared_ptr<UML::Classification::InstanceSpecification> newInstance)
{
	_instance	= newInstance;
}

void UML::Classification::InstanceValue::clearInstance(void)
{
	_instance.reset();
}
