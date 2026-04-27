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

#include <Property.h>

#include <Association.h>
#include <Class.h>
#include <Property.h>
#include <RedefinableElement.h>
#include <DataType.h>
#include <Interface.h>
#include <ValueSpecification.h>
#include <ParameterableElement.h>
#include <Type.h>

UML::Classification::Property::Property(void) :
  _aggregation(NONE),
  _isComposite(false),
  _isDerived(false),
  _isDerivedUnion(false),
  _isID(false)
{
}

UML::Classification::AggregationKind UML::Classification::Property::getAggregation(void) const
{
	return _aggregation;
}

void UML::Classification::Property::setAggregation(AggregationKind newAggregation)
{
	_aggregation	= newAggregation;
}

std::shared_ptr<UML::StructuredClassifiers::Association> UML::Classification::Property::getAssociation(void) const
{
	return _association;
}

void UML::Classification::Property::setAssociation(std::shared_ptr<UML::StructuredClassifiers::Association> newAssociation)
{
	_association	= newAssociation;

	// Attribute Association subsets the unnavigable association memberNamespace
}

void UML::Classification::Property::clearAssociation(void)
{
	// Attribute Association subsets the unnavigable association memberNamespace

	_association.reset();
}

std::shared_ptr<UML::Classification::Property> UML::Classification::Property::getAssociationEnd(void) const
{
	return _associationEnd;
}

void UML::Classification::Property::setAssociationEnd(std::shared_ptr<UML::Classification::Property> newAssociationEnd)
{
	_associationEnd	= newAssociationEnd;

	setOwner(newAssociationEnd);
}

void UML::Classification::Property::clearAssociationEnd(void)
{

	_associationEnd.reset();
}

std::shared_ptr<UML::StructuredClassifiers::Class> UML::Classification::Property::getClassKW(void) const
{
	return _classKW;
}

void UML::Classification::Property::setClassKW(std::shared_ptr<UML::StructuredClassifiers::Class> newClassKW)
{
	_classKW	= newClassKW;

	setNamespaceKW(newClassKW);
	// Attribute ClassKW subsets the unnavigable association classifier
	// Attribute ClassKW subsets the unnavigable association structuredClassifier
}

void UML::Classification::Property::clearClassKW(void)
{
	clearNamespaceKW();
	// Attribute ClassKW subsets the unnavigable association classifier
	// Attribute ClassKW subsets the unnavigable association structuredClassifier

	_classKW.reset();
}

std::shared_ptr<UML::SimpleClassifiers::DataType> UML::Classification::Property::getDatatype(void) const
{
	return _datatype;
}

void UML::Classification::Property::setDatatype(std::shared_ptr<UML::SimpleClassifiers::DataType> newDatatype)
{
	_datatype	= newDatatype;

	setNamespaceKW(newDatatype);
	// Attribute Datatype subsets the unnavigable association classifier
}

void UML::Classification::Property::clearDatatype(void)
{
	clearNamespaceKW();
	// Attribute Datatype subsets the unnavigable association classifier

	_datatype.reset();
}

std::shared_ptr<UML::Values::ValueSpecification> UML::Classification::Property::getDefaultValue(void) const
{
	return _defaultValue;
}

void UML::Classification::Property::setDefaultValue(std::shared_ptr<UML::Values::ValueSpecification> newDefaultValue)
{
	_defaultValue	= newDefaultValue;

	addOwnedElement(newDefaultValue);
}

void UML::Classification::Property::clearDefaultValue(void)
{
	removeOwnedElement(_defaultValue);

	_defaultValue.reset();
}

std::shared_ptr<UML::SimpleClassifiers::Interface> UML::Classification::Property::getInterface(void) const
{
	return _interface;
}

void UML::Classification::Property::setInterface(std::shared_ptr<UML::SimpleClassifiers::Interface> newInterface)
{
	_interface	= newInterface;

	setNamespaceKW(newInterface);
	// Attribute Interface subsets the unnavigable association classifier
}

void UML::Classification::Property::clearInterface(void)
{
	clearNamespaceKW();
	// Attribute Interface subsets the unnavigable association classifier

	_interface.reset();
}

bool UML::Classification::Property::getIsComposite(void) const
{
	return _isComposite;
}

void UML::Classification::Property::setIsComposite(bool newIsComposite)
{
	_isComposite	= newIsComposite;
}

void UML::Classification::Property::clearIsComposite(void)
{
	_isComposite	= false;
}

bool UML::Classification::Property::getIsDerived(void) const
{
	return _isDerived;
}

void UML::Classification::Property::setIsDerived(bool newIsDerived)
{
	_isDerived	= newIsDerived;
}

void UML::Classification::Property::clearIsDerived(void)
{
	_isDerived	= false;
}

bool UML::Classification::Property::getIsDerivedUnion(void) const
{
	return _isDerivedUnion;
}

void UML::Classification::Property::setIsDerivedUnion(bool newIsDerivedUnion)
{
	_isDerivedUnion	= newIsDerivedUnion;
}

void UML::Classification::Property::clearIsDerivedUnion(void)
{
	_isDerivedUnion	= false;
}

bool UML::Classification::Property::getIsID(void) const
{
	return _isID;
}

void UML::Classification::Property::setIsID(bool newIsID)
{
	_isID	= newIsID;
}

void UML::Classification::Property::clearIsID(void)
{
	_isID	= false;
}

std::shared_ptr<UML::Classification::Property> UML::Classification::Property::getOpposite(void) const
{
	return _opposite;
}

void UML::Classification::Property::setOpposite(std::shared_ptr<UML::Classification::Property> newOpposite)
{
	_opposite	= newOpposite;
}

void UML::Classification::Property::clearOpposite(void)
{
	_opposite.reset();
}

std::shared_ptr<UML::StructuredClassifiers::Association> UML::Classification::Property::getOwningAssociation(void) const
{
	return _owningAssociation;
}

void UML::Classification::Property::setOwningAssociation(std::shared_ptr<UML::StructuredClassifiers::Association> newOwningAssociation)
{
	_owningAssociation	= newOwningAssociation;

	setFeaturingClassifier(newOwningAssociation);
	setNamespaceKW(newOwningAssociation);
	setAssociation(newOwningAssociation);
	addRedefinitionContext(newOwningAssociation);
}

void UML::Classification::Property::clearOwningAssociation(void)
{
	clearFeaturingClassifier();
	clearNamespaceKW();
	clearAssociation();
	removeRedefinitionContext(_owningAssociation);

	_owningAssociation.reset();
}

const std::vector<std::shared_ptr<UML::Classification::Property>> & UML::Classification::Property::getQualifier(void) const
{
	return _qualifier;
}

void UML::Classification::Property::addQualifier(std::shared_ptr<UML::Classification::Property> newQualifier)
{
	for (std::vector<std::shared_ptr<UML::Classification::Property>>::iterator i = _qualifier.begin();
	  i != _qualifier.end();
	  i++)
		if (*i == newQualifier)
			return;

	_qualifier.push_back(newQualifier);

	addOwnedElement(newQualifier);
}

void UML::Classification::Property::removeQualifier(std::shared_ptr<UML::Classification::Property> oldQualifier)
{
	removeOwnedElement(oldQualifier);

	for (std::vector<std::shared_ptr<UML::Classification::Property>>::iterator i = _qualifier.begin();
	  i != _qualifier.end();
	  i++)
		if (*i == oldQualifier)
		{
			_qualifier.erase(i);
			return;
		}
}

void UML::Classification::Property::clearQualifier(void)
{
	for (std::vector<std::shared_ptr<UML::Classification::Property>>::iterator i = _qualifier.begin();
	  i != _qualifier.end();
	  i++)
	{
		removeOwnedElement(*i);
	}

	_qualifier.clear();
}

const std::vector<std::shared_ptr<UML::Classification::Property>> & UML::Classification::Property::getRedefinedProperty(void) const
{
	return _redefinedProperty;
}

void UML::Classification::Property::addRedefinedProperty(std::shared_ptr<UML::Classification::Property> newRedefinedProperty)
{
	for (std::vector<std::shared_ptr<UML::Classification::Property>>::iterator i = _redefinedProperty.begin();
	  i != _redefinedProperty.end();
	  i++)
		if (*i == newRedefinedProperty)
			return;

	_redefinedProperty.push_back(newRedefinedProperty);

	addRedefinedElement(newRedefinedProperty);
}

void UML::Classification::Property::removeRedefinedProperty(std::shared_ptr<UML::Classification::Property> oldRedefinedProperty)
{
	removeRedefinedElement(oldRedefinedProperty);

	for (std::vector<std::shared_ptr<UML::Classification::Property>>::iterator i = _redefinedProperty.begin();
	  i != _redefinedProperty.end();
	  i++)
		if (*i == oldRedefinedProperty)
		{
			_redefinedProperty.erase(i);
			return;
		}
}

void UML::Classification::Property::clearRedefinedProperty(void)
{
	for (std::vector<std::shared_ptr<UML::Classification::Property>>::iterator i = _redefinedProperty.begin();
	  i != _redefinedProperty.end();
	  i++)
	{
		removeRedefinedElement(*i);
	}

	_redefinedProperty.clear();
}

const std::vector<std::shared_ptr<UML::Classification::Property>> & UML::Classification::Property::getSubsettedProperty(void) const
{
	return _subsettedProperty;
}

void UML::Classification::Property::addSubsettedProperty(std::shared_ptr<UML::Classification::Property> newSubsettedProperty)
{
	for (std::vector<std::shared_ptr<UML::Classification::Property>>::iterator i = _subsettedProperty.begin();
	  i != _subsettedProperty.end();
	  i++)
		if (*i == newSubsettedProperty)
			return;

	_subsettedProperty.push_back(newSubsettedProperty);
}

void UML::Classification::Property::removeSubsettedProperty(std::shared_ptr<UML::Classification::Property> oldSubsettedProperty)
{
	for (std::vector<std::shared_ptr<UML::Classification::Property>>::iterator i = _subsettedProperty.begin();
	  i != _subsettedProperty.end();
	  i++)
		if (*i == oldSubsettedProperty)
		{
			_subsettedProperty.erase(i);
			return;
		}
}

void UML::Classification::Property::clearSubsettedProperty(void)
{
	_subsettedProperty.clear();
}

bool UML::Classification::Property::isAttribute(void)
{
	//
	// Behavior:
	//	result = (not classifier->isEmpty())
	//
	return 0;
}

bool UML::Classification::Property::isCompatibleWith(const std::shared_ptr<UML::CommonStructure::ParameterableElement> & p)
{
	//
	// Behavior:
	//	result = (self.oclIsKindOf(p.oclType()) and (p.oclIsKindOf(TypeElement) implies
	//	  self.type.conformsTo(p.oclAsType(TypedElement).type)))
	//
	return 0;
}

bool UML::Classification::Property::isComposite(void)
{
	//
	// Behavior:
	//	result = (aggregation = AggregationKind::composite)
	//
	return 0;
}

bool UML::Classification::Property::isConsistentWith(const std::shared_ptr<UML::Classification::RedefinableElement> & redefiningElement)
{
	//
	// Precondition:
	//	redefiningElement.isRedefinitionContextValid(self)
	//
	//
	// Behavior:
	//	redefiningElement.isRedefinitionContextValid(self)
	//
	//
	// Behavior:
	//	result = (redefiningElement.oclIsKindOf(Property) and 
	//	    let prop : Property = redefiningElement.oclAsType(Property) in 
	//	    (prop.type.conformsTo(self.type) and 
	//	    ((prop.lowerBound()->notEmpty() and self.lowerBound()->notEmpty()) implies prop.lowerBound() >= self.lowerBound()) and 
	//	    ((prop.upperBound()->notEmpty() and self.upperBound()->notEmpty()) implies prop.lowerBound() <= self.lowerBound()) and 
	//	    (self.isComposite implies prop.isComposite)))
	//
	return 0;
}

bool UML::Classification::Property::isNavigable(void)
{
	//
	// Behavior:
	//	result = (not classifier->isEmpty() or association.navigableOwnedEnd->includes(self))
	//
	return 0;
}

std::shared_ptr<UML::Classification::Property> UML::Classification::Property::opposite(void)
{
	//
	// Behavior:
	//	result = (if association <> null and association.memberEnd->size() = 2
	//	  then
	//	      association.memberEnd->any(e | e <> self)
	//	  else
	//	      null
	//	  endif)
	//
	return std::shared_ptr<UML::Classification::Property>();
}

std::vector<std::shared_ptr<UML::CommonStructure::Type>> UML::Classification::Property::subsettingContext(void)
{
	//
	// Behavior:
	//	result = (if association <> null
	//	  then association.memberEnd->excluding(self)->collect(type)->asSet()
	//	  else 
	//	    if classifier<>null
	//	    then classifier->asSet()
	//	    else Set{} 
	//	    endif
	//	  endif)
	//
	return std::vector<std::shared_ptr<UML::CommonStructure::Type>>();
}
