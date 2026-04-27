///
/// @header UML::CommonStructure::ParameterableElement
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
/// @class ParameterableElement
///
/// @description
///
/// A ParameterableElement is an Element that can be exposed as a formal TemplateParameter for a template, or specified as an actual parameter in a binding of a template.
///

#include <ParameterableElement.h>

#include <TemplateParameter.h>
#include <ParameterableElement.h>

UML::CommonStructure::ParameterableElement::ParameterableElement(void)
{
}

std::shared_ptr<UML::CommonStructure::TemplateParameter> UML::CommonStructure::ParameterableElement::getOwningTemplateParameter(void) const
{
	return _owningTemplateParameter;
}

void UML::CommonStructure::ParameterableElement::setOwningTemplateParameter(std::shared_ptr<UML::CommonStructure::TemplateParameter> newOwningTemplateParameter)
{
	_owningTemplateParameter	= newOwningTemplateParameter;

	setOwner(newOwningTemplateParameter);
	setTemplateParameter(newOwningTemplateParameter);
}

void UML::CommonStructure::ParameterableElement::clearOwningTemplateParameter(void)
{
	clearTemplateParameter();

	_owningTemplateParameter.reset();
}

std::shared_ptr<UML::CommonStructure::TemplateParameter> UML::CommonStructure::ParameterableElement::getTemplateParameter(void) const
{
	return _templateParameter;
}

void UML::CommonStructure::ParameterableElement::setTemplateParameter(std::shared_ptr<UML::CommonStructure::TemplateParameter> newTemplateParameter)
{
	_templateParameter	= newTemplateParameter;
}

void UML::CommonStructure::ParameterableElement::clearTemplateParameter(void)
{
	_templateParameter.reset();
}

bool UML::CommonStructure::ParameterableElement::isCompatibleWith(const std::shared_ptr<UML::CommonStructure::ParameterableElement> & p)
{
	//
	// Behavior:
	//	result = (self.oclIsKindOf(p.oclType()))
	//
	return 0;
}

bool UML::CommonStructure::ParameterableElement::isTemplateParameter(void)
{
	//
	// Behavior:
	//	result = (templateParameter->notEmpty())
	//
	return 0;
}
