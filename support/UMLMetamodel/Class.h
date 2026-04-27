///
/// @header UML::StructuredClassifiers::Class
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
/// @class Class
///
/// @description
///
/// A Class classifies a set of objects and specifies the features that characterize the structure and behavior of those objects.  A Class may have an internal structure and Ports.
/// 
///
/// Rule:  passive_class
/// Description:
///	Only an active Class may own Receptions and have a classifierBehavior.
/// Body:
///	not isActive implies (ownedReception->isEmpty() and classifierBehavior = null)
///

#ifndef UML_STRUCTUREDCLASSIFIERS_CLASS
#define UML_STRUCTUREDCLASSIFIERS_CLASS

#include <BehavioredClassifier.h>
#include <EncapsulatedClassifier.h>
#include <StructuredClassifiersEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace Packages
	{
		class Extension;
	}
	namespace Classification
	{
		class Classifier;
		class Property;
		class Operation;
	}
	namespace SimpleClassifiers
	{
		class Reception;
	}
	namespace StructuredClassifiers
	{
		class Class;
	}
}

namespace UML
{
namespace StructuredClassifiers
{

class Class :
  public virtual UML::SimpleClassifiers::BehavioredClassifier,
  public virtual EncapsulatedClassifier
{
protected:
	mutable std::vector<std::shared_ptr<UML::Packages::Extension>>	_extension;
	///
	/// @var extension
	/// @description
	/// Attribute extension has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///
	/// This property is used when the Class is acting as a metaclass. It references the Extensions that specify additional properties of the metaclass. The property is derived from the Extensions whose memberEnds are typed by the Class.
	///

	// Redefinition:  bool	_isAbstract;
	///
	/// @var isAbstract
	/// @description
	/// Attribute isAbstract has the following properties:
	///   Redefines attribute UML::Classification::Classifier::_isAbstract
	///
	/// If true, the Class does not provide a complete declaration and cannot be instantiated. An abstract Class is typically used as a target of Associations or Generalizations.
	///

	bool	_isActive;
	///
	/// @var isActive
	/// @description
	/// Attribute isActive has no special properties.
	///
	/// Determines whether an object specified by this Class is active or not. If true, then the owning Class is referred to as an active Class. If false, then such a Class is referred to as a passive Class.
	///

	mutable std::vector<std::shared_ptr<UML::Classification::Classifier>>	_nestedClassifier;
	///
	/// @var nestedClassifier
	/// @description
	/// Attribute nestedClassifier has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///   Subsets association A_redefinitionContext_redefinableElement
	///   Ordered
	///
	/// The Classifiers owned by the Class that are not ownedBehaviors.
	///

	mutable std::vector<std::shared_ptr<UML::Classification::Property>>	_ownedAttributeRedefined;
	///
	/// @var ownedAttribute
	/// @description
	/// Attribute ownedAttribute has the following properties:
	///   Subsets attribute UML::Classification::Classifier::attribute
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///   Redefines attribute UML::StructuredClassifiers::StructuredClassifier::_ownedAttribute
	///   Ordered
	///
	/// The attributes (i.e., the Properties) owned by the Class.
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
	/// The Operations owned by the Class.
	///

	mutable std::vector<std::shared_ptr<UML::SimpleClassifiers::Reception>>	_ownedReception;
	///
	/// @var ownedReception
	/// @description
	/// Attribute ownedReception has the following properties:
	///   Subsets attribute UML::Classification::Classifier::feature
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///
	/// The Receptions owned by the Class.
	///

	mutable std::vector<std::shared_ptr<UML::StructuredClassifiers::Class>>	_superClass;
	///
	/// @var superClass
	/// @description
	/// Attribute superClass has the following properties:
	///   Redefines attribute UML::Classification::Classifier::_general
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///
	/// The superclasses of a Class, derived from its Generalizations.
	///

public:
	Class(void);
	///
	/// @var extension
	/// @description
	/// Attribute extension has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///
	/// This property is used when the Class is acting as a metaclass. It references the Extensions that specify additional properties of the metaclass. The property is derived from the Extensions whose memberEnds are typed by the Class.
	///
	virtual const std::vector<std::shared_ptr<UML::Packages::Extension>> & 	getExtension(void) const;

protected:
	virtual void	addExtension(std::shared_ptr<UML::Packages::Extension> newExtension);
	virtual void	removeExtension(std::shared_ptr<UML::Packages::Extension> oldExtension);
	virtual void	clearExtension(void);
public:
	///
	/// @var isActive
	/// @description
	/// Attribute isActive has no special properties.
	///
	/// Determines whether an object specified by this Class is active or not. If true, then the owning Class is referred to as an active Class. If false, then such a Class is referred to as a passive Class.
	///
	virtual bool 	getIsActive(void) const;

	virtual void	setIsActive(bool newIsActive);
	virtual void	clearIsActive(void);

	///
	/// @var nestedClassifier
	/// @description
	/// Attribute nestedClassifier has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///   Subsets association A_redefinitionContext_redefinableElement
	///   Ordered
	///
	/// The Classifiers owned by the Class that are not ownedBehaviors.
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
	///   Redefines attribute UML::StructuredClassifiers::StructuredClassifier::_ownedAttribute
	///   Ordered
	///
	/// The attributes (i.e., the Properties) owned by the Class.
	///
	virtual const std::vector<std::shared_ptr<UML::Classification::Property>> & 	getOwnedAttributeRedefined(void) const;

	virtual void	addOwnedAttributeRedefined(std::shared_ptr<UML::Classification::Property> newOwnedAttribute);
	virtual void	removeOwnedAttributeRedefined(std::shared_ptr<UML::Classification::Property> oldOwnedAttribute);
	virtual void	clearOwnedAttributeRedefined(void);

	///
	/// @var ownedOperation
	/// @description
	/// Attribute ownedOperation has the following properties:
	///   Subsets attribute UML::Classification::Classifier::feature
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///   Subsets association A_redefinitionContext_redefinableElement
	///   Ordered
	///
	/// The Operations owned by the Class.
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
	/// The Receptions owned by the Class.
	///
	virtual const std::vector<std::shared_ptr<UML::SimpleClassifiers::Reception>> & 	getOwnedReception(void) const;

	virtual void	addOwnedReception(std::shared_ptr<UML::SimpleClassifiers::Reception> newOwnedReception);
	virtual void	removeOwnedReception(std::shared_ptr<UML::SimpleClassifiers::Reception> oldOwnedReception);
	virtual void	clearOwnedReception(void);

	///
	/// @var superClass
	/// @description
	/// Attribute superClass has the following properties:
	///   Redefines attribute UML::Classification::Classifier::_general
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///
	/// The superclasses of a Class, derived from its Generalizations.
	///
	virtual const std::vector<std::shared_ptr<UML::StructuredClassifiers::Class>> & 	getSuperClass(void) const;

protected:
	virtual void	addSuperClass(std::shared_ptr<UML::StructuredClassifiers::Class> newSuperClass);
	virtual void	removeSuperClass(std::shared_ptr<UML::StructuredClassifiers::Class> oldSuperClass);
	virtual void	clearSuperClass(void);
public:

	///
	/// @method extension
	/// @return std::vector<std::shared_ptr<UML::Packages::Extension>>
	/// @description
	///
	/// Derivation for Class::/extension : Extension
	///
	virtual std::vector<std::shared_ptr<UML::Packages::Extension>>	extension(void);

	///
	/// @method superClass
	/// @return std::vector<std::shared_ptr<UML::StructuredClassifiers::Class>>
	/// @description
	///
	/// Derivation for Class::/superClass : Class
	///
	virtual std::vector<std::shared_ptr<UML::StructuredClassifiers::Class>>	superClass(void);
};

} // StructuredClassifiers
} // UML

#endif // UML_STRUCTUREDCLASSIFIERS_CLASS
