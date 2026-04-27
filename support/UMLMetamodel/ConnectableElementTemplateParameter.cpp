///
/// @header UML::StructuredClassifiers::ConnectableElementTemplateParameter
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
