///
/// @header UML::Classification::InstanceValue
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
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
