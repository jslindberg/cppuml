///
/// @header UML::SimpleClassifiers::Interface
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
/// @class Interface
///
/// @description
///
/// Interfaces declare coherent services that are implemented by BehavioredClassifiers that implement the Interfaces via InterfaceRealizations.
///
/// Rule:  visibility
/// Description:
///	The visibility of all Features owned by an Interface must be public.
/// Body:
///	feature->forAll(visibility = VisibilityKind::public)
///

#ifndef UML_SIMPLECLASSIFIERS_INTERFACE
#define UML_SIMPLECLASSIFIERS_INTERFACE

#include <Classifier.h>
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
		class Property;
		class Operation;
	}
	namespace SimpleClassifiers
	{
		class Reception;
		class Interface;
	}
	namespace StateMachines
	{
		class ProtocolStateMachine;
	}
}

namespace UML
{
namespace SimpleClassifiers
{

class Interface :
  public virtual UML::Classification::Classifier
{
protected:
	mutable std::vector<std::shared_ptr<UML::Classification::Classifier>>	_nestedClassifier;
	///
	/// @var nestedClassifier
	/// @description
	/// Attribute nestedClassifier has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///   Subsets association A_redefinitionContext_redefinableElement
	///   Ordered
	///
	/// References all the Classifiers that are defined (nested) within the Interface.
	///

	mutable std::vector<std::shared_ptr<UML::Classification::Property>>	_ownedAttribute;
	///
	/// @var ownedAttribute
	/// @description
	/// Attribute ownedAttribute has the following properties:
	///   Subsets attribute UML::Classification::Classifier::attribute
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///   Ordered
	///
	/// The attributes (i.e., the Properties) owned by the Interface.
	///

	mutable std::vector<std::shared_ptr<UML::Classification::Operation>>	_ownedOperation;
	///
	/// @var ownedOperation
	/// @description
	/// Attribute ownedOperation has the following properties:
	///   Subsets attribute UML::Classification::Classifier::feature
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///   Subsets association A_redefinitionContext_redefinableElement
	///   Ordered
	///
	/// The Operations owned by the Interface.
	///

	mutable std::vector<std::shared_ptr<UML::SimpleClassifiers::Reception>>	_ownedReception;
	///
	/// @var ownedReception
	/// @description
	/// Attribute ownedReception has the following properties:
	///   Subsets attribute UML::Classification::Classifier::feature
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///
	/// Receptions that objects providing this Interface are willing to accept.
	///

	mutable std::shared_ptr<UML::StateMachines::ProtocolStateMachine>	_protocol;
	///
	/// @var protocol
	/// @description
	/// Attribute protocol has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///
	/// References a ProtocolStateMachine specifying the legal sequences of the invocation of the BehavioralFeatures described in the Interface.
	///

	mutable std::vector<std::shared_ptr<UML::SimpleClassifiers::Interface>>	_redefinedInterface;
	///
	/// @var redefinedInterface
	/// @description
	/// Attribute redefinedInterface has the following properties:
	///   Subsets attribute UML::Classification::Classifier::redefinedClassifier
	///
	/// References all the Interfaces redefined by this Interface.
	///

public:
	Interface(void);
	///
	/// @var nestedClassifier
	/// @description
	/// Attribute nestedClassifier has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///   Subsets association A_redefinitionContext_redefinableElement
	///   Ordered
	///
	/// References all the Classifiers that are defined (nested) within the Interface.
	///
	virtual const std::vector<std::shared_ptr<UML::Classification::Classifier>> & 	getNestedClassifier(void) const;

	virtual void	addNestedClassifier(std::shared_ptr<UML::Classification::Classifier> newNestedClassifier);
	virtual void	removeNestedClassifier(std::shared_ptr<UML::Classification::Classifier> oldNestedClassifier);
	virtual void	clearNestedClassifier(void);

	///
	/// @var ownedAttribute
	/// @description
	/// Attribute ownedAttribute has the following properties:
	///   Subsets attribute UML::Classification::Classifier::attribute
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///   Ordered
	///
	/// The attributes (i.e., the Properties) owned by the Interface.
	///
	virtual const std::vector<std::shared_ptr<UML::Classification::Property>> & 	getOwnedAttribute(void) const;

	virtual void	addOwnedAttribute(std::shared_ptr<UML::Classification::Property> newOwnedAttribute);
	virtual void	removeOwnedAttribute(std::shared_ptr<UML::Classification::Property> oldOwnedAttribute);
	virtual void	clearOwnedAttribute(void);

	///
	/// @var ownedOperation
	/// @description
	/// Attribute ownedOperation has the following properties:
	///   Subsets attribute UML::Classification::Classifier::feature
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///   Subsets association A_redefinitionContext_redefinableElement
	///   Ordered
	///
	/// The Operations owned by the Interface.
	///
	virtual const std::vector<std::shared_ptr<UML::Classification::Operation>> & 	getOwnedOperation(void) const;

	virtual void	addOwnedOperation(std::shared_ptr<UML::Classification::Operation> newOwnedOperation);
	virtual void	removeOwnedOperation(std::shared_ptr<UML::Classification::Operation> oldOwnedOperation);
	virtual void	clearOwnedOperation(void);

	///
	/// @var ownedReception
	/// @description
	/// Attribute ownedReception has the following properties:
	///   Subsets attribute UML::Classification::Classifier::feature
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///
	/// Receptions that objects providing this Interface are willing to accept.
	///
	virtual const std::vector<std::shared_ptr<UML::SimpleClassifiers::Reception>> & 	getOwnedReception(void) const;

	virtual void	addOwnedReception(std::shared_ptr<UML::SimpleClassifiers::Reception> newOwnedReception);
	virtual void	removeOwnedReception(std::shared_ptr<UML::SimpleClassifiers::Reception> oldOwnedReception);
	virtual void	clearOwnedReception(void);

	///
	/// @var protocol
	/// @description
	/// Attribute protocol has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///
	/// References a ProtocolStateMachine specifying the legal sequences of the invocation of the BehavioralFeatures described in the Interface.
	///
	virtual std::shared_ptr<UML::StateMachines::ProtocolStateMachine> 	getProtocol(void) const;

	virtual void	setProtocol(std::shared_ptr<UML::StateMachines::ProtocolStateMachine> newProtocol);
	virtual void	clearProtocol(void);

	///
	/// @var redefinedInterface
	/// @description
	/// Attribute redefinedInterface has the following properties:
	///   Subsets attribute UML::Classification::Classifier::redefinedClassifier
	///
	/// References all the Interfaces redefined by this Interface.
	///
	virtual const std::vector<std::shared_ptr<UML::SimpleClassifiers::Interface>> & 	getRedefinedInterface(void) const;

	virtual void	addRedefinedInterface(std::shared_ptr<UML::SimpleClassifiers::Interface> newRedefinedInterface);
	virtual void	removeRedefinedInterface(std::shared_ptr<UML::SimpleClassifiers::Interface> oldRedefinedInterface);
	virtual void	clearRedefinedInterface(void);

};

} // SimpleClassifiers
} // UML

#endif // UML_SIMPLECLASSIFIERS_INTERFACE
