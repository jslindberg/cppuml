///
/// @header UML::StructuredClassifiers::Port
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
/// @class Port
///
/// @description
///
/// A Port is a property of an EncapsulatedClassifier that specifies a distinct interaction point between that EncapsulatedClassifier and its environment or between the (behavior of the) EncapsulatedClassifier and its internal parts. Ports are connected to Properties of the EncapsulatedClassifier by Connectors through which requests can be made to invoke BehavioralFeatures. A Port may specify the services an EncapsulatedClassifier provides (offers) to its environment as well as the services that an EncapsulatedClassifier expects (requires) of its environment.  A Port may have an associated ProtocolStateMachine.
///
/// Rule:  port_aggregation
/// Description:
///	Port.aggregation must be composite.
/// Body:
///	aggregation = AggregationKind::composite
///
/// Rule:  default_value
/// Description:
///	A defaultValue for port cannot be specified when the type of the Port is an Interface.
/// Body:
///	type.oclIsKindOf(Interface) implies defaultValue->isEmpty()
///
/// Rule:  encapsulated_owner
/// Description:
///	All Ports are owned by an EncapsulatedClassifier.
/// Body:
///	owner = encapsulatedClassifier
///

#ifndef UML_STRUCTUREDCLASSIFIERS_PORT
#define UML_STRUCTUREDCLASSIFIERS_PORT

#include <Property.h>
#include <StructuredClassifiersEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace StateMachines
	{
		class ProtocolStateMachine;
	}
	namespace SimpleClassifiers
	{
		class Interface;
	}
	namespace StructuredClassifiers
	{
		class Port;
	}
}

namespace UML
{
namespace StructuredClassifiers
{

class Port :
  public virtual UML::Classification::Property
{
protected:
	bool	_isBehavior;
	///
	/// @var isBehavior
	/// @description
	/// Attribute isBehavior has no special properties.
	///
	/// Specifies whether requests arriving at this Port are sent to the classifier behavior of this EncapsulatedClassifier. Such a Port is referred to as a behavior Port. Any invocation of a BehavioralFeature targeted at a behavior Port will be handled by the instance of the owning EncapsulatedClassifier itself, rather than by any instances that it may contain.
	///

	bool	_isConjugated;
	///
	/// @var isConjugated
	/// @description
	/// Attribute isConjugated has no special properties.
	///
	/// Specifies the way that the provided and required Interfaces are derived from the Port’s Type.
	///

	bool	_isService;
	///
	/// @var isService
	/// @description
	/// Attribute isService has no special properties.
	///
	/// If true, indicates that this Port is used to provide the published functionality of an EncapsulatedClassifier.  If false, this Port is used to implement the EncapsulatedClassifier but is not part of the essential externally-visible functionality of the EncapsulatedClassifier and can, therefore, be altered or deleted along with the internal implementation of the EncapsulatedClassifier and other properties that are considered part of its implementation.
	///

	mutable std::shared_ptr<UML::StateMachines::ProtocolStateMachine>	_protocol;
	///
	/// @var protocol
	/// @description
	/// Attribute protocol has no special properties.
	///
	/// An optional ProtocolStateMachine which describes valid interactions at this interaction point.
	///

	mutable std::vector<std::shared_ptr<UML::SimpleClassifiers::Interface>>	_provided;
	///
	/// @var provided
	/// @description
	/// Attribute provided has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///
	/// The Interfaces specifying the set of Operations and Receptions that the EncapsulatedCclassifier offers to its environment via this Port, and which it will handle either directly or by forwarding it to a part of its internal structure. This association is derived according to the value of isConjugated. If isConjugated is false, provided is derived as the union of the sets of Interfaces realized by the type of the port and its supertypes, or directly from the type of the Port if the Port is typed by an Interface. If isConjugated is true, it is derived as the union of the sets of Interfaces used by the type of the Port and its supertypes.
	///

	mutable std::vector<std::shared_ptr<UML::StructuredClassifiers::Port>>	_redefinedPort;
	///
	/// @var redefinedPort
	/// @description
	/// Attribute redefinedPort has the following properties:
	///   Subsets attribute UML::Classification::Property::redefinedProperty
	///
	/// A Port may be redefined when its containing EncapsulatedClassifier is specialized. The redefining Port may have additional Interfaces to those that are associated with the redefined Port or it may replace an Interface by one of its subtypes.
	///

	mutable std::vector<std::shared_ptr<UML::SimpleClassifiers::Interface>>	_required;
	///
	/// @var required
	/// @description
	/// Attribute required has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///
	/// The Interfaces specifying the set of Operations and Receptions that the EncapsulatedCassifier expects its environment to handle via this port. This association is derived according to the value of isConjugated. If isConjugated is false, required is derived as the union of the sets of Interfaces used by the type of the Port and its supertypes. If isConjugated is true, it is derived as the union of the sets of Interfaces realized by the type of the Port and its supertypes, or directly from the type of the Port if the Port is typed by an Interface.
	///

public:
	Port(void);
	///
	/// @var isBehavior
	/// @description
	/// Attribute isBehavior has no special properties.
	///
	/// Specifies whether requests arriving at this Port are sent to the classifier behavior of this EncapsulatedClassifier. Such a Port is referred to as a behavior Port. Any invocation of a BehavioralFeature targeted at a behavior Port will be handled by the instance of the owning EncapsulatedClassifier itself, rather than by any instances that it may contain.
	///
	virtual bool 	getIsBehavior(void) const;

	virtual void	setIsBehavior(bool newIsBehavior);
	virtual void	clearIsBehavior(void);

	///
	/// @var isConjugated
	/// @description
	/// Attribute isConjugated has no special properties.
	///
	/// Specifies the way that the provided and required Interfaces are derived from the Port’s Type.
	///
	virtual bool 	getIsConjugated(void) const;

	virtual void	setIsConjugated(bool newIsConjugated);
	virtual void	clearIsConjugated(void);

	///
	/// @var isService
	/// @description
	/// Attribute isService has no special properties.
	///
	/// If true, indicates that this Port is used to provide the published functionality of an EncapsulatedClassifier.  If false, this Port is used to implement the EncapsulatedClassifier but is not part of the essential externally-visible functionality of the EncapsulatedClassifier and can, therefore, be altered or deleted along with the internal implementation of the EncapsulatedClassifier and other properties that are considered part of its implementation.
	///
	virtual bool 	getIsService(void) const;

	virtual void	setIsService(bool newIsService);
	virtual void	clearIsService(void);

	///
	/// @var protocol
	/// @description
	/// Attribute protocol has no special properties.
	///
	/// An optional ProtocolStateMachine which describes valid interactions at this interaction point.
	///
	virtual std::shared_ptr<UML::StateMachines::ProtocolStateMachine> 	getProtocol(void) const;

	virtual void	setProtocol(std::shared_ptr<UML::StateMachines::ProtocolStateMachine> newProtocol);
	virtual void	clearProtocol(void);

	///
	/// @var provided
	/// @description
	/// Attribute provided has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///
	/// The Interfaces specifying the set of Operations and Receptions that the EncapsulatedCclassifier offers to its environment via this Port, and which it will handle either directly or by forwarding it to a part of its internal structure. This association is derived according to the value of isConjugated. If isConjugated is false, provided is derived as the union of the sets of Interfaces realized by the type of the port and its supertypes, or directly from the type of the Port if the Port is typed by an Interface. If isConjugated is true, it is derived as the union of the sets of Interfaces used by the type of the Port and its supertypes.
	///
	virtual const std::vector<std::shared_ptr<UML::SimpleClassifiers::Interface>> & 	getProvided(void) const;

protected:
	virtual void	addProvided(std::shared_ptr<UML::SimpleClassifiers::Interface> newProvided);
	virtual void	removeProvided(std::shared_ptr<UML::SimpleClassifiers::Interface> oldProvided);
	virtual void	clearProvided(void);
public:
	///
	/// @var redefinedPort
	/// @description
	/// Attribute redefinedPort has the following properties:
	///   Subsets attribute UML::Classification::Property::redefinedProperty
	///
	/// A Port may be redefined when its containing EncapsulatedClassifier is specialized. The redefining Port may have additional Interfaces to those that are associated with the redefined Port or it may replace an Interface by one of its subtypes.
	///
	virtual const std::vector<std::shared_ptr<UML::StructuredClassifiers::Port>> & 	getRedefinedPort(void) const;

	virtual void	addRedefinedPort(std::shared_ptr<UML::StructuredClassifiers::Port> newRedefinedPort);
	virtual void	removeRedefinedPort(std::shared_ptr<UML::StructuredClassifiers::Port> oldRedefinedPort);
	virtual void	clearRedefinedPort(void);

	///
	/// @var required
	/// @description
	/// Attribute required has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///
	/// The Interfaces specifying the set of Operations and Receptions that the EncapsulatedCassifier expects its environment to handle via this port. This association is derived according to the value of isConjugated. If isConjugated is false, required is derived as the union of the sets of Interfaces used by the type of the Port and its supertypes. If isConjugated is true, it is derived as the union of the sets of Interfaces realized by the type of the Port and its supertypes, or directly from the type of the Port if the Port is typed by an Interface.
	///
	virtual const std::vector<std::shared_ptr<UML::SimpleClassifiers::Interface>> & 	getRequired(void) const;

protected:
	virtual void	addRequired(std::shared_ptr<UML::SimpleClassifiers::Interface> newRequired);
	virtual void	removeRequired(std::shared_ptr<UML::SimpleClassifiers::Interface> oldRequired);
	virtual void	clearRequired(void);
public:

	///
	/// @method provided
	/// @return std::vector<std::shared_ptr<UML::SimpleClassifiers::Interface>>
	/// @description
	///
	/// Derivation for Port::/provided
	///
	virtual std::vector<std::shared_ptr<UML::SimpleClassifiers::Interface>>	provided(void);

	///
	/// @method required
	/// @return std::vector<std::shared_ptr<UML::SimpleClassifiers::Interface>>
	/// @description
	///
	/// Derivation for Port::/required
	///
	virtual std::vector<std::shared_ptr<UML::SimpleClassifiers::Interface>>	required(void);

	///
	/// @method basicProvided
	/// @return std::vector<std::shared_ptr<UML::SimpleClassifiers::Interface>>
	/// @description
	///
	/// The union of the sets of Interfaces realized by the type of the Port and its supertypes, or directly the type of the Port if the Port is typed by an Interface.
	///
	virtual std::vector<std::shared_ptr<UML::SimpleClassifiers::Interface>>	basicProvided(void);

	///
	/// @method basicRequired
	/// @return std::vector<std::shared_ptr<UML::SimpleClassifiers::Interface>>
	/// @description
	///
	/// The union of the sets of Interfaces used by the type of the Port and its supertypes.
	///
	virtual std::vector<std::shared_ptr<UML::SimpleClassifiers::Interface>>	basicRequired(void);
};

} // StructuredClassifiers
} // UML

#endif // UML_STRUCTUREDCLASSIFIERS_PORT
