///
/// @header UML::CommonStructure::TemplateBinding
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
/// @class TemplateBinding
///
/// @description
///
/// A TemplateBinding is a DirectedRelationship between a TemplateableElement and a template. A TemplateBinding specifies the TemplateParameterSubstitutions of actual parameters for the formal parameters of the template.
///
/// Rule:  parameter_substitution_formal
/// Description:
///	Each parameterSubstitution must refer to a formal TemplateParameter of the target TemplateSignature.
/// Body:
///	parameterSubstitution->forAll(b | signature.parameter->includes(b.formal))
///
/// Rule:  one_parameter_substitution
/// Description:
///	A TemplateBiinding contains at most one TemplateParameterSubstitution for each formal TemplateParameter of the target TemplateSignature.
/// Body:
///	signature.parameter->forAll(p | parameterSubstitution->select(b | b.formal = p)->size() <= 1)
///

#include <TemplateBinding.h>

#include <TemplateableElement.h>
#include <TemplateParameterSubstitution.h>
#include <TemplateSignature.h>

UML::CommonStructure::TemplateBinding::TemplateBinding(void)
{
}

std::shared_ptr<UML::CommonStructure::TemplateableElement> UML::CommonStructure::TemplateBinding::getBoundElement(void) const
{
	return _boundElement;
}

void UML::CommonStructure::TemplateBinding::setBoundElement(std::shared_ptr<UML::CommonStructure::TemplateableElement> newBoundElement)
{
	_boundElement	= newBoundElement;

	addSource(newBoundElement);
	setOwner(newBoundElement);
}

void UML::CommonStructure::TemplateBinding::clearBoundElement(void)
{
	removeSource(_boundElement);

	_boundElement.reset();
}

const std::vector<std::shared_ptr<UML::CommonStructure::TemplateParameterSubstitution>> & UML::CommonStructure::TemplateBinding::getParameterSubstitution(void) const
{
	return _parameterSubstitution;
}

void UML::CommonStructure::TemplateBinding::addParameterSubstitution(std::shared_ptr<UML::CommonStructure::TemplateParameterSubstitution> newParameterSubstitution)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::TemplateParameterSubstitution>>::iterator i = _parameterSubstitution.begin();
	  i != _parameterSubstitution.end();
	  i++)
		if (*i == newParameterSubstitution)
			return;

	_parameterSubstitution.push_back(newParameterSubstitution);

	addOwnedElement(newParameterSubstitution);
}

void UML::CommonStructure::TemplateBinding::removeParameterSubstitution(std::shared_ptr<UML::CommonStructure::TemplateParameterSubstitution> oldParameterSubstitution)
{
	removeOwnedElement(oldParameterSubstitution);

	for (std::vector<std::shared_ptr<UML::CommonStructure::TemplateParameterSubstitution>>::iterator i = _parameterSubstitution.begin();
	  i != _parameterSubstitution.end();
	  i++)
		if (*i == oldParameterSubstitution)
		{
			_parameterSubstitution.erase(i);
			return;
		}
}

void UML::CommonStructure::TemplateBinding::clearParameterSubstitution(void)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::TemplateParameterSubstitution>>::iterator i = _parameterSubstitution.begin();
	  i != _parameterSubstitution.end();
	  i++)
	{
		removeOwnedElement(*i);
	}

	_parameterSubstitution.clear();
}

std::shared_ptr<UML::CommonStructure::TemplateSignature> UML::CommonStructure::TemplateBinding::getSignature(void) const
{
	return _signature;
}

void UML::CommonStructure::TemplateBinding::setSignature(std::shared_ptr<UML::CommonStructure::TemplateSignature> newSignature)
{
	_signature	= newSignature;

	addTarget(newSignature);
}

void UML::CommonStructure::TemplateBinding::clearSignature(void)
{
	removeTarget(_signature);

	_signature.reset();
}
