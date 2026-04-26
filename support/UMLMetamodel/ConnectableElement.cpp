///
/// @header UML::StructuredClassifiers::ConnectableElement
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class ConnectableElement
///
/// @description
///
/// ConnectableElement is an abstract metaclass representing a set of instances that play roles of a StructuredClassifier. ConnectableElements may be joined by attached Connectors and specify configurations of linked instances to be created within an instance of the containing StructuredClassifier.
///

#include <ConnectableElement.h>

#include <ConnectorEnd.h>
#include <ConnectableElementTemplateParameter.h>

UML::StructuredClassifiers::ConnectableElement::ConnectableElement(void)
{
}

const std::vector<std::shared_ptr<UML::StructuredClassifiers::ConnectorEnd>> & UML::StructuredClassifiers::ConnectableElement::getEnd(void) const
{
	return _end;
}

void UML::StructuredClassifiers::ConnectableElement::addEnd(std::shared_ptr<UML::StructuredClassifiers::ConnectorEnd> newEnd)
{
	for (std::vector<std::shared_ptr<UML::StructuredClassifiers::ConnectorEnd>>::iterator i = _end.begin();
	  i != _end.end();
	  i++)
		if (*i == newEnd)
			return;

	_end.push_back(newEnd);
}

void UML::StructuredClassifiers::ConnectableElement::removeEnd(std::shared_ptr<UML::StructuredClassifiers::ConnectorEnd> oldEnd)
{
	for (std::vector<std::shared_ptr<UML::StructuredClassifiers::ConnectorEnd>>::iterator i = _end.begin();
	  i != _end.end();
	  i++)
		if (*i == oldEnd)
		{
			_end.erase(i);
			return;
		}
}

void UML::StructuredClassifiers::ConnectableElement::clearEnd(void)
{
	_end.clear();
}

std::shared_ptr<UML::StructuredClassifiers::ConnectableElementTemplateParameter> UML::StructuredClassifiers::ConnectableElement::getTemplateParameterRedefined(void) const
{
	return std::dynamic_pointer_cast<UML::StructuredClassifiers::ConnectableElementTemplateParameter>(getTemplateParameter());
}

void UML::StructuredClassifiers::ConnectableElement::setTemplateParameterRedefined(std::shared_ptr<UML::StructuredClassifiers::ConnectableElementTemplateParameter> newTemplateParameter)
{
	UML::CommonStructure::ParameterableElement::setTemplateParameter(newTemplateParameter);
}

void UML::StructuredClassifiers::ConnectableElement::clearTemplateParameterRedefined(void)
{
	UML::CommonStructure::ParameterableElement::clearTemplateParameter();
}

std::vector<std::shared_ptr<UML::StructuredClassifiers::ConnectorEnd>> UML::StructuredClassifiers::ConnectableElement::end(void)
{
	//
	// Behavior:
	//	result = (ConnectorEnd.allInstances()->select(role = self))
	//
	return std::vector<std::shared_ptr<UML::StructuredClassifiers::ConnectorEnd>>();
}
