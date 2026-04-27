///
/// @header UML::StructuredClassifiers::Component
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
/// @class Component
///
/// @description
///
/// A Component represents a modular part of a system that encapsulates its contents and whose manifestation is replaceable within its environment.  
///
/// Rule:  no_nested_classifiers
/// Description:
///	A Component cannot nest Classifiers.
/// Body:
///	nestedClassifier->isEmpty()
///
/// Rule:  no_packaged_elements
/// Description:
///	A Component nested in a Class cannot have any packaged elements.
/// Body:
///	nestingClass <> null implies packagedElement->isEmpty()
///

#ifndef UML_STRUCTUREDCLASSIFIERS_COMPONENT
#define UML_STRUCTUREDCLASSIFIERS_COMPONENT

#include <Class.h>
#include <StructuredClassifiersEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace CommonStructure
	{
		class PackageableElement;
	}
	namespace SimpleClassifiers
	{
		class Interface;
	}
	namespace StructuredClassifiers
	{
		class ComponentRealization;
	}
}

namespace UML
{
namespace StructuredClassifiers
{

class Component :
  public virtual Class
{
protected:
	bool	_isIndirectlyInstantiated;
	///
	/// @var isIndirectlyInstantiated
	/// @description
	/// Attribute isIndirectlyInstantiated has no special properties.
	///
	/// If true, the Component is defined at design-time, but at run-time (or execution-time) an object specified by the Component does not exist, that is, the Component is instantiated indirectly, through the instantiation of its realizing Classifiers or parts.
	///

	mutable std::vector<std::shared_ptr<UML::CommonStructure::PackageableElement>>	_packagedElement;
	///
	/// @var packagedElement
	/// @description
	/// Attribute packagedElement has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///
	/// The set of PackageableElements that a Component owns. In the namespace of a Component, all model elements that are involved in or related to its definition may be owned or imported explicitly. These may include e.g., Classes, Interfaces, Components, Packages, UseCases, Dependencies (e.g., mappings), and Artifacts.
	///

	mutable std::vector<std::shared_ptr<UML::SimpleClassifiers::Interface>>	_provided;
	///
	/// @var provided
	/// @description
	/// Attribute provided has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///
	/// The Interfaces that the Component exposes to its environment. These Interfaces may be Realized by the Component or any of its realizingClassifiers, or they may be the Interfaces that are provided by its public Ports.
	///

	mutable std::vector<std::shared_ptr<UML::StructuredClassifiers::ComponentRealization>>	_realization;
	///
	/// @var realization
	/// @description
	/// Attribute realization has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///   Subsets association A_supplier_supplierDependency
	///
	/// The set of Realizations owned by the Component. Realizations reference the Classifiers of which the Component is an abstraction; i.e., that realize its behavior.
	///

	mutable std::vector<std::shared_ptr<UML::SimpleClassifiers::Interface>>	_required;
	///
	/// @var required
	/// @description
	/// Attribute required has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///
	/// The Interfaces that the Component requires from other Components in its environment in order to be able to offer its full set of provided functionality. These Interfaces may be used by the Component or any of its realizingClassifiers, or they may be the Interfaces that are required by its public Ports.
	///

public:
	Component(void);
	///
	/// @var isIndirectlyInstantiated
	/// @description
	/// Attribute isIndirectlyInstantiated has no special properties.
	///
	/// If true, the Component is defined at design-time, but at run-time (or execution-time) an object specified by the Component does not exist, that is, the Component is instantiated indirectly, through the instantiation of its realizing Classifiers or parts.
	///
	virtual bool 	getIsIndirectlyInstantiated(void) const;

	virtual void	setIsIndirectlyInstantiated(bool newIsIndirectlyInstantiated);
	virtual void	clearIsIndirectlyInstantiated(void);

	///
	/// @var packagedElement
	/// @description
	/// Attribute packagedElement has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///
	/// The set of PackageableElements that a Component owns. In the namespace of a Component, all model elements that are involved in or related to its definition may be owned or imported explicitly. These may include e.g., Classes, Interfaces, Components, Packages, UseCases, Dependencies (e.g., mappings), and Artifacts.
	///
	virtual const std::vector<std::shared_ptr<UML::CommonStructure::PackageableElement>> & 	getPackagedElement(void) const;

	virtual void	addPackagedElement(std::shared_ptr<UML::CommonStructure::PackageableElement> newPackagedElement);
	virtual void	removePackagedElement(std::shared_ptr<UML::CommonStructure::PackageableElement> oldPackagedElement);
	virtual void	clearPackagedElement(void);

	///
	/// @var provided
	/// @description
	/// Attribute provided has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///
	/// The Interfaces that the Component exposes to its environment. These Interfaces may be Realized by the Component or any of its realizingClassifiers, or they may be the Interfaces that are provided by its public Ports.
	///
	virtual const std::vector<std::shared_ptr<UML::SimpleClassifiers::Interface>> & 	getProvided(void) const;

protected:
	virtual void	addProvided(std::shared_ptr<UML::SimpleClassifiers::Interface> newProvided);
	virtual void	removeProvided(std::shared_ptr<UML::SimpleClassifiers::Interface> oldProvided);
	virtual void	clearProvided(void);
public:
	///
	/// @var realization
	/// @description
	/// Attribute realization has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///   Subsets association A_supplier_supplierDependency
	///
	/// The set of Realizations owned by the Component. Realizations reference the Classifiers of which the Component is an abstraction; i.e., that realize its behavior.
	///
	virtual const std::vector<std::shared_ptr<UML::StructuredClassifiers::ComponentRealization>> & 	getRealization(void) const;

	virtual void	addRealization(std::shared_ptr<UML::StructuredClassifiers::ComponentRealization> newRealization);
	virtual void	removeRealization(std::shared_ptr<UML::StructuredClassifiers::ComponentRealization> oldRealization);
	virtual void	clearRealization(void);

	///
	/// @var required
	/// @description
	/// Attribute required has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///
	/// The Interfaces that the Component requires from other Components in its environment in order to be able to offer its full set of provided functionality. These Interfaces may be used by the Component or any of its realizingClassifiers, or they may be the Interfaces that are required by its public Ports.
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
	/// Derivation for Component::/provided
	///
	virtual std::vector<std::shared_ptr<UML::SimpleClassifiers::Interface>>	provided(void);

	///
	/// @method required
	/// @return std::vector<std::shared_ptr<UML::SimpleClassifiers::Interface>>
	/// @description
	///
	/// Derivation for Component::/required
	///
	virtual std::vector<std::shared_ptr<UML::SimpleClassifiers::Interface>>	required(void);
};

} // StructuredClassifiers
} // UML

#endif // UML_STRUCTUREDCLASSIFIERS_COMPONENT
