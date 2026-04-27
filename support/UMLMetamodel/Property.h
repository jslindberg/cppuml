///
/// @header UML::Classification::Property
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
/// @class Property
///
/// @description
///
/// A Property is a StructuralFeature. A Property related by ownedAttribute to a Classifier (other than an association) represents an attribute and might also represent an association end. It relates an instance of the Classifier to a value or set of values of the type of the attribute. A Property related by memberEnd to an Association represents an end of the Association. The type of the Property is the type of the end of the Association. A Property has the capability of being a DeploymentTarget in a Deployment relationship. This enables modeling the deployment to hierarchical nodes that have Properties functioning as internal parts.  Property specializes ParameterableElement to specify that a Property can be exposed as a formal template parameter, and provided as an actual parameter in a binding of a template.
///
/// Rule:  subsetting_context_conforms
/// Description:
///	Subsetting may only occur when the context of the subsetting property conforms to the context of the subsetted property.
/// Body:
///	subsettedProperty->notEmpty() implies
///	  (subsettingContext()->notEmpty() and subsettingContext()->forAll (sc |
///	    subsettedProperty->forAll(sp |
///	      sp.subsettingContext()->exists(c | sc.conformsTo(c)))))
///
/// Rule:  derived_union_is_read_only
/// Description:
///	A derived union is read only.
/// Body:
///	isDerivedUnion implies isReadOnly
///
/// Rule:  multiplicity_of_composite
/// Description:
///	A multiplicity on the composing end of a composite aggregation must not have an upper bound greater than 1.
/// Body:
///	isComposite and association <> null implies opposite.upperBound() <= 1
///
/// Rule:  redefined_property_inherited
/// Description:
///	A redefined Property must be inherited from a more general Classifier.
/// Body:
///	(redefinedProperty->notEmpty()) implies
///	  (redefinitionContext->notEmpty() and
///	      redefinedProperty->forAll(rp|
///	        ((redefinitionContext->collect(fc|
///	          fc.allParents()))->asSet())->collect(c| c.allFeatures())->asSet()->includes(rp)))
///
/// Rule:  subsetting_rules
/// Description:
///	A subsetting Property may strengthen the type of the subsetted Property, and its upper bound may be less.
/// Body:
///	subsettedProperty->forAll(sp |
///	  self.type.conformsTo(sp.type) and
///	    ((self.upperBound()->notEmpty() and sp.upperBound()->notEmpty()) implies
///	      self.upperBound() <= sp.upperBound() ))
///
/// Rule:  binding_to_attribute
/// Description:
///	A binding of a PropertyTemplateParameter representing an attribute must be to an attribute.
/// Body:
///	(self.isAttribute()
///	and (templateParameterSubstitution->notEmpty())
///	implies (templateParameterSubstitution->forAll(ts |
///	    ts.formal.oclIsKindOf(Property)
///	    and ts.formal.oclAsType(Property).isAttribute())))
///
/// Rule:  derived_union_is_derived
/// Description:
///	A derived union is derived.
/// Body:
///	isDerivedUnion implies isDerived
///
/// Rule:  deployment_target
/// Description:
///	A Property can be a DeploymentTarget if it is a kind of Node and functions as a part in the internal structure of an encompassing Node.
/// Body:
///	deployment->notEmpty() implies owner.oclIsKindOf(Node) and Node.allInstances()->exists(n | n.part->exists(p | p = self))
///
/// Rule:  subsetted_property_names
/// Description:
///	A Property may not subset a Property with the same name.
/// Body:
///	subsettedProperty->forAll(sp | sp.name <> name)
///
/// Rule:  type_of_opposite_end
/// Description:
///	If a Property is a classifier-owned end of a binary Association, its owner must be the type of the opposite end.
/// Body:
///	(opposite->notEmpty() and owningAssociation->isEmpty()) implies classifier = opposite.type
///
/// Rule:  qualified_is_association_end
/// Description:
///	All qualified Properties must be Association ends
/// Body:
///	qualifier->notEmpty() implies association->notEmpty()
///

#ifndef UML_CLASSIFICATION_PROPERTY
#define UML_CLASSIFICATION_PROPERTY

#include <ConnectableElement.h>
#include <DeploymentTarget.h>
#include <StructuralFeature.h>
#include <ClassificationEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace StructuredClassifiers
	{
		class Association;
		class Class;
	}
	namespace Classification
	{
		class Property;
		class RedefinableElement;
	}
	namespace SimpleClassifiers
	{
		class DataType;
		class Interface;
	}
	namespace Values
	{
		class ValueSpecification;
	}
	namespace CommonStructure
	{
		class ParameterableElement;
		class Type;
	}
}

namespace UML
{
namespace Classification
{

class Property :
  public virtual UML::StructuredClassifiers::ConnectableElement,
  public virtual UML::Deployments::DeploymentTarget,
  public virtual StructuralFeature
{
protected:
	AggregationKind	_aggregation;
	///
	/// @var aggregation
	/// @description
	/// Attribute aggregation has no special properties.
	///
	/// Specifies the kind of aggregation that applies to the Property.
	///

	mutable std::shared_ptr<UML::StructuredClassifiers::Association>	_association;
	///
	/// @var association
	/// @description
	/// Attribute association has the following properties:
	///   Subsets association A_member_memberNamespace
	///
	/// The Association of which this Property is a member, if any.
	///

	mutable std::shared_ptr<UML::Classification::Property>	_associationEnd;
	///
	/// @var associationEnd
	/// @description
	/// Attribute associationEnd has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::owner
	///
	/// Designates the optional association end that owns a qualifier attribute.
	///

	mutable std::shared_ptr<UML::StructuredClassifiers::Class>	_classKW;
	///
	/// @var class
	/// @description
	/// Attribute class has the following properties:
	///   Subsets attribute UML::CommonStructure::NamedElement::namespace
	///   Subsets association A_attribute_classifier
	///   Subsets association A_ownedAttribute_structuredClassifier
	///
	/// The Class that owns this Property, if any.
	///

	mutable std::shared_ptr<UML::SimpleClassifiers::DataType>	_datatype;
	///
	/// @var datatype
	/// @description
	/// Attribute datatype has the following properties:
	///   Subsets attribute UML::CommonStructure::NamedElement::namespace
	///   Subsets association A_attribute_classifier
	///
	/// The DataType that owns this Property, if any.
	///

	mutable std::shared_ptr<UML::Values::ValueSpecification>	_defaultValue;
	///
	/// @var defaultValue
	/// @description
	/// Attribute defaultValue has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// A ValueSpecification that is evaluated to give a default value for the Property when an instance of the owning Classifier is instantiated.
	///

	mutable std::shared_ptr<UML::SimpleClassifiers::Interface>	_interface;
	///
	/// @var interface
	/// @description
	/// Attribute interface has the following properties:
	///   Subsets attribute UML::CommonStructure::NamedElement::namespace
	///   Subsets association A_attribute_classifier
	///
	/// The Interface that owns this Property, if any.
	///

	bool	_isComposite;
	///
	/// @var isComposite
	/// @description
	/// Attribute isComposite has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///
	/// If isComposite is true, the object containing the attribute is a container for the object or value contained in the attribute. This is a derived value, indicating whether the aggregation of the Property is composite or not.
	///

	bool	_isDerived;
	///
	/// @var isDerived
	/// @description
	/// Attribute isDerived has no special properties.
	///
	/// Specifies whether the Property is derived, i.e., whether its value or values can be computed from other information.
	///

	bool	_isDerivedUnion;
	///
	/// @var isDerivedUnion
	/// @description
	/// Attribute isDerivedUnion has no special properties.
	///
	/// Specifies whether the property is derived as the union of all of the Properties that are constrained to subset it.
	///

	bool	_isID;
	///
	/// @var isID
	/// @description
	/// Attribute isID has no special properties.
	///
	/// True indicates this property can be used to uniquely identify an instance of the containing Class.
	///

	mutable std::shared_ptr<UML::Classification::Property>	_opposite;
	///
	/// @var opposite
	/// @description
	/// Attribute opposite has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///
	/// In the case where the Property is one end of a binary association this gives the other end.
	///

	mutable std::shared_ptr<UML::StructuredClassifiers::Association>	_owningAssociation;
	///
	/// @var owningAssociation
	/// @description
	/// Attribute owningAssociation has the following properties:
	///   Subsets attribute UML::Classification::Feature::featuringClassifier
	///   Subsets attribute UML::CommonStructure::NamedElement::namespace
	///   Subsets attribute UML::Classification::Property::association
	///   Subsets attribute UML::Classification::RedefinableElement::redefinitionContext
	///
	/// The owning association of this property, if any.
	///

	mutable std::vector<std::shared_ptr<UML::Classification::Property>>	_qualifier;
	///
	/// @var qualifier
	/// @description
	/// Attribute qualifier has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///   Ordered
	///
	/// An optional list of ordered qualifier attributes for the end.
	///

	mutable std::vector<std::shared_ptr<UML::Classification::Property>>	_redefinedProperty;
	///
	/// @var redefinedProperty
	/// @description
	/// Attribute redefinedProperty has the following properties:
	///   Subsets attribute UML::Classification::RedefinableElement::redefinedElement
	///
	/// The properties that are redefined by this property, if any.
	///

	mutable std::vector<std::shared_ptr<UML::Classification::Property>>	_subsettedProperty;
	///
	/// @var subsettedProperty
	/// @description
	/// Attribute subsettedProperty has no special properties.
	///
	/// The properties of which this Property is constrained to be a subset, if any.
	///

public:
	Property(void);
	///
	/// @var aggregation
	/// @description
	/// Attribute aggregation has no special properties.
	///
	/// Specifies the kind of aggregation that applies to the Property.
	///
	virtual AggregationKind 	getAggregation(void) const;

	virtual void	setAggregation(AggregationKind newAggregation);

	///
	/// @var association
	/// @description
	/// Attribute association has the following properties:
	///   Subsets association A_member_memberNamespace
	///
	/// The Association of which this Property is a member, if any.
	///
	virtual std::shared_ptr<UML::StructuredClassifiers::Association> 	getAssociation(void) const;

	virtual void	setAssociation(std::shared_ptr<UML::StructuredClassifiers::Association> newAssociation);
	virtual void	clearAssociation(void);

	///
	/// @var associationEnd
	/// @description
	/// Attribute associationEnd has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::owner
	///
	/// Designates the optional association end that owns a qualifier attribute.
	///
	virtual std::shared_ptr<UML::Classification::Property> 	getAssociationEnd(void) const;

	virtual void	setAssociationEnd(std::shared_ptr<UML::Classification::Property> newAssociationEnd);
	virtual void	clearAssociationEnd(void);

	///
	/// @var class
	/// @description
	/// Attribute class has the following properties:
	///   Subsets attribute UML::CommonStructure::NamedElement::namespace
	///   Subsets association A_attribute_classifier
	///   Subsets association A_ownedAttribute_structuredClassifier
	///
	/// The Class that owns this Property, if any.
	///
	virtual std::shared_ptr<UML::StructuredClassifiers::Class> 	getClassKW(void) const;

	virtual void	setClassKW(std::shared_ptr<UML::StructuredClassifiers::Class> newClassKW);
	virtual void	clearClassKW(void);

	///
	/// @var datatype
	/// @description
	/// Attribute datatype has the following properties:
	///   Subsets attribute UML::CommonStructure::NamedElement::namespace
	///   Subsets association A_attribute_classifier
	///
	/// The DataType that owns this Property, if any.
	///
	virtual std::shared_ptr<UML::SimpleClassifiers::DataType> 	getDatatype(void) const;

	virtual void	setDatatype(std::shared_ptr<UML::SimpleClassifiers::DataType> newDatatype);
	virtual void	clearDatatype(void);

	///
	/// @var defaultValue
	/// @description
	/// Attribute defaultValue has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// A ValueSpecification that is evaluated to give a default value for the Property when an instance of the owning Classifier is instantiated.
	///
	virtual std::shared_ptr<UML::Values::ValueSpecification> 	getDefaultValue(void) const;

	virtual void	setDefaultValue(std::shared_ptr<UML::Values::ValueSpecification> newDefaultValue);
	virtual void	clearDefaultValue(void);

	///
	/// @var interface
	/// @description
	/// Attribute interface has the following properties:
	///   Subsets attribute UML::CommonStructure::NamedElement::namespace
	///   Subsets association A_attribute_classifier
	///
	/// The Interface that owns this Property, if any.
	///
	virtual std::shared_ptr<UML::SimpleClassifiers::Interface> 	getInterface(void) const;

	virtual void	setInterface(std::shared_ptr<UML::SimpleClassifiers::Interface> newInterface);
	virtual void	clearInterface(void);

	///
	/// @var isComposite
	/// @description
	/// Attribute isComposite has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///
	/// If isComposite is true, the object containing the attribute is a container for the object or value contained in the attribute. This is a derived value, indicating whether the aggregation of the Property is composite or not.
	///
	virtual bool 	getIsComposite(void) const;

protected:
	virtual void	setIsComposite(bool newIsComposite);
	virtual void	clearIsComposite(void);
public:
	///
	/// @var isDerived
	/// @description
	/// Attribute isDerived has no special properties.
	///
	/// Specifies whether the Property is derived, i.e., whether its value or values can be computed from other information.
	///
	virtual bool 	getIsDerived(void) const;

	virtual void	setIsDerived(bool newIsDerived);
	virtual void	clearIsDerived(void);

	///
	/// @var isDerivedUnion
	/// @description
	/// Attribute isDerivedUnion has no special properties.
	///
	/// Specifies whether the property is derived as the union of all of the Properties that are constrained to subset it.
	///
	virtual bool 	getIsDerivedUnion(void) const;

	virtual void	setIsDerivedUnion(bool newIsDerivedUnion);
	virtual void	clearIsDerivedUnion(void);

	///
	/// @var isID
	/// @description
	/// Attribute isID has no special properties.
	///
	/// True indicates this property can be used to uniquely identify an instance of the containing Class.
	///
	virtual bool 	getIsID(void) const;

	virtual void	setIsID(bool newIsID);
	virtual void	clearIsID(void);

	///
	/// @var opposite
	/// @description
	/// Attribute opposite has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///
	/// In the case where the Property is one end of a binary association this gives the other end.
	///
	virtual std::shared_ptr<UML::Classification::Property> 	getOpposite(void) const;

protected:
	virtual void	setOpposite(std::shared_ptr<UML::Classification::Property> newOpposite);
	virtual void	clearOpposite(void);
public:
	///
	/// @var owningAssociation
	/// @description
	/// Attribute owningAssociation has the following properties:
	///   Subsets attribute UML::Classification::Feature::featuringClassifier
	///   Subsets attribute UML::CommonStructure::NamedElement::namespace
	///   Subsets attribute UML::Classification::Property::association
	///   Subsets attribute UML::Classification::RedefinableElement::redefinitionContext
	///
	/// The owning association of this property, if any.
	///
	virtual std::shared_ptr<UML::StructuredClassifiers::Association> 	getOwningAssociation(void) const;

	virtual void	setOwningAssociation(std::shared_ptr<UML::StructuredClassifiers::Association> newOwningAssociation);
	virtual void	clearOwningAssociation(void);

	///
	/// @var qualifier
	/// @description
	/// Attribute qualifier has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///   Ordered
	///
	/// An optional list of ordered qualifier attributes for the end.
	///
	virtual const std::vector<std::shared_ptr<UML::Classification::Property>> & 	getQualifier(void) const;

	virtual void	addQualifier(std::shared_ptr<UML::Classification::Property> newQualifier);
	virtual void	removeQualifier(std::shared_ptr<UML::Classification::Property> oldQualifier);
	virtual void	clearQualifier(void);

	///
	/// @var redefinedProperty
	/// @description
	/// Attribute redefinedProperty has the following properties:
	///   Subsets attribute UML::Classification::RedefinableElement::redefinedElement
	///
	/// The properties that are redefined by this property, if any.
	///
	virtual const std::vector<std::shared_ptr<UML::Classification::Property>> & 	getRedefinedProperty(void) const;

	virtual void	addRedefinedProperty(std::shared_ptr<UML::Classification::Property> newRedefinedProperty);
	virtual void	removeRedefinedProperty(std::shared_ptr<UML::Classification::Property> oldRedefinedProperty);
	virtual void	clearRedefinedProperty(void);

	///
	/// @var subsettedProperty
	/// @description
	/// Attribute subsettedProperty has no special properties.
	///
	/// The properties of which this Property is constrained to be a subset, if any.
	///
	virtual const std::vector<std::shared_ptr<UML::Classification::Property>> & 	getSubsettedProperty(void) const;

	virtual void	addSubsettedProperty(std::shared_ptr<UML::Classification::Property> newSubsettedProperty);
	virtual void	removeSubsettedProperty(std::shared_ptr<UML::Classification::Property> oldSubsettedProperty);
	virtual void	clearSubsettedProperty(void);


	///
	/// @method isAttribute
	/// @return bool
	/// @description
	///
	/// The query isAttribute() is true if the Property is defined as an attribute of some Classifier.
	///
	virtual bool	isAttribute(void);

	///
	/// @method isCompatibleWith
	/// @return bool
	/// @param p : const std::shared_ptr<UML::CommonStructure::ParameterableElement> &
	/// @description
	///
	/// The query isCompatibleWith() determines if this Property is compatible with the specified ParameterableElement. This Property is compatible with ParameterableElement p if the kind of this Property is thesame as or a subtype of the kind of p. Further, if p is a TypedElement, then the type of this Property must be conformant with the type of p.
	///
	virtual bool	isCompatibleWith(const std::shared_ptr<UML::CommonStructure::ParameterableElement> & p);

	///
	/// @method isComposite
	/// @return bool
	/// @description
	///
	/// The value of isComposite is true only if aggregation is composite.
	///
	virtual bool	isComposite(void);

	///
	/// @method isConsistentWith
	/// @return bool
	/// @param redefiningElement : const std::shared_ptr<UML::Classification::RedefinableElement> &
	/// @description
	///
	/// The query isConsistentWith() specifies, for any two Properties in a context in which redefinition is possible, whether redefinition would be logically consistent. A redefining Property is consistent with a redefined Property if the type of the redefining Property conforms to the type of the redefined Property, and the multiplicity of the redefining Property (if specified) is contained in the multiplicity of the redefined Property.
	///
	virtual bool	isConsistentWith(const std::shared_ptr<UML::Classification::RedefinableElement> & redefiningElement);

	///
	/// @method isNavigable
	/// @return bool
	/// @description
	///
	/// The query isNavigable() indicates whether it is possible to navigate across the property.
	///
	virtual bool	isNavigable(void);

	///
	/// @method opposite
	/// @return std::shared_ptr<UML::Classification::Property>
	/// @description
	///
	/// If this property is a memberEnd of a binary association, then opposite gives the other end.
	///
	virtual std::shared_ptr<UML::Classification::Property>	opposite(void);

	///
	/// @method subsettingContext
	/// @return std::vector<std::shared_ptr<UML::CommonStructure::Type>>
	/// @description
	///
	/// The query subsettingContext() gives the context for subsetting a Property. It consists, in the case of an attribute, of the corresponding Classifier, and in the case of an association end, all of the Classifiers at the other ends.
	///
	virtual std::vector<std::shared_ptr<UML::CommonStructure::Type>>	subsettingContext(void);
};

} // Classification
} // UML

#endif // UML_CLASSIFICATION_PROPERTY
