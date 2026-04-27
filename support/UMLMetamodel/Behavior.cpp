///
/// @header UML::CommonBehavior::Behavior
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
/// @class Behavior
///
/// @description
///
/// Behavior is a specification of how its context BehavioredClassifier changes state over time. This specification may be either a definition of possible behavior execution or emergent behavior, or a selective illustration of an interesting subset of possible executions. The latter form is typically used for capturing examples, such as a trace of a particular execution.
///
/// Rule:  most_one_behavior
/// Description:
///	There may be at most one Behavior for a given pairing of BehavioredClassifier (as owner of the Behavior) and BehavioralFeature (as specification of the Behavior).
/// Body:
///	specification <> null implies _'context'.ownedBehavior->select(specification=self.specification)->size() = 1
///
/// Rule:  parameters_match
/// Description:
///	If a Behavior has a specification BehavioralFeature, then it must have the same number of ownedParameters as its specification. The Behavior Parameters must also "match" the BehavioralParameter Parameters, but the exact requirements for this matching are not formalized.
/// Body:
///	specification <> null implies ownedParameter->size() = specification.ownedParameter->size()
///
/// Rule:  feature_of_context_classifier
/// Description:
///	The specification BehavioralFeature must be a feature (possibly inherited) of the context BehavioredClassifier of the Behavior.
/// Body:
///	_'context'.feature->includes(specification)
///

#include <Behavior.h>

#include <BehavioredClassifier.h>
#include <Parameter.h>
#include <ParameterSet.h>
#include <BehavioralFeature.h>
#include <Constraint.h>
#include <Element.h>
#include <Behavior.h>

UML::CommonBehavior::Behavior::Behavior(void) :
  _isReentrant(false)
{
}

std::shared_ptr<UML::SimpleClassifiers::BehavioredClassifier> UML::CommonBehavior::Behavior::getContext(void) const
{
	return _context;
}

void UML::CommonBehavior::Behavior::setContext(std::shared_ptr<UML::SimpleClassifiers::BehavioredClassifier> newContext)
{
	_context	= newContext;

	addRedefinitionContext(newContext);
}

void UML::CommonBehavior::Behavior::clearContext(void)
{
	removeRedefinitionContext(_context);

	_context.reset();
}

bool UML::CommonBehavior::Behavior::getIsReentrant(void) const
{
	return _isReentrant;
}

void UML::CommonBehavior::Behavior::setIsReentrant(bool newIsReentrant)
{
	_isReentrant	= newIsReentrant;
}

void UML::CommonBehavior::Behavior::clearIsReentrant(void)
{
	_isReentrant	= false;
}

const std::vector<std::shared_ptr<UML::Classification::Parameter>> & UML::CommonBehavior::Behavior::getOwnedParameter(void) const
{
	return _ownedParameter;
}

void UML::CommonBehavior::Behavior::addOwnedParameter(std::shared_ptr<UML::Classification::Parameter> newOwnedParameter)
{
	for (std::vector<std::shared_ptr<UML::Classification::Parameter>>::iterator i = _ownedParameter.begin();
	  i != _ownedParameter.end();
	  i++)
		if (*i == newOwnedParameter)
			return;

	_ownedParameter.push_back(newOwnedParameter);

	addOwnedMember(newOwnedParameter);
}

void UML::CommonBehavior::Behavior::removeOwnedParameter(std::shared_ptr<UML::Classification::Parameter> oldOwnedParameter)
{
	removeOwnedMember(oldOwnedParameter);

	for (std::vector<std::shared_ptr<UML::Classification::Parameter>>::iterator i = _ownedParameter.begin();
	  i != _ownedParameter.end();
	  i++)
		if (*i == oldOwnedParameter)
		{
			_ownedParameter.erase(i);
			return;
		}
}

void UML::CommonBehavior::Behavior::clearOwnedParameter(void)
{
	for (std::vector<std::shared_ptr<UML::Classification::Parameter>>::iterator i = _ownedParameter.begin();
	  i != _ownedParameter.end();
	  i++)
	{
		removeOwnedMember(*i);
	}

	_ownedParameter.clear();
}

const std::vector<std::shared_ptr<UML::Classification::ParameterSet>> & UML::CommonBehavior::Behavior::getOwnedParameterSet(void) const
{
	return _ownedParameterSet;
}

void UML::CommonBehavior::Behavior::addOwnedParameterSet(std::shared_ptr<UML::Classification::ParameterSet> newOwnedParameterSet)
{
	for (std::vector<std::shared_ptr<UML::Classification::ParameterSet>>::iterator i = _ownedParameterSet.begin();
	  i != _ownedParameterSet.end();
	  i++)
		if (*i == newOwnedParameterSet)
			return;

	_ownedParameterSet.push_back(newOwnedParameterSet);

	addOwnedMember(newOwnedParameterSet);
}

void UML::CommonBehavior::Behavior::removeOwnedParameterSet(std::shared_ptr<UML::Classification::ParameterSet> oldOwnedParameterSet)
{
	removeOwnedMember(oldOwnedParameterSet);

	for (std::vector<std::shared_ptr<UML::Classification::ParameterSet>>::iterator i = _ownedParameterSet.begin();
	  i != _ownedParameterSet.end();
	  i++)
		if (*i == oldOwnedParameterSet)
		{
			_ownedParameterSet.erase(i);
			return;
		}
}

void UML::CommonBehavior::Behavior::clearOwnedParameterSet(void)
{
	for (std::vector<std::shared_ptr<UML::Classification::ParameterSet>>::iterator i = _ownedParameterSet.begin();
	  i != _ownedParameterSet.end();
	  i++)
	{
		removeOwnedMember(*i);
	}

	_ownedParameterSet.clear();
}

const std::vector<std::shared_ptr<UML::CommonStructure::Constraint>> & UML::CommonBehavior::Behavior::getPostcondition(void) const
{
	return _postcondition;
}

void UML::CommonBehavior::Behavior::addPostcondition(std::shared_ptr<UML::CommonStructure::Constraint> newPostcondition)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::Constraint>>::iterator i = _postcondition.begin();
	  i != _postcondition.end();
	  i++)
		if (*i == newPostcondition)
			return;

	_postcondition.push_back(newPostcondition);

	addOwnedRule(newPostcondition);
}

void UML::CommonBehavior::Behavior::removePostcondition(std::shared_ptr<UML::CommonStructure::Constraint> oldPostcondition)
{
	removeOwnedRule(oldPostcondition);

	for (std::vector<std::shared_ptr<UML::CommonStructure::Constraint>>::iterator i = _postcondition.begin();
	  i != _postcondition.end();
	  i++)
		if (*i == oldPostcondition)
		{
			_postcondition.erase(i);
			return;
		}
}

void UML::CommonBehavior::Behavior::clearPostcondition(void)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::Constraint>>::iterator i = _postcondition.begin();
	  i != _postcondition.end();
	  i++)
	{
		removeOwnedRule(*i);
	}

	_postcondition.clear();
}

const std::vector<std::shared_ptr<UML::CommonStructure::Constraint>> & UML::CommonBehavior::Behavior::getPrecondition(void) const
{
	return _precondition;
}

void UML::CommonBehavior::Behavior::addPrecondition(std::shared_ptr<UML::CommonStructure::Constraint> newPrecondition)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::Constraint>>::iterator i = _precondition.begin();
	  i != _precondition.end();
	  i++)
		if (*i == newPrecondition)
			return;

	_precondition.push_back(newPrecondition);

	addOwnedRule(newPrecondition);
}

void UML::CommonBehavior::Behavior::removePrecondition(std::shared_ptr<UML::CommonStructure::Constraint> oldPrecondition)
{
	removeOwnedRule(oldPrecondition);

	for (std::vector<std::shared_ptr<UML::CommonStructure::Constraint>>::iterator i = _precondition.begin();
	  i != _precondition.end();
	  i++)
		if (*i == oldPrecondition)
		{
			_precondition.erase(i);
			return;
		}
}

void UML::CommonBehavior::Behavior::clearPrecondition(void)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::Constraint>>::iterator i = _precondition.begin();
	  i != _precondition.end();
	  i++)
	{
		removeOwnedRule(*i);
	}

	_precondition.clear();
}

std::shared_ptr<UML::Classification::BehavioralFeature> UML::CommonBehavior::Behavior::getSpecification(void) const
{
	return _specification;
}

void UML::CommonBehavior::Behavior::setSpecification(std::shared_ptr<UML::Classification::BehavioralFeature> newSpecification)
{
	_specification	= newSpecification;
}

void UML::CommonBehavior::Behavior::clearSpecification(void)
{
	_specification.reset();
}

const std::vector<std::shared_ptr<UML::CommonBehavior::Behavior>> & UML::CommonBehavior::Behavior::getRedefinedBehavior(void) const
{
	return _redefinedBehavior;
}

void UML::CommonBehavior::Behavior::addRedefinedBehavior(std::shared_ptr<UML::CommonBehavior::Behavior> newRedefinedBehavior)
{
	for (std::vector<std::shared_ptr<UML::CommonBehavior::Behavior>>::iterator i = _redefinedBehavior.begin();
	  i != _redefinedBehavior.end();
	  i++)
		if (*i == newRedefinedBehavior)
			return;

	_redefinedBehavior.push_back(newRedefinedBehavior);

	addRedefinedClassifier(newRedefinedBehavior);
}

void UML::CommonBehavior::Behavior::removeRedefinedBehavior(std::shared_ptr<UML::CommonBehavior::Behavior> oldRedefinedBehavior)
{
	removeRedefinedClassifier(oldRedefinedBehavior);

	for (std::vector<std::shared_ptr<UML::CommonBehavior::Behavior>>::iterator i = _redefinedBehavior.begin();
	  i != _redefinedBehavior.end();
	  i++)
		if (*i == oldRedefinedBehavior)
		{
			_redefinedBehavior.erase(i);
			return;
		}
}

void UML::CommonBehavior::Behavior::clearRedefinedBehavior(void)
{
	for (std::vector<std::shared_ptr<UML::CommonBehavior::Behavior>>::iterator i = _redefinedBehavior.begin();
	  i != _redefinedBehavior.end();
	  i++)
	{
		removeRedefinedClassifier(*i);
	}

	_redefinedBehavior.clear();
}

std::shared_ptr<UML::SimpleClassifiers::BehavioredClassifier> UML::CommonBehavior::Behavior::context(void)
{
	//
	// Behavior:
	//	result = (if nestingClass <> null then
	//	      null
	//	  else
	//	      let b:BehavioredClassifier = self.behavioredClassifier(self.owner) in
	//	      if b.oclIsKindOf(Behavior) and b.oclAsType(Behavior)._'context' <> null then 
	//	          b.oclAsType(Behavior)._'context'
	//	      else 
	//	          b 
	//	      endif
	//	  endif
	//	          )
	//
	return std::shared_ptr<UML::SimpleClassifiers::BehavioredClassifier>();
}

std::shared_ptr<UML::SimpleClassifiers::BehavioredClassifier> UML::CommonBehavior::Behavior::behavioredClassifier(const std::shared_ptr<UML::CommonStructure::Element> & from)
{
	//
	// Precondition:
	//	if from.oclIsKindOf(BehavioredClassifier) then
	//	      from.oclAsType(BehavioredClassifier)
	//	  else if from.owner = null then
	//	      null
	//	  else
	//	      self.behavioredClassifier(from.owner)
	//	  endif
	//	  endif
	//	      
	//
	//
	// Behavior:
	//	if from.oclIsKindOf(BehavioredClassifier) then
	//	      from.oclAsType(BehavioredClassifier)
	//	  else if from.owner = null then
	//	      null
	//	  else
	//	      self.behavioredClassifier(from.owner)
	//	  endif
	//	  endif
	//	      
	//
	return std::shared_ptr<UML::SimpleClassifiers::BehavioredClassifier>();
}

std::vector<std::shared_ptr<UML::Classification::Parameter>> UML::CommonBehavior::Behavior::inputParameters(void)
{
	//
	// Behavior:
	//	result = (ownedParameter->select(direction=ParameterDirectionKind::_'in' or direction=ParameterDirectionKind::inout))
	//
	return std::vector<std::shared_ptr<UML::Classification::Parameter>>();
}

std::vector<std::shared_ptr<UML::Classification::Parameter>> UML::CommonBehavior::Behavior::outputParameters(void)
{
	//
	// Behavior:
	//	result = (ownedParameter->select(direction=ParameterDirectionKind::out or direction=ParameterDirectionKind::inout or direction=ParameterDirectionKind::return))
	//
	return std::vector<std::shared_ptr<UML::Classification::Parameter>>();
}
