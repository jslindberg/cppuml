///
/// @header UML::StructuredClassifiers::ConnectableElementTemplateParameter
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class ConnectableElementTemplateParameter
///
/// @description
///
/// A ConnectableElementTemplateParameter exposes a ConnectableElement as a formal parameter for a template.
///

#include <ConnectableElementTemplateParameter.h>

#include <ConnectableElement.h>

UML::StructuredClassifiers::ConnectableElementTemplateParameter::ConnectableElementTemplateParameter(void)
{
}

std::shared_ptr<UML::StructuredClassifiers::ConnectableElement> UML::StructuredClassifiers::ConnectableElementTemplateParameter::getParameteredElementRedefined(void) const
{
	return std::dynamic_pointer_cast<UML::StructuredClassifiers::ConnectableElement>(getParameteredElement());
}

void UML::StructuredClassifiers::ConnectableElementTemplateParameter::setParameteredElementRedefined(std::shared_ptr<UML::StructuredClassifiers::ConnectableElement> newParameteredElement)
{
	UML::CommonStructure::TemplateParameter::setParameteredElement(newParameteredElement);
}

void UML::StructuredClassifiers::ConnectableElementTemplateParameter::clearParameteredElementRedefined(void)
{
	UML::CommonStructure::TemplateParameter::clearParameteredElement();
}
