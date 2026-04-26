///
/// @header UML::CommonStructure::TemplateSignature
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class TemplateSignature
///
/// @description
///
/// A Template Signature bundles the set of formal TemplateParameters for a template.
///
/// Rule:  own_elements
/// Description:
///	Parameters must own the ParameterableElements they parameter or those ParameterableElements must be owned by the TemplateableElement being templated.
/// Body:
///	template.ownedElement->includesAll(parameter.parameteredElement->asSet() - parameter.ownedParameteredElement->asSet())
///
/// Rule:  unique_parameters
/// Description:
///	The names of the parameters of a TemplateSignature are unique.
/// Body:
///	parameter->forAll( p1, p2 | (p1 <> p2 and p1.parameteredElement.oclIsKindOf(NamedElement) and p2.parameteredElement.oclIsKindOf(NamedElement) ) implies
///	   p1.parameteredElement.oclAsType(NamedElement).name <> p2.parameteredElement.oclAsType(NamedElement).name)
///

#include <TemplateSignature.h>

#include <TemplateParameter.h>
#include <TemplateableElement.h>

UML::CommonStructure::TemplateSignature::TemplateSignature(void)
{
}

const std::vector<std::shared_ptr<UML::CommonStructure::TemplateParameter>> & UML::CommonStructure::TemplateSignature::getOwnedParameter(void) const
{
	return _ownedParameter;
}

void UML::CommonStructure::TemplateSignature::addOwnedParameter(std::shared_ptr<UML::CommonStructure::TemplateParameter> newOwnedParameter)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::TemplateParameter>>::iterator i = _ownedParameter.begin();
	  i != _ownedParameter.end();
	  i++)
		if (*i == newOwnedParameter)
			return;

	_ownedParameter.push_back(newOwnedParameter);

	addOwnedElement(newOwnedParameter);
	addParameter(newOwnedParameter);
}

void UML::CommonStructure::TemplateSignature::removeOwnedParameter(std::shared_ptr<UML::CommonStructure::TemplateParameter> oldOwnedParameter)
{
	removeOwnedElement(oldOwnedParameter);
	removeParameter(oldOwnedParameter);

	for (std::vector<std::shared_ptr<UML::CommonStructure::TemplateParameter>>::iterator i = _ownedParameter.begin();
	  i != _ownedParameter.end();
	  i++)
		if (*i == oldOwnedParameter)
		{
			_ownedParameter.erase(i);
			return;
		}
}

void UML::CommonStructure::TemplateSignature::clearOwnedParameter(void)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::TemplateParameter>>::iterator i = _ownedParameter.begin();
	  i != _ownedParameter.end();
	  i++)
	{
		removeOwnedElement(*i);
		removeParameter(*i);
	}

	_ownedParameter.clear();
}

const std::vector<std::shared_ptr<UML::CommonStructure::TemplateParameter>> & UML::CommonStructure::TemplateSignature::getParameter(void) const
{
	return _parameter;
}

void UML::CommonStructure::TemplateSignature::addParameter(std::shared_ptr<UML::CommonStructure::TemplateParameter> newParameter)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::TemplateParameter>>::iterator i = _parameter.begin();
	  i != _parameter.end();
	  i++)
		if (*i == newParameter)
			return;

	_parameter.push_back(newParameter);
}

void UML::CommonStructure::TemplateSignature::removeParameter(std::shared_ptr<UML::CommonStructure::TemplateParameter> oldParameter)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::TemplateParameter>>::iterator i = _parameter.begin();
	  i != _parameter.end();
	  i++)
		if (*i == oldParameter)
		{
			_parameter.erase(i);
			return;
		}
}

void UML::CommonStructure::TemplateSignature::clearParameter(void)
{
	_parameter.clear();
}

std::shared_ptr<UML::CommonStructure::TemplateableElement> UML::CommonStructure::TemplateSignature::getTemplateKW(void) const
{
	return _templateKW;
}

void UML::CommonStructure::TemplateSignature::setTemplateKW(std::shared_ptr<UML::CommonStructure::TemplateableElement> newTemplateKW)
{
	_templateKW	= newTemplateKW;

	setOwner(newTemplateKW);
}

void UML::CommonStructure::TemplateSignature::clearTemplateKW(void)
{

	_templateKW.reset();
}
