///
/// @header UML::StructuredClassifiers::ConnectableElement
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
