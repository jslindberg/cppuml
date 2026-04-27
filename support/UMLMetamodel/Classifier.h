///
/// @header UML::Classification::Classifier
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
/// @class Classifier
///
/// @description
///
/// A Classifier represents a classification of instances according to their Features.
///
/// Rule:  specialize_type
/// Description:
///	A Classifier may only specialize Classifiers of a valid type.
/// Body:
///	parents()->forAll(c | self.maySpecializeType(c))
///
/// Rule:  maps_to_generalization_set
/// Description:
///	The Classifier that maps to a GeneralizationSet may neither be a specific nor a general Classifier in any of the Generalization relationships defined for that GeneralizationSet. In other words, a power type may not be an instance of itself nor may its instances also be its subclasses.
/// Body:
///	powertypeExtent->forAll( gs | 
///	  gs.generalization->forAll( gen | 
///	    not (gen.general = self) and not gen.general.allParents()->includes(self) and not (gen.specific = self) and not self.allParents()->includes(gen.specific) 
///	  ))
///
/// Rule:  non_final_parents
/// Description:
///	The parents of a Classifier must be non-final.
/// Body:
///	parents()->forAll(not isFinalSpecialization)
///
/// Rule:  no_cycles_in_generalization
/// Description:
///	Generalization hierarchies must be directed and acyclical. A Classifier can not be both a transitively general and transitively specific Classifier of the same Classifier.
/// Body:
///	not allParents()->includes(self)
///

#ifndef UML_CLASSIFICATION_CLASSIFIER
#define UML_CLASSIFICATION_CLASSIFIER

#include <Namespace.h>
#include <Type.h>
#include <TemplateableElement.h>
#include <RedefinableElement.h>
#include <ClassificationEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace Classification
	{
		class Property;
		class Feature;
		class Classifier;
		class Generalization;
		class RedefinableTemplateSignature;
		class GeneralizationSet;
		class Substitution;
		class ClassifierTemplateParameter;
		class StructuralFeature;
	}
	namespace StructuredClassifiers
	{
		class CollaborationUse;
	}
	namespace CommonStructure
	{
		class NamedElement;
		class Type;
	}
	namespace UseCases
	{
		class UseCase;
	}
	namespace SimpleClassifiers
	{
		class Interface;
	}
}

namespace UML
{
namespace Classification
{

class Classifier :
  public virtual UML::CommonStructure::Namespace,
  public virtual UML::CommonStructure::Type,
  public virtual UML::CommonStructure::TemplateableElement,
  public virtual RedefinableElement
{
protected:
	mutable std::vector<std::shared_ptr<UML::Classification::Property>>	_attribute;
	///
	/// @var attribute
	/// @description
	/// Attribute attribute has the following properties:
	///   Subsets attribute UML::Classification::Classifier::feature
	///   Subsets association A_redefinitionContext_redefinableElement
	///   Derived
	///   Read Only
	///   Derived Union
	///   Ordered
	///
	/// All of the Properties that are direct (i.e., not inherited or imported) attributes of the Classifier.
	///

	mutable std::vector<std::shared_ptr<UML::StructuredClassifiers::CollaborationUse>>	_collaborationUse;
	///
	/// @var collaborationUse
	/// @description
	/// Attribute collaborationUse has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// The CollaborationUses owned by the Classifier.
	///

	mutable std::vector<std::shared_ptr<UML::Classification::Feature>>	_feature;
	///
	/// @var feature
	/// @description
	/// Attribute feature has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::member
	///   Derived
	///   Read Only
	///   Derived Union
	///
	/// Specifies each Feature directly defined in the classifier. Note that there may be members of the Classifier that are of the type Feature but are not included, e.g., inherited features.
	///

	mutable std::vector<std::shared_ptr<UML::Classification::Classifier>>	_general;
	///
	/// @var general
	/// @description
	/// Attribute general has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///
	/// The generalizing Classifiers for this Classifier.
	///

	mutable std::vector<std::shared_ptr<UML::Classification::Generalization>>	_generalization;
	///
	/// @var generalization
	/// @description
	/// Attribute generalization has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///   Subsets association A_source_directedRelationship
	///
	/// The Generalization relationships for this Classifier. These Generalizations navigate to more general Classifiers in the generalization hierarchy.
	///

	mutable std::vector<std::shared_ptr<UML::CommonStructure::NamedElement>>	_inheritedMember;
	///
	/// @var inheritedMember
	/// @description
	/// Attribute inheritedMember has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::member
	///   Derived
	///   Read Only
	///
	/// All elements inherited by this Classifier from its general Classifiers.
	///

	bool	_isAbstract;
	///
	/// @var isAbstract
	/// @description
	/// Attribute isAbstract has no special properties.
	///
	/// If true, the Classifier can only be instantiated by instantiating one of its specializations. An abstract Classifier is intended to be used by other Classifiers e.g., as the target of Associations or Generalizations.
	///

	bool	_isFinalSpecialization;
	///
	/// @var isFinalSpecialization
	/// @description
	/// Attribute isFinalSpecialization has no special properties.
	///
	/// If true, the Classifier cannot be specialized.
	///

	mutable std::shared_ptr<UML::Classification::RedefinableTemplateSignature>	_ownedTemplateSignature;
	///
	/// @var ownedTemplateSignature
	/// @description
	/// Attribute ownedTemplateSignature has the following properties:
	///   Subsets association A_redefinitionContext_redefinableElement
	///   Redefines attribute UML::CommonStructure::TemplateableElement::_ownedTemplateSignature
	///
	/// The optional RedefinableTemplateSignature specifying the formal template parameters.
	///

	mutable std::vector<std::shared_ptr<UML::UseCases::UseCase>>	_ownedUseCase;
	///
	/// @var ownedUseCase
	/// @description
	/// Attribute ownedUseCase has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///
	/// The UseCases owned by this classifier.
	///

	mutable std::vector<std::shared_ptr<UML::Classification::GeneralizationSet>>	_powertypeExtent;
	///
	/// @var powertypeExtent
	/// @description
	/// Attribute powertypeExtent has no special properties.
	///
	/// The GeneralizationSet of which this Classifier is a power type.
	///

	mutable std::vector<std::shared_ptr<UML::Classification::Classifier>>	_redefinedClassifier;
	///
	/// @var redefinedClassifier
	/// @description
	/// Attribute redefinedClassifier has the following properties:
	///   Subsets attribute UML::Classification::RedefinableElement::redefinedElement
	///
	/// The Classifiers redefined by this Classifier.
	///

	mutable std::shared_ptr<UML::StructuredClassifiers::CollaborationUse>	_representation;
	///
	/// @var representation
	/// @description
	/// Attribute representation has the following properties:
	///   Subsets attribute UML::Classification::Classifier::collaborationUse
	///
	/// A CollaborationUse which indicates the Collaboration that represents this Classifier.
	///

	mutable std::vector<std::shared_ptr<UML::Classification::Substitution>>	_substitution;
	///
	/// @var substitution
	/// @description
	/// Attribute substitution has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///   Subsets attribute UML::CommonStructure::NamedElement::clientDependency
	///
	/// The Substitutions owned by this Classifier.
	///

	mutable std::shared_ptr<UML::Classification::ClassifierTemplateParameter>	_templateParameter;
	///
	/// @var templateParameter
	/// @description
	/// Attribute templateParameter has the following properties:
	///   Redefines attribute UML::CommonStructure::ParameterableElement::_templateParameter
	///
	/// TheClassifierTemplateParameter that exposes this element as a formal parameter.
	///

	mutable std::vector<std::shared_ptr<UML::UseCases::UseCase>>	_useCase;
	///
	/// @var useCase
	/// @description
	/// Attribute useCase has no special properties.
	///
	/// The set of UseCases for which this Classifier is the subject.
	///

public:
	Classifier(void);
	///
	/// @var attribute
	/// @description
	/// Attribute attribute has the following properties:
	///   Subsets attribute UML::Classification::Classifier::feature
	///   Subsets association A_redefinitionContext_redefinableElement
	///   Derived
	///   Read Only
	///   Derived Union
	///   Ordered
	///
	/// All of the Properties that are direct (i.e., not inherited or imported) attributes of the Classifier.
	///
	virtual const std::vector<std::shared_ptr<UML::Classification::Property>> & 	getAttribute(void) const;

protected:
	virtual void	addAttribute(std::shared_ptr<UML::Classification::Property> newAttribute);
	virtual void	removeAttribute(std::shared_ptr<UML::Classification::Property> oldAttribute);
	virtual void	clearAttribute(void);
public:
	///
	/// @var collaborationUse
	/// @description
	/// Attribute collaborationUse has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// The CollaborationUses owned by the Classifier.
	///
	virtual const std::vector<std::shared_ptr<UML::StructuredClassifiers::CollaborationUse>> & 	getCollaborationUse(void) const;

	virtual void	addCollaborationUse(std::shared_ptr<UML::StructuredClassifiers::CollaborationUse> newCollaborationUse);
	virtual void	removeCollaborationUse(std::shared_ptr<UML::StructuredClassifiers::CollaborationUse> oldCollaborationUse);
	virtual void	clearCollaborationUse(void);

	///
	/// @var feature
	/// @description
	/// Attribute feature has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::member
	///   Derived
	///   Read Only
	///   Derived Union
	///
	/// Specifies each Feature directly defined in the classifier. Note that there may be members of the Classifier that are of the type Feature but are not included, e.g., inherited features.
	///
	virtual const std::vector<std::shared_ptr<UML::Classification::Feature>> & 	getFeature(void) const;

protected:
	virtual void	addFeature(std::shared_ptr<UML::Classification::Feature> newFeature);
	virtual void	removeFeature(std::shared_ptr<UML::Classification::Feature> oldFeature);
	virtual void	clearFeature(void);
public:
	///
	/// @var general
	/// @description
	/// Attribute general has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///
	/// The generalizing Classifiers for this Classifier.
	///
	virtual const std::vector<std::shared_ptr<UML::Classification::Classifier>> & 	getGeneral(void) const;

protected:
	virtual void	addGeneral(std::shared_ptr<UML::Classification::Classifier> newGeneral);
	virtual void	removeGeneral(std::shared_ptr<UML::Classification::Classifier> oldGeneral);
	virtual void	clearGeneral(void);
public:
	///
	/// @var generalization
	/// @description
	/// Attribute generalization has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///   Subsets association A_source_directedRelationship
	///
	/// The Generalization relationships for this Classifier. These Generalizations navigate to more general Classifiers in the generalization hierarchy.
	///
	virtual const std::vector<std::shared_ptr<UML::Classification::Generalization>> & 	getGeneralization(void) const;

	virtual void	addGeneralization(std::shared_ptr<UML::Classification::Generalization> newGeneralization);
	virtual void	removeGeneralization(std::shared_ptr<UML::Classification::Generalization> oldGeneralization);
	virtual void	clearGeneralization(void);

	///
	/// @var inheritedMember
	/// @description
	/// Attribute inheritedMember has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::member
	///   Derived
	///   Read Only
	///
	/// All elements inherited by this Classifier from its general Classifiers.
	///
	virtual const std::vector<std::shared_ptr<UML::CommonStructure::NamedElement>> & 	getInheritedMember(void) const;

protected:
	virtual void	addInheritedMember(std::shared_ptr<UML::CommonStructure::NamedElement> newInheritedMember);
	virtual void	removeInheritedMember(std::shared_ptr<UML::CommonStructure::NamedElement> oldInheritedMember);
	virtual void	clearInheritedMember(void);
public:
	///
	/// @var isAbstract
	/// @description
	/// Attribute isAbstract has no special properties.
	///
	/// If true, the Classifier can only be instantiated by instantiating one of its specializations. An abstract Classifier is intended to be used by other Classifiers e.g., as the target of Associations or Generalizations.
	///
	virtual bool 	getIsAbstract(void) const;

	virtual void	setIsAbstract(bool newIsAbstract);
	virtual void	clearIsAbstract(void);

	///
	/// @var isFinalSpecialization
	/// @description
	/// Attribute isFinalSpecialization has no special properties.
	///
	/// If true, the Classifier cannot be specialized.
	///
	virtual bool 	getIsFinalSpecialization(void) const;

	virtual void	setIsFinalSpecialization(bool newIsFinalSpecialization);
	virtual void	clearIsFinalSpecialization(void);

	///
	/// @var ownedTemplateSignature
	/// @description
	/// Attribute ownedTemplateSignature has the following properties:
	///   Subsets association A_redefinitionContext_redefinableElement
	///   Redefines attribute UML::CommonStructure::TemplateableElement::_ownedTemplateSignature
	///
	/// The optional RedefinableTemplateSignature specifying the formal template parameters.
	///
	virtual std::shared_ptr<UML::Classification::RedefinableTemplateSignature> 	getOwnedTemplateSignatureRedefined(void) const;

	virtual void	setOwnedTemplateSignatureRedefined(std::shared_ptr<UML::Classification::RedefinableTemplateSignature> newOwnedTemplateSignature);
	virtual void	clearOwnedTemplateSignatureRedefined(void);

	///
	/// @var ownedUseCase
	/// @description
	/// Attribute ownedUseCase has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///
	/// The UseCases owned by this classifier.
	///
	virtual const std::vector<std::shared_ptr<UML::UseCases::UseCase>> & 	getOwnedUseCase(void) const;

	virtual void	addOwnedUseCase(std::shared_ptr<UML::UseCases::UseCase> newOwnedUseCase);
	virtual void	removeOwnedUseCase(std::shared_ptr<UML::UseCases::UseCase> oldOwnedUseCase);
	virtual void	clearOwnedUseCase(void);

	///
	/// @var powertypeExtent
	/// @description
	/// Attribute powertypeExtent has no special properties.
	///
	/// The GeneralizationSet of which this Classifier is a power type.
	///
	virtual const std::vector<std::shared_ptr<UML::Classification::GeneralizationSet>> & 	getPowertypeExtent(void) const;

	virtual void	addPowertypeExtent(std::shared_ptr<UML::Classification::GeneralizationSet> newPowertypeExtent);
	virtual void	removePowertypeExtent(std::shared_ptr<UML::Classification::GeneralizationSet> oldPowertypeExtent);
	virtual void	clearPowertypeExtent(void);

	///
	/// @var redefinedClassifier
	/// @description
	/// Attribute redefinedClassifier has the following properties:
	///   Subsets attribute UML::Classification::RedefinableElement::redefinedElement
	///
	/// The Classifiers redefined by this Classifier.
	///
	virtual const std::vector<std::shared_ptr<UML::Classification::Classifier>> & 	getRedefinedClassifier(void) const;

	virtual void	addRedefinedClassifier(std::shared_ptr<UML::Classification::Classifier> newRedefinedClassifier);
	virtual void	removeRedefinedClassifier(std::shared_ptr<UML::Classification::Classifier> oldRedefinedClassifier);
	virtual void	clearRedefinedClassifier(void);

	///
	/// @var representation
	/// @description
	/// Attribute representation has the following properties:
	///   Subsets attribute UML::Classification::Classifier::collaborationUse
	///
	/// A CollaborationUse which indicates the Collaboration that represents this Classifier.
	///
	virtual std::shared_ptr<UML::StructuredClassifiers::CollaborationUse> 	getRepresentation(void) const;

	virtual void	setRepresentation(std::shared_ptr<UML::StructuredClassifiers::CollaborationUse> newRepresentation);
	virtual void	clearRepresentation(void);

	///
	/// @var substitution
	/// @description
	/// Attribute substitution has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///   Subsets attribute UML::CommonStructure::NamedElement::clientDependency
	///
	/// The Substitutions owned by this Classifier.
	///
	virtual const std::vector<std::shared_ptr<UML::Classification::Substitution>> & 	getSubstitution(void) const;

	virtual void	addSubstitution(std::shared_ptr<UML::Classification::Substitution> newSubstitution);
	virtual void	removeSubstitution(std::shared_ptr<UML::Classification::Substitution> oldSubstitution);
	virtual void	clearSubstitution(void);

	///
	/// @var templateParameter
	/// @description
	/// Attribute templateParameter has the following properties:
	///   Redefines attribute UML::CommonStructure::ParameterableElement::_templateParameter
	///
	/// TheClassifierTemplateParameter that exposes this element as a formal parameter.
	///
	virtual std::shared_ptr<UML::Classification::ClassifierTemplateParameter> 	getTemplateParameterRedefined(void) const;

	virtual void	setTemplateParameterRedefined(std::shared_ptr<UML::Classification::ClassifierTemplateParameter> newTemplateParameter);
	virtual void	clearTemplateParameterRedefined(void);

	///
	/// @var useCase
	/// @description
	/// Attribute useCase has no special properties.
	///
	/// The set of UseCases for which this Classifier is the subject.
	///
	virtual const std::vector<std::shared_ptr<UML::UseCases::UseCase>> & 	getUseCase(void) const;

	virtual void	addUseCase(std::shared_ptr<UML::UseCases::UseCase> newUseCase);
	virtual void	removeUseCase(std::shared_ptr<UML::UseCases::UseCase> oldUseCase);
	virtual void	clearUseCase(void);


	///
	/// @method allFeatures
	/// @return std::vector<std::shared_ptr<UML::Classification::Feature>>
	/// @description
	///
	/// The query allFeatures() gives all of the Features in the namespace of the Classifier. In general, through mechanisms such as inheritance, this will be a larger set than feature.
	///
	virtual std::vector<std::shared_ptr<UML::Classification::Feature>>	allFeatures(void);

	///
	/// @method allParents
	/// @return std::vector<std::shared_ptr<UML::Classification::Classifier>>
	/// @description
	///
	/// The query allParents() gives all of the direct and indirect ancestors of a generalized Classifier.
	///
	virtual std::vector<std::shared_ptr<UML::Classification::Classifier>>	allParents(void);

	///
	/// @method conformsTo
	/// @return bool
	/// @param other : const std::shared_ptr<UML::CommonStructure::Type> &
	/// @description
	///
	/// The query conformsTo() gives true for a Classifier that defines a type that conforms to another. This is used, for example, in the specification of signature conformance for operations.
	///
	virtual bool	conformsTo(const std::shared_ptr<UML::CommonStructure::Type> & other);

	///
	/// @method general
	/// @return std::vector<std::shared_ptr<UML::Classification::Classifier>>
	/// @description
	///
	/// The general Classifiers are the ones referenced by the Generalization relationships.
	///
	virtual std::vector<std::shared_ptr<UML::Classification::Classifier>>	general(void);

	///
	/// @method hasVisibilityOf
	/// @return bool
	/// @param n : const std::shared_ptr<UML::CommonStructure::NamedElement> &
	/// @description
	///
	/// The query hasVisibilityOf() determines whether a NamedElement is visible in the classifier. Non-private members are visible. It is only called when the argument is something owned by a parent.
	///
	virtual bool	hasVisibilityOf(const std::shared_ptr<UML::CommonStructure::NamedElement> & n);

	///
	/// @method inherit
	/// @return std::vector<std::shared_ptr<UML::CommonStructure::NamedElement>>
	/// @param inhs : const std::vector<std::shared_ptr<UML::CommonStructure::NamedElement>> &
	/// @description
	///
	/// The query inherit() defines how to inherit a set of elements passed as its argument.  It excludes redefined elements from the result.
	///
	virtual std::vector<std::shared_ptr<UML::CommonStructure::NamedElement>>	inherit(const std::vector<std::shared_ptr<UML::CommonStructure::NamedElement>> & inhs);

	///
	/// @method inheritableMembers
	/// @return std::vector<std::shared_ptr<UML::CommonStructure::NamedElement>>
	/// @param c : const std::shared_ptr<UML::Classification::Classifier> &
	/// @description
	///
	/// The query inheritableMembers() gives all of the members of a Classifier that may be inherited in one of its descendants, subject to whatever visibility restrictions apply.
	///
	virtual std::vector<std::shared_ptr<UML::CommonStructure::NamedElement>>	inheritableMembers(const std::shared_ptr<UML::Classification::Classifier> & c);

	///
	/// @method inheritedMember
	/// @return std::vector<std::shared_ptr<UML::CommonStructure::NamedElement>>
	/// @description
	///
	/// The inheritedMember association is derived by inheriting the inheritable members of the parents.
	///
	virtual std::vector<std::shared_ptr<UML::CommonStructure::NamedElement>>	inheritedMember(void);

	///
	/// @method isTemplate
	/// @return bool
	/// @description
	///
	/// The query isTemplate() returns whether this Classifier is actually a template.
	///
	virtual bool	isTemplate(void);

	///
	/// @method maySpecializeType
	/// @return bool
	/// @param c : const std::shared_ptr<UML::Classification::Classifier> &
	/// @description
	///
	/// The query maySpecializeType() determines whether this classifier may have a generalization relationship to classifiers of the specified type. By default a classifier may specialize classifiers of the same or a more general type. It is intended to be redefined by classifiers that have different specialization constraints.
	///
	virtual bool	maySpecializeType(const std::shared_ptr<UML::Classification::Classifier> & c);

	///
	/// @method parents
	/// @return std::vector<std::shared_ptr<UML::Classification::Classifier>>
	/// @description
	///
	/// The query parents() gives all of the immediate ancestors of a generalized Classifier.
	///
	virtual std::vector<std::shared_ptr<UML::Classification::Classifier>>	parents(void);

	///
	/// @method directlyRealizedInterfaces
	/// @return std::vector<std::shared_ptr<UML::SimpleClassifiers::Interface>>
	/// @description
	///
	/// The Interfaces directly realized by this Classifier
	///
	virtual std::vector<std::shared_ptr<UML::SimpleClassifiers::Interface>>	directlyRealizedInterfaces(void);

	///
	/// @method directlyUsedInterfaces
	/// @return std::vector<std::shared_ptr<UML::SimpleClassifiers::Interface>>
	/// @description
	///
	/// The Interfaces directly used by this Classifier
	///
	virtual std::vector<std::shared_ptr<UML::SimpleClassifiers::Interface>>	directlyUsedInterfaces(void);

	///
	/// @method allRealizedInterfaces
	/// @return std::vector<std::shared_ptr<UML::SimpleClassifiers::Interface>>
	/// @description
	///
	/// The Interfaces realized by this Classifier and all of its generalizations
	///
	virtual std::vector<std::shared_ptr<UML::SimpleClassifiers::Interface>>	allRealizedInterfaces(void);

	///
	/// @method allUsedInterfaces
	/// @return std::vector<std::shared_ptr<UML::SimpleClassifiers::Interface>>
	/// @description
	///
	/// The Interfaces used by this Classifier and all of its generalizations
	///
	virtual std::vector<std::shared_ptr<UML::SimpleClassifiers::Interface>>	allUsedInterfaces(void);

	///
	/// @method isSubstitutableFor
	/// @return bool
	/// @param contract : const std::shared_ptr<UML::Classification::Classifier> &
	///
	virtual bool	isSubstitutableFor(const std::shared_ptr<UML::Classification::Classifier> & contract);

	///
	/// @method allAttributes
	/// @return std::vector<std::shared_ptr<UML::Classification::Property>>
	/// @description
	///
	/// The query allAttributes gives an ordered set of all owned and inherited attributes of the Classifier. All owned attributes appear before any inherited attributes, and the attributes inherited from any more specific parent Classifier appear before those of any more general parent Classifier. However, if the Classifier has multiple immediate parents, then the relative ordering of the sets of attributes from those parents is not defined.
	///
	virtual std::vector<std::shared_ptr<UML::Classification::Property>>	allAttributes(void);

	///
	/// @method allSlottableFeatures
	/// @return std::vector<std::shared_ptr<UML::Classification::StructuralFeature>>
	/// @description
	///
	/// All StructuralFeatures related to the Classifier that may have Slots, including direct attributes, inherited attributes, private attributes in generalizations, and memberEnds of Associations, but excluding redefined StructuralFeatures.
	///
	virtual std::vector<std::shared_ptr<UML::Classification::StructuralFeature>>	allSlottableFeatures(void);
};

} // Classification
} // UML

#endif // UML_CLASSIFICATION_CLASSIFIER
