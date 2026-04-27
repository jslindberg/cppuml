///
/// @header UML::InformationFlows::InformationFlow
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
/// @class InformationFlow
///
/// @description
///
/// InformationFlows describe circulation of information through a system in a general manner. They do not specify the nature of the information, mechanisms by which it is conveyed, sequences of exchange or any control conditions. During more detailed modeling, representation and realization links may be added to specify which model elements implement an InformationFlow and to show how information is conveyed.  InformationFlows require some kind of “information channel” for unidirectional transmission of information items from sources to targets.  They specify the information channel’s realizations, if any, and identify the information that flows along them.  Information moving along the information channel may be represented by abstract InformationItems and by concrete Classifiers.
///
/// Rule:  must_conform
/// Description:
///	The sources and targets of the information flow must conform to the sources and targets or conversely the targets and sources of the realization relationships.
/// Body:
///	<empty>
///
/// Rule:  sources_and_targets_kind
/// Description:
///	The sources and targets of the information flow can only be one of the following kind: Actor, Node, UseCase, Artifact, Class, Component, Port, Property, Interface, Package, ActivityNode, ActivityPartition,
/// Behavior and InstanceSpecification except when its classifier is a relationship (i.e. it represents a link).
/// Body:
///	(self.informationSource->forAll( sis |
///	  oclIsKindOf(Actor) or oclIsKindOf(Node) or oclIsKindOf(UseCase) or oclIsKindOf(Artifact) or 
///	  oclIsKindOf(Class) or oclIsKindOf(Component) or oclIsKindOf(Port) or oclIsKindOf(Property) or 
///	  oclIsKindOf(Interface) or oclIsKindOf(Package) or oclIsKindOf(ActivityNode) or oclIsKindOf(ActivityPartition) or 
///	  (oclIsKindOf(InstanceSpecification) and not sis.oclAsType(InstanceSpecification).classifier->exists(oclIsKindOf(Relationship))))) 
///	and
///	(self.informationTarget->forAll( sit | 
///	  oclIsKindOf(Actor) or oclIsKindOf(Node) or oclIsKindOf(UseCase) or oclIsKindOf(Artifact) or 
///	  oclIsKindOf(Class) or oclIsKindOf(Component) or oclIsKindOf(Port) or oclIsKindOf(Property) or 
///	  oclIsKindOf(Interface) or oclIsKindOf(Package) or oclIsKindOf(ActivityNode) or oclIsKindOf(ActivityPartition) or 
///	(oclIsKindOf(InstanceSpecification) and not sit.oclAsType(InstanceSpecification).classifier->exists(oclIsKindOf(Relationship)))))
///
/// Rule:  convey_classifiers
/// Description:
///	An information flow can only convey classifiers that are allowed to represent an information item.
/// Body:
///	self.conveyed->forAll(oclIsKindOf(Class) or oclIsKindOf(Interface)
///	  or oclIsKindOf(InformationItem) or oclIsKindOf(Signal) or oclIsKindOf(Component))
///

#include <InformationFlow.h>

#include <Classifier.h>
#include <NamedElement.h>
#include <Relationship.h>
#include <ActivityEdge.h>
#include <Connector.h>
#include <Message.h>

UML::InformationFlows::InformationFlow::InformationFlow(void)
{
}

const std::vector<std::shared_ptr<UML::Classification::Classifier>> & UML::InformationFlows::InformationFlow::getConveyed(void) const
{
	return _conveyed;
}

void UML::InformationFlows::InformationFlow::addConveyed(std::shared_ptr<UML::Classification::Classifier> newConveyed)
{
	for (std::vector<std::shared_ptr<UML::Classification::Classifier>>::iterator i = _conveyed.begin();
	  i != _conveyed.end();
	  i++)
		if (*i == newConveyed)
			return;

	_conveyed.push_back(newConveyed);
}

void UML::InformationFlows::InformationFlow::removeConveyed(std::shared_ptr<UML::Classification::Classifier> oldConveyed)
{
	for (std::vector<std::shared_ptr<UML::Classification::Classifier>>::iterator i = _conveyed.begin();
	  i != _conveyed.end();
	  i++)
		if (*i == oldConveyed)
		{
			_conveyed.erase(i);
			return;
		}
}

void UML::InformationFlows::InformationFlow::clearConveyed(void)
{
	_conveyed.clear();
}

const std::vector<std::shared_ptr<UML::CommonStructure::NamedElement>> & UML::InformationFlows::InformationFlow::getInformationSource(void) const
{
	return _informationSource;
}

void UML::InformationFlows::InformationFlow::addInformationSource(std::shared_ptr<UML::CommonStructure::NamedElement> newInformationSource)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::NamedElement>>::iterator i = _informationSource.begin();
	  i != _informationSource.end();
	  i++)
		if (*i == newInformationSource)
			return;

	_informationSource.push_back(newInformationSource);

	addSource(newInformationSource);
}

void UML::InformationFlows::InformationFlow::removeInformationSource(std::shared_ptr<UML::CommonStructure::NamedElement> oldInformationSource)
{
	removeSource(oldInformationSource);

	for (std::vector<std::shared_ptr<UML::CommonStructure::NamedElement>>::iterator i = _informationSource.begin();
	  i != _informationSource.end();
	  i++)
		if (*i == oldInformationSource)
		{
			_informationSource.erase(i);
			return;
		}
}

void UML::InformationFlows::InformationFlow::clearInformationSource(void)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::NamedElement>>::iterator i = _informationSource.begin();
	  i != _informationSource.end();
	  i++)
	{
		removeSource(*i);
	}

	_informationSource.clear();
}

const std::vector<std::shared_ptr<UML::CommonStructure::NamedElement>> & UML::InformationFlows::InformationFlow::getInformationTarget(void) const
{
	return _informationTarget;
}

void UML::InformationFlows::InformationFlow::addInformationTarget(std::shared_ptr<UML::CommonStructure::NamedElement> newInformationTarget)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::NamedElement>>::iterator i = _informationTarget.begin();
	  i != _informationTarget.end();
	  i++)
		if (*i == newInformationTarget)
			return;

	_informationTarget.push_back(newInformationTarget);

	addTarget(newInformationTarget);
}

void UML::InformationFlows::InformationFlow::removeInformationTarget(std::shared_ptr<UML::CommonStructure::NamedElement> oldInformationTarget)
{
	removeTarget(oldInformationTarget);

	for (std::vector<std::shared_ptr<UML::CommonStructure::NamedElement>>::iterator i = _informationTarget.begin();
	  i != _informationTarget.end();
	  i++)
		if (*i == oldInformationTarget)
		{
			_informationTarget.erase(i);
			return;
		}
}

void UML::InformationFlows::InformationFlow::clearInformationTarget(void)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::NamedElement>>::iterator i = _informationTarget.begin();
	  i != _informationTarget.end();
	  i++)
	{
		removeTarget(*i);
	}

	_informationTarget.clear();
}

const std::vector<std::shared_ptr<UML::CommonStructure::Relationship>> & UML::InformationFlows::InformationFlow::getRealization(void) const
{
	return _realization;
}

void UML::InformationFlows::InformationFlow::addRealization(std::shared_ptr<UML::CommonStructure::Relationship> newRealization)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::Relationship>>::iterator i = _realization.begin();
	  i != _realization.end();
	  i++)
		if (*i == newRealization)
			return;

	_realization.push_back(newRealization);
}

void UML::InformationFlows::InformationFlow::removeRealization(std::shared_ptr<UML::CommonStructure::Relationship> oldRealization)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::Relationship>>::iterator i = _realization.begin();
	  i != _realization.end();
	  i++)
		if (*i == oldRealization)
		{
			_realization.erase(i);
			return;
		}
}

void UML::InformationFlows::InformationFlow::clearRealization(void)
{
	_realization.clear();
}

const std::vector<std::shared_ptr<UML::Activities::ActivityEdge>> & UML::InformationFlows::InformationFlow::getRealizingActivityEdge(void) const
{
	return _realizingActivityEdge;
}

void UML::InformationFlows::InformationFlow::addRealizingActivityEdge(std::shared_ptr<UML::Activities::ActivityEdge> newRealizingActivityEdge)
{
	for (std::vector<std::shared_ptr<UML::Activities::ActivityEdge>>::iterator i = _realizingActivityEdge.begin();
	  i != _realizingActivityEdge.end();
	  i++)
		if (*i == newRealizingActivityEdge)
			return;

	_realizingActivityEdge.push_back(newRealizingActivityEdge);
}

void UML::InformationFlows::InformationFlow::removeRealizingActivityEdge(std::shared_ptr<UML::Activities::ActivityEdge> oldRealizingActivityEdge)
{
	for (std::vector<std::shared_ptr<UML::Activities::ActivityEdge>>::iterator i = _realizingActivityEdge.begin();
	  i != _realizingActivityEdge.end();
	  i++)
		if (*i == oldRealizingActivityEdge)
		{
			_realizingActivityEdge.erase(i);
			return;
		}
}

void UML::InformationFlows::InformationFlow::clearRealizingActivityEdge(void)
{
	_realizingActivityEdge.clear();
}

const std::vector<std::shared_ptr<UML::StructuredClassifiers::Connector>> & UML::InformationFlows::InformationFlow::getRealizingConnector(void) const
{
	return _realizingConnector;
}

void UML::InformationFlows::InformationFlow::addRealizingConnector(std::shared_ptr<UML::StructuredClassifiers::Connector> newRealizingConnector)
{
	for (std::vector<std::shared_ptr<UML::StructuredClassifiers::Connector>>::iterator i = _realizingConnector.begin();
	  i != _realizingConnector.end();
	  i++)
		if (*i == newRealizingConnector)
			return;

	_realizingConnector.push_back(newRealizingConnector);
}

void UML::InformationFlows::InformationFlow::removeRealizingConnector(std::shared_ptr<UML::StructuredClassifiers::Connector> oldRealizingConnector)
{
	for (std::vector<std::shared_ptr<UML::StructuredClassifiers::Connector>>::iterator i = _realizingConnector.begin();
	  i != _realizingConnector.end();
	  i++)
		if (*i == oldRealizingConnector)
		{
			_realizingConnector.erase(i);
			return;
		}
}

void UML::InformationFlows::InformationFlow::clearRealizingConnector(void)
{
	_realizingConnector.clear();
}

const std::vector<std::shared_ptr<UML::Interactions::Message>> & UML::InformationFlows::InformationFlow::getRealizingMessage(void) const
{
	return _realizingMessage;
}

void UML::InformationFlows::InformationFlow::addRealizingMessage(std::shared_ptr<UML::Interactions::Message> newRealizingMessage)
{
	for (std::vector<std::shared_ptr<UML::Interactions::Message>>::iterator i = _realizingMessage.begin();
	  i != _realizingMessage.end();
	  i++)
		if (*i == newRealizingMessage)
			return;

	_realizingMessage.push_back(newRealizingMessage);
}

void UML::InformationFlows::InformationFlow::removeRealizingMessage(std::shared_ptr<UML::Interactions::Message> oldRealizingMessage)
{
	for (std::vector<std::shared_ptr<UML::Interactions::Message>>::iterator i = _realizingMessage.begin();
	  i != _realizingMessage.end();
	  i++)
		if (*i == oldRealizingMessage)
		{
			_realizingMessage.erase(i);
			return;
		}
}

void UML::InformationFlows::InformationFlow::clearRealizingMessage(void)
{
	_realizingMessage.clear();
}
