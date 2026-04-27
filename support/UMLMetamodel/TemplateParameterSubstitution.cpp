///
/// @header UML::CommonStructure::TemplateParameterSubstitution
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
/// @class TemplateParameterSubstitution
///
/// @description
///
/// A TemplateParameterSubstitution relates the actual parameter to a formal TemplateParameter as part of a template binding.
///
/// Rule:  must_be_compatible
/// Description:
///	The actual ParameterableElement must be compatible with the formal TemplateParameter, e.g., the actual ParameterableElement for a Class TemplateParameter must be a Class.
/// Body:
///	actual->forAll(a | a.isCompatibleWith(formal.parameteredElement))
///

#include <TemplateParameterSubstitution.h>

#include <ParameterableElement.h>
#include <TemplateParameter.h>
#include <TemplateBinding.h>

UML::CommonStructure::TemplateParameterSubstitution::TemplateParameterSubstitution(void)
{
}

std::shared_ptr<UML::CommonStructure::ParameterableElement> UML::CommonStructure::TemplateParameterSubstitution::getActual(void) const
{
	return _actual;
}

void UML::CommonStructure::TemplateParameterSubstitution::setActual(std::shared_ptr<UML::CommonStructure::ParameterableElement> newActual)
{
	_actual	= newActual;
}

void UML::CommonStructure::TemplateParameterSubstitution::clearActual(void)
{
	_actual.reset();
}

std::shared_ptr<UML::CommonStructure::TemplateParameter> UML::CommonStructure::TemplateParameterSubstitution::getFormal(void) const
{
	return _formal;
}

void UML::CommonStructure::TemplateParameterSubstitution::setFormal(std::shared_ptr<UML::CommonStructure::TemplateParameter> newFormal)
{
	_formal	= newFormal;
}

void UML::CommonStructure::TemplateParameterSubstitution::clearFormal(void)
{
	_formal.reset();
}

std::shared_ptr<UML::CommonStructure::ParameterableElement> UML::CommonStructure::TemplateParameterSubstitution::getOwnedActual(void) const
{
	return _ownedActual;
}

void UML::CommonStructure::TemplateParameterSubstitution::setOwnedActual(std::shared_ptr<UML::CommonStructure::ParameterableElement> newOwnedActual)
{
	_ownedActual	= newOwnedActual;

	addOwnedElement(newOwnedActual);
	setActual(newOwnedActual);
}

void UML::CommonStructure::TemplateParameterSubstitution::clearOwnedActual(void)
{
	removeOwnedElement(_ownedActual);
	clearActual();

	_ownedActual.reset();
}

std::shared_ptr<UML::CommonStructure::TemplateBinding> UML::CommonStructure::TemplateParameterSubstitution::getTemplateBinding(void) const
{
	return _templateBinding;
}

void UML::CommonStructure::TemplateParameterSubstitution::setTemplateBinding(std::shared_ptr<UML::CommonStructure::TemplateBinding> newTemplateBinding)
{
	_templateBinding	= newTemplateBinding;

	setOwner(newTemplateBinding);
}

void UML::CommonStructure::TemplateParameterSubstitution::clearTemplateBinding(void)
{

	_templateBinding.reset();
}
