///
/// @header UML::CommonStructure::TemplateableElement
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
/// @class TemplateableElement
///
/// @description
///
/// A TemplateableElement is an Element that can optionally be defined as a template and bound to other templates.
///

#include <TemplateableElement.h>

#include <TemplateSignature.h>
#include <TemplateBinding.h>
#include <ParameterableElement.h>

UML::CommonStructure::TemplateableElement::TemplateableElement(void)
{
}

std::shared_ptr<UML::CommonStructure::TemplateSignature> UML::CommonStructure::TemplateableElement::getOwnedTemplateSignature(void) const
{
	return _ownedTemplateSignature;
}

void UML::CommonStructure::TemplateableElement::setOwnedTemplateSignature(std::shared_ptr<UML::CommonStructure::TemplateSignature> newOwnedTemplateSignature)
{
	_ownedTemplateSignature	= newOwnedTemplateSignature;

	addOwnedElement(newOwnedTemplateSignature);
}

void UML::CommonStructure::TemplateableElement::clearOwnedTemplateSignature(void)
{
	removeOwnedElement(_ownedTemplateSignature);

	_ownedTemplateSignature.reset();
}

const std::vector<std::shared_ptr<UML::CommonStructure::TemplateBinding>> & UML::CommonStructure::TemplateableElement::getTemplateBinding(void) const
{
	return _templateBinding;
}

void UML::CommonStructure::TemplateableElement::addTemplateBinding(std::shared_ptr<UML::CommonStructure::TemplateBinding> newTemplateBinding)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::TemplateBinding>>::iterator i = _templateBinding.begin();
	  i != _templateBinding.end();
	  i++)
		if (*i == newTemplateBinding)
			return;

	_templateBinding.push_back(newTemplateBinding);

	addOwnedElement(newTemplateBinding);
	// Attribute TemplateBinding subsets the unnavigable association directedRelationship
}

void UML::CommonStructure::TemplateableElement::removeTemplateBinding(std::shared_ptr<UML::CommonStructure::TemplateBinding> oldTemplateBinding)
{
	removeOwnedElement(oldTemplateBinding);
	// Attribute TemplateBinding subsets the unnavigable association directedRelationship

	for (std::vector<std::shared_ptr<UML::CommonStructure::TemplateBinding>>::iterator i = _templateBinding.begin();
	  i != _templateBinding.end();
	  i++)
		if (*i == oldTemplateBinding)
		{
			_templateBinding.erase(i);
			return;
		}
}

void UML::CommonStructure::TemplateableElement::clearTemplateBinding(void)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::TemplateBinding>>::iterator i = _templateBinding.begin();
	  i != _templateBinding.end();
	  i++)
	{
		removeOwnedElement(*i);
		// Attribute TemplateBinding subsets the unnavigable association directedRelationship
	}

	_templateBinding.clear();
}

bool UML::CommonStructure::TemplateableElement::isTemplate(void)
{
	//
	// Behavior:
	//	result = (ownedTemplateSignature <> null)
	//
	return 0;
}

std::vector<std::shared_ptr<UML::CommonStructure::ParameterableElement>> UML::CommonStructure::TemplateableElement::parameterableElements(void)
{
	//
	// Behavior:
	//	result = (self.allOwnedElements()->select(oclIsKindOf(ParameterableElement)).oclAsType(ParameterableElement)->asSet())
	//
	return std::vector<std::shared_ptr<UML::CommonStructure::ParameterableElement>>();
}
