///
/// @header UML::CommonStructure::TemplateParameter
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class TemplateParameter
///
/// @description
///
/// A TemplateParameter exposes a ParameterableElement as a formal parameter of a template.
///
/// Rule:  must_be_compatible
/// Description:
///	The default must be compatible with the formal TemplateParameter.
/// Body:
///	default <> null implies default.isCompatibleWith(parameteredElement)
///

#include <TemplateParameter.h>

#include <ParameterableElement.h>
#include <TemplateSignature.h>

UML::CommonStructure::TemplateParameter::TemplateParameter(void)
{
}

std::shared_ptr<UML::CommonStructure::ParameterableElement> UML::CommonStructure::TemplateParameter::getDefaultKW(void) const
{
	return _defaultKW;
}

void UML::CommonStructure::TemplateParameter::setDefaultKW(std::shared_ptr<UML::CommonStructure::ParameterableElement> newDefaultKW)
{
	_defaultKW	= newDefaultKW;
}

void UML::CommonStructure::TemplateParameter::clearDefaultKW(void)
{
	_defaultKW.reset();
}

std::shared_ptr<UML::CommonStructure::ParameterableElement> UML::CommonStructure::TemplateParameter::getOwnedDefault(void) const
{
	return _ownedDefault;
}

void UML::CommonStructure::TemplateParameter::setOwnedDefault(std::shared_ptr<UML::CommonStructure::ParameterableElement> newOwnedDefault)
{
	_ownedDefault	= newOwnedDefault;

	addOwnedElement(newOwnedDefault);
	setDefaultKW(newOwnedDefault);
}

void UML::CommonStructure::TemplateParameter::clearOwnedDefault(void)
{
	removeOwnedElement(_ownedDefault);
	clearDefaultKW();

	_ownedDefault.reset();
}

std::shared_ptr<UML::CommonStructure::ParameterableElement> UML::CommonStructure::TemplateParameter::getOwnedParameteredElement(void) const
{
	return _ownedParameteredElement;
}

void UML::CommonStructure::TemplateParameter::setOwnedParameteredElement(std::shared_ptr<UML::CommonStructure::ParameterableElement> newOwnedParameteredElement)
{
	_ownedParameteredElement	= newOwnedParameteredElement;

	addOwnedElement(newOwnedParameteredElement);
	setParameteredElement(newOwnedParameteredElement);
}

void UML::CommonStructure::TemplateParameter::clearOwnedParameteredElement(void)
{
	removeOwnedElement(_ownedParameteredElement);
	clearParameteredElement();

	_ownedParameteredElement.reset();
}

std::shared_ptr<UML::CommonStructure::ParameterableElement> UML::CommonStructure::TemplateParameter::getParameteredElement(void) const
{
	return _parameteredElement;
}

void UML::CommonStructure::TemplateParameter::setParameteredElement(std::shared_ptr<UML::CommonStructure::ParameterableElement> newParameteredElement)
{
	_parameteredElement	= newParameteredElement;
}

void UML::CommonStructure::TemplateParameter::clearParameteredElement(void)
{
	_parameteredElement.reset();
}

std::shared_ptr<UML::CommonStructure::TemplateSignature> UML::CommonStructure::TemplateParameter::getSignature(void) const
{
	return _signature;
}

void UML::CommonStructure::TemplateParameter::setSignature(std::shared_ptr<UML::CommonStructure::TemplateSignature> newSignature)
{
	_signature	= newSignature;

	setOwner(newSignature);
	// Attribute Signature subsets the unnavigable association templateSignature
}

void UML::CommonStructure::TemplateParameter::clearSignature(void)
{
	// Attribute Signature subsets the unnavigable association templateSignature

	_signature.reset();
}
