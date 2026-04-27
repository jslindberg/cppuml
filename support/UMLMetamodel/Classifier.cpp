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

#include <Classifier.h>

#include <Property.h>
#include <Feature.h>
#include <Classifier.h>
#include <Generalization.h>
#include <RedefinableTemplateSignature.h>
#include <GeneralizationSet.h>
#include <Substitution.h>
#include <ClassifierTemplateParameter.h>
#include <StructuralFeature.h>
#include <CollaborationUse.h>
#include <NamedElement.h>
#include <Type.h>
#include <UseCase.h>
#include <Interface.h>

UML::Classification::Classifier::Classifier(void) :
  _isAbstract(false),
  _isFinalSpecialization(false)
{
}

const std::vector<std::shared_ptr<UML::Classification::Property>> & UML::Classification::Classifier::getAttribute(void) const
{
	return _attribute;
}

void UML::Classification::Classifier::addAttribute(std::shared_ptr<UML::Classification::Property> newAttribute)
{
	for (std::vector<std::shared_ptr<UML::Classification::Property>>::iterator i = _attribute.begin();
	  i != _attribute.end();
	  i++)
		if (*i == newAttribute)
			return;

	_attribute.push_back(newAttribute);

	addFeature(newAttribute);
	// Attribute Attribute subsets the unnavigable association redefinableElement
}

void UML::Classification::Classifier::removeAttribute(std::shared_ptr<UML::Classification::Property> oldAttribute)
{
	removeFeature(oldAttribute);
	// Attribute Attribute subsets the unnavigable association redefinableElement

	for (std::vector<std::shared_ptr<UML::Classification::Property>>::iterator i = _attribute.begin();
	  i != _attribute.end();
	  i++)
		if (*i == oldAttribute)
		{
			_attribute.erase(i);
			return;
		}
}

void UML::Classification::Classifier::clearAttribute(void)
{
	for (std::vector<std::shared_ptr<UML::Classification::Property>>::iterator i = _attribute.begin();
	  i != _attribute.end();
	  i++)
	{
		removeFeature(*i);
		// Attribute Attribute subsets the unnavigable association redefinableElement
	}

	_attribute.clear();
}

const std::vector<std::shared_ptr<UML::StructuredClassifiers::CollaborationUse>> & UML::Classification::Classifier::getCollaborationUse(void) const
{
	return _collaborationUse;
}

void UML::Classification::Classifier::addCollaborationUse(std::shared_ptr<UML::StructuredClassifiers::CollaborationUse> newCollaborationUse)
{
	for (std::vector<std::shared_ptr<UML::StructuredClassifiers::CollaborationUse>>::iterator i = _collaborationUse.begin();
	  i != _collaborationUse.end();
	  i++)
		if (*i == newCollaborationUse)
			return;

	_collaborationUse.push_back(newCollaborationUse);

	addOwnedElement(newCollaborationUse);
}

void UML::Classification::Classifier::removeCollaborationUse(std::shared_ptr<UML::StructuredClassifiers::CollaborationUse> oldCollaborationUse)
{
	removeOwnedElement(oldCollaborationUse);

	for (std::vector<std::shared_ptr<UML::StructuredClassifiers::CollaborationUse>>::iterator i = _collaborationUse.begin();
	  i != _collaborationUse.end();
	  i++)
		if (*i == oldCollaborationUse)
		{
			_collaborationUse.erase(i);
			return;
		}
}

void UML::Classification::Classifier::clearCollaborationUse(void)
{
	for (std::vector<std::shared_ptr<UML::StructuredClassifiers::CollaborationUse>>::iterator i = _collaborationUse.begin();
	  i != _collaborationUse.end();
	  i++)
	{
		removeOwnedElement(*i);
	}

	_collaborationUse.clear();
}

const std::vector<std::shared_ptr<UML::Classification::Feature>> & UML::Classification::Classifier::getFeature(void) const
{
	return _feature;
}

void UML::Classification::Classifier::addFeature(std::shared_ptr<UML::Classification::Feature> newFeature)
{
	for (std::vector<std::shared_ptr<UML::Classification::Feature>>::iterator i = _feature.begin();
	  i != _feature.end();
	  i++)
		if (*i == newFeature)
			return;

	_feature.push_back(newFeature);

	addMember(newFeature);
}

void UML::Classification::Classifier::removeFeature(std::shared_ptr<UML::Classification::Feature> oldFeature)
{
	removeMember(oldFeature);

	for (std::vector<std::shared_ptr<UML::Classification::Feature>>::iterator i = _feature.begin();
	  i != _feature.end();
	  i++)
		if (*i == oldFeature)
		{
			_feature.erase(i);
			return;
		}
}

void UML::Classification::Classifier::clearFeature(void)
{
	for (std::vector<std::shared_ptr<UML::Classification::Feature>>::iterator i = _feature.begin();
	  i != _feature.end();
	  i++)
	{
		removeMember(*i);
	}

	_feature.clear();
}

const std::vector<std::shared_ptr<UML::Classification::Classifier>> & UML::Classification::Classifier::getGeneral(void) const
{
	return _general;
}

void UML::Classification::Classifier::addGeneral(std::shared_ptr<UML::Classification::Classifier> newGeneral)
{
	for (std::vector<std::shared_ptr<UML::Classification::Classifier>>::iterator i = _general.begin();
	  i != _general.end();
	  i++)
		if (*i == newGeneral)
			return;

	_general.push_back(newGeneral);
}

void UML::Classification::Classifier::removeGeneral(std::shared_ptr<UML::Classification::Classifier> oldGeneral)
{
	for (std::vector<std::shared_ptr<UML::Classification::Classifier>>::iterator i = _general.begin();
	  i != _general.end();
	  i++)
		if (*i == oldGeneral)
		{
			_general.erase(i);
			return;
		}
}

void UML::Classification::Classifier::clearGeneral(void)
{
	_general.clear();
}

const std::vector<std::shared_ptr<UML::Classification::Generalization>> & UML::Classification::Classifier::getGeneralization(void) const
{
	return _generalization;
}

void UML::Classification::Classifier::addGeneralization(std::shared_ptr<UML::Classification::Generalization> newGeneralization)
{
	for (std::vector<std::shared_ptr<UML::Classification::Generalization>>::iterator i = _generalization.begin();
	  i != _generalization.end();
	  i++)
		if (*i == newGeneralization)
			return;

	_generalization.push_back(newGeneralization);

	addOwnedElement(newGeneralization);
	// Attribute Generalization subsets the unnavigable association directedRelationship
}

void UML::Classification::Classifier::removeGeneralization(std::shared_ptr<UML::Classification::Generalization> oldGeneralization)
{
	removeOwnedElement(oldGeneralization);
	// Attribute Generalization subsets the unnavigable association directedRelationship

	for (std::vector<std::shared_ptr<UML::Classification::Generalization>>::iterator i = _generalization.begin();
	  i != _generalization.end();
	  i++)
		if (*i == oldGeneralization)
		{
			_generalization.erase(i);
			return;
		}
}

void UML::Classification::Classifier::clearGeneralization(void)
{
	for (std::vector<std::shared_ptr<UML::Classification::Generalization>>::iterator i = _generalization.begin();
	  i != _generalization.end();
	  i++)
	{
		removeOwnedElement(*i);
		// Attribute Generalization subsets the unnavigable association directedRelationship
	}

	_generalization.clear();
}

const std::vector<std::shared_ptr<UML::CommonStructure::NamedElement>> & UML::Classification::Classifier::getInheritedMember(void) const
{
	return _inheritedMember;
}

void UML::Classification::Classifier::addInheritedMember(std::shared_ptr<UML::CommonStructure::NamedElement> newInheritedMember)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::NamedElement>>::iterator i = _inheritedMember.begin();
	  i != _inheritedMember.end();
	  i++)
		if (*i == newInheritedMember)
			return;

	_inheritedMember.push_back(newInheritedMember);

	addMember(newInheritedMember);
}

void UML::Classification::Classifier::removeInheritedMember(std::shared_ptr<UML::CommonStructure::NamedElement> oldInheritedMember)
{
	removeMember(oldInheritedMember);

	for (std::vector<std::shared_ptr<UML::CommonStructure::NamedElement>>::iterator i = _inheritedMember.begin();
	  i != _inheritedMember.end();
	  i++)
		if (*i == oldInheritedMember)
		{
			_inheritedMember.erase(i);
			return;
		}
}

void UML::Classification::Classifier::clearInheritedMember(void)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::NamedElement>>::iterator i = _inheritedMember.begin();
	  i != _inheritedMember.end();
	  i++)
	{
		removeMember(*i);
	}

	_inheritedMember.clear();
}

bool UML::Classification::Classifier::getIsAbstract(void) const
{
	return _isAbstract;
}

void UML::Classification::Classifier::setIsAbstract(bool newIsAbstract)
{
	_isAbstract	= newIsAbstract;
}

void UML::Classification::Classifier::clearIsAbstract(void)
{
	_isAbstract	= false;
}

bool UML::Classification::Classifier::getIsFinalSpecialization(void) const
{
	return _isFinalSpecialization;
}

void UML::Classification::Classifier::setIsFinalSpecialization(bool newIsFinalSpecialization)
{
	_isFinalSpecialization	= newIsFinalSpecialization;
}

void UML::Classification::Classifier::clearIsFinalSpecialization(void)
{
	_isFinalSpecialization	= false;
}

std::shared_ptr<UML::Classification::RedefinableTemplateSignature> UML::Classification::Classifier::getOwnedTemplateSignatureRedefined(void) const
{
	return std::dynamic_pointer_cast<UML::Classification::RedefinableTemplateSignature>(getOwnedTemplateSignature());
}

void UML::Classification::Classifier::setOwnedTemplateSignatureRedefined(std::shared_ptr<UML::Classification::RedefinableTemplateSignature> newOwnedTemplateSignature)
{
	UML::CommonStructure::TemplateableElement::setOwnedTemplateSignature(newOwnedTemplateSignature);
}

void UML::Classification::Classifier::clearOwnedTemplateSignatureRedefined(void)
{
	UML::CommonStructure::TemplateableElement::clearOwnedTemplateSignature();
}

const std::vector<std::shared_ptr<UML::UseCases::UseCase>> & UML::Classification::Classifier::getOwnedUseCase(void) const
{
	return _ownedUseCase;
}

void UML::Classification::Classifier::addOwnedUseCase(std::shared_ptr<UML::UseCases::UseCase> newOwnedUseCase)
{
	for (std::vector<std::shared_ptr<UML::UseCases::UseCase>>::iterator i = _ownedUseCase.begin();
	  i != _ownedUseCase.end();
	  i++)
		if (*i == newOwnedUseCase)
			return;

	_ownedUseCase.push_back(newOwnedUseCase);

	addOwnedMember(newOwnedUseCase);
}

void UML::Classification::Classifier::removeOwnedUseCase(std::shared_ptr<UML::UseCases::UseCase> oldOwnedUseCase)
{
	removeOwnedMember(oldOwnedUseCase);

	for (std::vector<std::shared_ptr<UML::UseCases::UseCase>>::iterator i = _ownedUseCase.begin();
	  i != _ownedUseCase.end();
	  i++)
		if (*i == oldOwnedUseCase)
		{
			_ownedUseCase.erase(i);
			return;
		}
}

void UML::Classification::Classifier::clearOwnedUseCase(void)
{
	for (std::vector<std::shared_ptr<UML::UseCases::UseCase>>::iterator i = _ownedUseCase.begin();
	  i != _ownedUseCase.end();
	  i++)
	{
		removeOwnedMember(*i);
	}

	_ownedUseCase.clear();
}

const std::vector<std::shared_ptr<UML::Classification::GeneralizationSet>> & UML::Classification::Classifier::getPowertypeExtent(void) const
{
	return _powertypeExtent;
}

void UML::Classification::Classifier::addPowertypeExtent(std::shared_ptr<UML::Classification::GeneralizationSet> newPowertypeExtent)
{
	for (std::vector<std::shared_ptr<UML::Classification::GeneralizationSet>>::iterator i = _powertypeExtent.begin();
	  i != _powertypeExtent.end();
	  i++)
		if (*i == newPowertypeExtent)
			return;

	_powertypeExtent.push_back(newPowertypeExtent);
}

void UML::Classification::Classifier::removePowertypeExtent(std::shared_ptr<UML::Classification::GeneralizationSet> oldPowertypeExtent)
{
	for (std::vector<std::shared_ptr<UML::Classification::GeneralizationSet>>::iterator i = _powertypeExtent.begin();
	  i != _powertypeExtent.end();
	  i++)
		if (*i == oldPowertypeExtent)
		{
			_powertypeExtent.erase(i);
			return;
		}
}

void UML::Classification::Classifier::clearPowertypeExtent(void)
{
	_powertypeExtent.clear();
}

const std::vector<std::shared_ptr<UML::Classification::Classifier>> & UML::Classification::Classifier::getRedefinedClassifier(void) const
{
	return _redefinedClassifier;
}

void UML::Classification::Classifier::addRedefinedClassifier(std::shared_ptr<UML::Classification::Classifier> newRedefinedClassifier)
{
	for (std::vector<std::shared_ptr<UML::Classification::Classifier>>::iterator i = _redefinedClassifier.begin();
	  i != _redefinedClassifier.end();
	  i++)
		if (*i == newRedefinedClassifier)
			return;

	_redefinedClassifier.push_back(newRedefinedClassifier);

	addRedefinedElement(newRedefinedClassifier);
}

void UML::Classification::Classifier::removeRedefinedClassifier(std::shared_ptr<UML::Classification::Classifier> oldRedefinedClassifier)
{
	removeRedefinedElement(oldRedefinedClassifier);

	for (std::vector<std::shared_ptr<UML::Classification::Classifier>>::iterator i = _redefinedClassifier.begin();
	  i != _redefinedClassifier.end();
	  i++)
		if (*i == oldRedefinedClassifier)
		{
			_redefinedClassifier.erase(i);
			return;
		}
}

void UML::Classification::Classifier::clearRedefinedClassifier(void)
{
	for (std::vector<std::shared_ptr<UML::Classification::Classifier>>::iterator i = _redefinedClassifier.begin();
	  i != _redefinedClassifier.end();
	  i++)
	{
		removeRedefinedElement(*i);
	}

	_redefinedClassifier.clear();
}

std::shared_ptr<UML::StructuredClassifiers::CollaborationUse> UML::Classification::Classifier::getRepresentation(void) const
{
	return _representation;
}

void UML::Classification::Classifier::setRepresentation(std::shared_ptr<UML::StructuredClassifiers::CollaborationUse> newRepresentation)
{
	_representation	= newRepresentation;

	addCollaborationUse(newRepresentation);
}

void UML::Classification::Classifier::clearRepresentation(void)
{
	removeCollaborationUse(_representation);

	_representation.reset();
}

const std::vector<std::shared_ptr<UML::Classification::Substitution>> & UML::Classification::Classifier::getSubstitution(void) const
{
	return _substitution;
}

void UML::Classification::Classifier::addSubstitution(std::shared_ptr<UML::Classification::Substitution> newSubstitution)
{
	for (std::vector<std::shared_ptr<UML::Classification::Substitution>>::iterator i = _substitution.begin();
	  i != _substitution.end();
	  i++)
		if (*i == newSubstitution)
			return;

	_substitution.push_back(newSubstitution);

	addOwnedElement(newSubstitution);
	addClientDependency(newSubstitution);
}

void UML::Classification::Classifier::removeSubstitution(std::shared_ptr<UML::Classification::Substitution> oldSubstitution)
{
	removeOwnedElement(oldSubstitution);
	removeClientDependency(oldSubstitution);

	for (std::vector<std::shared_ptr<UML::Classification::Substitution>>::iterator i = _substitution.begin();
	  i != _substitution.end();
	  i++)
		if (*i == oldSubstitution)
		{
			_substitution.erase(i);
			return;
		}
}

void UML::Classification::Classifier::clearSubstitution(void)
{
	for (std::vector<std::shared_ptr<UML::Classification::Substitution>>::iterator i = _substitution.begin();
	  i != _substitution.end();
	  i++)
	{
		removeOwnedElement(*i);
		removeClientDependency(*i);
	}

	_substitution.clear();
}

std::shared_ptr<UML::Classification::ClassifierTemplateParameter> UML::Classification::Classifier::getTemplateParameterRedefined(void) const
{
	return std::dynamic_pointer_cast<UML::Classification::ClassifierTemplateParameter>(getTemplateParameter());
}

void UML::Classification::Classifier::setTemplateParameterRedefined(std::shared_ptr<UML::Classification::ClassifierTemplateParameter> newTemplateParameter)
{
	UML::CommonStructure::ParameterableElement::setTemplateParameter(newTemplateParameter);
}

void UML::Classification::Classifier::clearTemplateParameterRedefined(void)
{
	UML::CommonStructure::ParameterableElement::clearTemplateParameter();
}

const std::vector<std::shared_ptr<UML::UseCases::UseCase>> & UML::Classification::Classifier::getUseCase(void) const
{
	return _useCase;
}

void UML::Classification::Classifier::addUseCase(std::shared_ptr<UML::UseCases::UseCase> newUseCase)
{
	for (std::vector<std::shared_ptr<UML::UseCases::UseCase>>::iterator i = _useCase.begin();
	  i != _useCase.end();
	  i++)
		if (*i == newUseCase)
			return;

	_useCase.push_back(newUseCase);
}

void UML::Classification::Classifier::removeUseCase(std::shared_ptr<UML::UseCases::UseCase> oldUseCase)
{
	for (std::vector<std::shared_ptr<UML::UseCases::UseCase>>::iterator i = _useCase.begin();
	  i != _useCase.end();
	  i++)
		if (*i == oldUseCase)
		{
			_useCase.erase(i);
			return;
		}
}

void UML::Classification::Classifier::clearUseCase(void)
{
	_useCase.clear();
}

std::vector<std::shared_ptr<UML::Classification::Feature>> UML::Classification::Classifier::allFeatures(void)
{
	//
	// Behavior:
	//	result = (member->select(oclIsKindOf(Feature))->collect(oclAsType(Feature))->asSet())
	//
	return std::vector<std::shared_ptr<UML::Classification::Feature>>();
}

std::vector<std::shared_ptr<UML::Classification::Classifier>> UML::Classification::Classifier::allParents(void)
{
	//
	// Behavior:
	//	result = (parents()->union(parents()->collect(allParents())->asSet()))
	//
	return std::vector<std::shared_ptr<UML::Classification::Classifier>>();
}

bool UML::Classification::Classifier::conformsTo(const std::shared_ptr<UML::CommonStructure::Type> & other)
{
	//
	// Behavior:
	//	result = (if other.oclIsKindOf(Classifier) then
	//	    let otherClassifier : Classifier = other.oclAsType(Classifier) in
	//	      self = otherClassifier or allParents()->includes(otherClassifier)
	//	  else
	//	    false
	//	  endif)
	//
	return 0;
}

std::vector<std::shared_ptr<UML::Classification::Classifier>> UML::Classification::Classifier::general(void)
{
	//
	// Behavior:
	//	result = (parents())
	//
	return std::vector<std::shared_ptr<UML::Classification::Classifier>>();
}

bool UML::Classification::Classifier::hasVisibilityOf(const std::shared_ptr<UML::CommonStructure::NamedElement> & n)
{
	//
	// Precondition:
	//	allParents()->including(self)->collect(member)->includes(n)
	//
	//
	// Behavior:
	//	allParents()->including(self)->collect(member)->includes(n)
	//
	//
	// Behavior:
	//	result = (n.visibility <> VisibilityKind::private)
	//
	return 0;
}

std::vector<std::shared_ptr<UML::CommonStructure::NamedElement>> UML::Classification::Classifier::inherit(const std::vector<std::shared_ptr<UML::CommonStructure::NamedElement>> & inhs)
{
	//
	// Behavior:
	//	result = (inhs->reject(inh |
	//	    inh.oclIsKindOf(RedefinableElement) and
	//	    ownedMember->select(oclIsKindOf(RedefinableElement))->
	//	      select(redefinedElement->includes(inh.oclAsType(RedefinableElement)))
	//	         ->notEmpty()))
	//
	return std::vector<std::shared_ptr<UML::CommonStructure::NamedElement>>();
}

std::vector<std::shared_ptr<UML::CommonStructure::NamedElement>> UML::Classification::Classifier::inheritableMembers(const std::shared_ptr<UML::Classification::Classifier> & c)
{
	//
	// Precondition:
	//	c.allParents()->includes(self)
	//
	//
	// Behavior:
	//	c.allParents()->includes(self)
	//
	//
	// Behavior:
	//	result = (member->select(m | c.hasVisibilityOf(m)))
	//
	return std::vector<std::shared_ptr<UML::CommonStructure::NamedElement>>();
}

std::vector<std::shared_ptr<UML::CommonStructure::NamedElement>> UML::Classification::Classifier::inheritedMember(void)
{
	//
	// Behavior:
	//	result = (inherit(parents()->collect(inheritableMembers(self))->asSet()))
	//
	return std::vector<std::shared_ptr<UML::CommonStructure::NamedElement>>();
}

bool UML::Classification::Classifier::isTemplate(void)
{
	//
	// Behavior:
	//	result = (ownedTemplateSignature <> null or general->exists(g | g.isTemplate()))
	//
	return 0;
}

bool UML::Classification::Classifier::maySpecializeType(const std::shared_ptr<UML::Classification::Classifier> & c)
{
	//
	// Behavior:
	//	result = (self.oclIsKindOf(c.oclType()))
	//
	return 0;
}

std::vector<std::shared_ptr<UML::Classification::Classifier>> UML::Classification::Classifier::parents(void)
{
	//
	// Behavior:
	//	result = (generalization.general->asSet())
	//
	return std::vector<std::shared_ptr<UML::Classification::Classifier>>();
}

std::vector<std::shared_ptr<UML::SimpleClassifiers::Interface>> UML::Classification::Classifier::directlyRealizedInterfaces(void)
{
	//
	// Behavior:
	//	result = ((clientDependency->
	//	    select(oclIsKindOf(Realization) and supplier->forAll(oclIsKindOf(Interface))))->
	//	        collect(supplier.oclAsType(Interface))->asSet())
	//
	return std::vector<std::shared_ptr<UML::SimpleClassifiers::Interface>>();
}

std::vector<std::shared_ptr<UML::SimpleClassifiers::Interface>> UML::Classification::Classifier::directlyUsedInterfaces(void)
{
	//
	// Behavior:
	//	result = ((supplierDependency->
	//	    select(oclIsKindOf(Usage) and client->forAll(oclIsKindOf(Interface))))->
	//	      collect(client.oclAsType(Interface))->asSet())
	//
	return std::vector<std::shared_ptr<UML::SimpleClassifiers::Interface>>();
}

std::vector<std::shared_ptr<UML::SimpleClassifiers::Interface>> UML::Classification::Classifier::allRealizedInterfaces(void)
{
	//
	// Behavior:
	//	result = (directlyRealizedInterfaces()->union(self.allParents()->collect(directlyRealizedInterfaces()))->asSet())
	//
	return std::vector<std::shared_ptr<UML::SimpleClassifiers::Interface>>();
}

std::vector<std::shared_ptr<UML::SimpleClassifiers::Interface>> UML::Classification::Classifier::allUsedInterfaces(void)
{
	//
	// Behavior:
	//	result = (directlyUsedInterfaces()->union(self.allParents()->collect(directlyUsedInterfaces()))->asSet())
	//
	return std::vector<std::shared_ptr<UML::SimpleClassifiers::Interface>>();
}

bool UML::Classification::Classifier::isSubstitutableFor(const std::shared_ptr<UML::Classification::Classifier> & contract)
{
	//
	// Behavior:
	//	result = (substitution.contract->includes(contract))
	//
	return 0;
}

std::vector<std::shared_ptr<UML::Classification::Property>> UML::Classification::Classifier::allAttributes(void)
{
	//
	// Behavior:
	//	result = (attribute->asSequence()->union(parents()->asSequence().allAttributes())->select(p | member->includes(p))->asOrderedSet())
	//
	return std::vector<std::shared_ptr<UML::Classification::Property>>();
}

std::vector<std::shared_ptr<UML::Classification::StructuralFeature>> UML::Classification::Classifier::allSlottableFeatures(void)
{
	//
	// Behavior:
	//	result = (member->select(oclIsKindOf(StructuralFeature))->
	//	    collect(oclAsType(StructuralFeature))->
	//	     union(self.inherit(self.allParents()->collect(p | p.attribute)->asSet())->
	//	       collect(oclAsType(StructuralFeature)))->asSet())
	//
	return std::vector<std::shared_ptr<UML::Classification::StructuralFeature>>();
}
