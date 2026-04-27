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

#ifndef UML_INFORMATIONFLOWS_INFORMATIONFLOW
#define UML_INFORMATIONFLOWS_INFORMATIONFLOW

#include <DirectedRelationship.h>
#include <PackageableElement.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace Classification
	{
		class Classifier;
	}
	namespace CommonStructure
	{
		class NamedElement;
		class Relationship;
	}
	namespace Activities
	{
		class ActivityEdge;
	}
	namespace StructuredClassifiers
	{
		class Connector;
	}
	namespace Interactions
	{
		class Message;
	}
}

namespace UML
{
namespace InformationFlows
{

class InformationFlow :
  public virtual UML::CommonStructure::DirectedRelationship,
  public virtual UML::CommonStructure::PackageableElement
{
protected:
	mutable std::vector<std::shared_ptr<UML::Classification::Classifier>>	_conveyed;
	///
	/// @var conveyed
	/// @description
	/// Attribute conveyed has no special properties.
	///
	/// Specifies the information items that may circulate on this information flow.
	///

	mutable std::vector<std::shared_ptr<UML::CommonStructure::NamedElement>>	_informationSource;
	///
	/// @var informationSource
	/// @description
	/// Attribute informationSource has the following properties:
	///   Subsets attribute UML::CommonStructure::DirectedRelationship::source
	///
	/// Defines from which source the conveyed InformationItems are initiated.
	///

	mutable std::vector<std::shared_ptr<UML::CommonStructure::NamedElement>>	_informationTarget;
	///
	/// @var informationTarget
	/// @description
	/// Attribute informationTarget has the following properties:
	///   Subsets attribute UML::CommonStructure::DirectedRelationship::target
	///
	/// Defines to which target the conveyed InformationItems are directed.
	///

	mutable std::vector<std::shared_ptr<UML::CommonStructure::Relationship>>	_realization;
	///
	/// @var realization
	/// @description
	/// Attribute realization has no special properties.
	///
	/// Determines which Relationship will realize the specified flow.
	///

	mutable std::vector<std::shared_ptr<UML::Activities::ActivityEdge>>	_realizingActivityEdge;
	///
	/// @var realizingActivityEdge
	/// @description
	/// Attribute realizingActivityEdge has no special properties.
	///
	/// Determines which ActivityEdges will realize the specified flow.
	///

	mutable std::vector<std::shared_ptr<UML::StructuredClassifiers::Connector>>	_realizingConnector;
	///
	/// @var realizingConnector
	/// @description
	/// Attribute realizingConnector has no special properties.
	///
	/// Determines which Connectors will realize the specified flow.
	///

	mutable std::vector<std::shared_ptr<UML::Interactions::Message>>	_realizingMessage;
	///
	/// @var realizingMessage
	/// @description
	/// Attribute realizingMessage has no special properties.
	///
	/// Determines which Messages will realize the specified flow.
	///

public:
	InformationFlow(void);
	///
	/// @var conveyed
	/// @description
	/// Attribute conveyed has no special properties.
	///
	/// Specifies the information items that may circulate on this information flow.
	///
	virtual const std::vector<std::shared_ptr<UML::Classification::Classifier>> & 	getConveyed(void) const;

	virtual void	addConveyed(std::shared_ptr<UML::Classification::Classifier> newConveyed);
	virtual void	removeConveyed(std::shared_ptr<UML::Classification::Classifier> oldConveyed);
	virtual void	clearConveyed(void);

	///
	/// @var informationSource
	/// @description
	/// Attribute informationSource has the following properties:
	///   Subsets attribute UML::CommonStructure::DirectedRelationship::source
	///
	/// Defines from which source the conveyed InformationItems are initiated.
	///
	virtual const std::vector<std::shared_ptr<UML::CommonStructure::NamedElement>> & 	getInformationSource(void) const;

	virtual void	addInformationSource(std::shared_ptr<UML::CommonStructure::NamedElement> newInformationSource);
	virtual void	removeInformationSource(std::shared_ptr<UML::CommonStructure::NamedElement> oldInformationSource);
	virtual void	clearInformationSource(void);

	///
	/// @var informationTarget
	/// @description
	/// Attribute informationTarget has the following properties:
	///   Subsets attribute UML::CommonStructure::DirectedRelationship::target
	///
	/// Defines to which target the conveyed InformationItems are directed.
	///
	virtual const std::vector<std::shared_ptr<UML::CommonStructure::NamedElement>> & 	getInformationTarget(void) const;

	virtual void	addInformationTarget(std::shared_ptr<UML::CommonStructure::NamedElement> newInformationTarget);
	virtual void	removeInformationTarget(std::shared_ptr<UML::CommonStructure::NamedElement> oldInformationTarget);
	virtual void	clearInformationTarget(void);

	///
	/// @var realization
	/// @description
	/// Attribute realization has no special properties.
	///
	/// Determines which Relationship will realize the specified flow.
	///
	virtual const std::vector<std::shared_ptr<UML::CommonStructure::Relationship>> & 	getRealization(void) const;

	virtual void	addRealization(std::shared_ptr<UML::CommonStructure::Relationship> newRealization);
	virtual void	removeRealization(std::shared_ptr<UML::CommonStructure::Relationship> oldRealization);
	virtual void	clearRealization(void);

	///
	/// @var realizingActivityEdge
	/// @description
	/// Attribute realizingActivityEdge has no special properties.
	///
	/// Determines which ActivityEdges will realize the specified flow.
	///
	virtual const std::vector<std::shared_ptr<UML::Activities::ActivityEdge>> & 	getRealizingActivityEdge(void) const;

	virtual void	addRealizingActivityEdge(std::shared_ptr<UML::Activities::ActivityEdge> newRealizingActivityEdge);
	virtual void	removeRealizingActivityEdge(std::shared_ptr<UML::Activities::ActivityEdge> oldRealizingActivityEdge);
	virtual void	clearRealizingActivityEdge(void);

	///
	/// @var realizingConnector
	/// @description
	/// Attribute realizingConnector has no special properties.
	///
	/// Determines which Connectors will realize the specified flow.
	///
	virtual const std::vector<std::shared_ptr<UML::StructuredClassifiers::Connector>> & 	getRealizingConnector(void) const;

	virtual void	addRealizingConnector(std::shared_ptr<UML::StructuredClassifiers::Connector> newRealizingConnector);
	virtual void	removeRealizingConnector(std::shared_ptr<UML::StructuredClassifiers::Connector> oldRealizingConnector);
	virtual void	clearRealizingConnector(void);

	///
	/// @var realizingMessage
	/// @description
	/// Attribute realizingMessage has no special properties.
	///
	/// Determines which Messages will realize the specified flow.
	///
	virtual const std::vector<std::shared_ptr<UML::Interactions::Message>> & 	getRealizingMessage(void) const;

	virtual void	addRealizingMessage(std::shared_ptr<UML::Interactions::Message> newRealizingMessage);
	virtual void	removeRealizingMessage(std::shared_ptr<UML::Interactions::Message> oldRealizingMessage);
	virtual void	clearRealizingMessage(void);

};

} // InformationFlows
} // UML

#endif // UML_INFORMATIONFLOWS_INFORMATIONFLOW
