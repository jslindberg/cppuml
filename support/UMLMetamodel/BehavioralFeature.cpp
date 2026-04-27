///
/// @header UML::Classification::BehavioralFeature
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
/// @class BehavioralFeature
///
/// @description
///
/// A BehavioralFeature is a feature of a Classifier that specifies an aspect of the behavior of its instances.  A BehavioralFeature is implemented (realized) by a Behavior. A BehavioralFeature specifies that a Classifier will respond to a designated request by invoking its implementing method.
///
/// Rule:  abstract_no_method
/// Description:
///	When isAbstract is true there are no methods.
/// Body:
///	isAbstract implies method->isEmpty()
///

#include <BehavioralFeature.h>

#include <Behavior.h>
#include <Parameter.h>
#include <ParameterSet.h>
#include <Type.h>
#include <NamedElement.h>
#include <Namespace.h>

UML::Classification::BehavioralFeature::BehavioralFeature(void) :
  _concurrency(SEQUENTIAL),
  _isAbstract(false)
{
}

UML::Classification::CallConcurrencyKind UML::Classification::BehavioralFeature::getConcurrency(void) const
{
	return _concurrency;
}

void UML::Classification::BehavioralFeature::setConcurrency(CallConcurrencyKind newConcurrency)
{
	_concurrency	= newConcurrency;
}

bool UML::Classification::BehavioralFeature::getIsAbstract(void) const
{
	return _isAbstract;
}

void UML::Classification::BehavioralFeature::setIsAbstract(bool newIsAbstract)
{
	_isAbstract	= newIsAbstract;
}

void UML::Classification::BehavioralFeature::clearIsAbstract(void)
{
	_isAbstract	= false;
}

const std::vector<std::shared_ptr<UML::CommonBehavior::Behavior>> & UML::Classification::BehavioralFeature::getMethod(void) const
{
	return _method;
}

void UML::Classification::BehavioralFeature::addMethod(std::shared_ptr<UML::CommonBehavior::Behavior> newMethod)
{
	for (std::vector<std::shared_ptr<UML::CommonBehavior::Behavior>>::iterator i = _method.begin();
	  i != _method.end();
	  i++)
		if (*i == newMethod)
			return;

	_method.push_back(newMethod);
}

void UML::Classification::BehavioralFeature::removeMethod(std::shared_ptr<UML::CommonBehavior::Behavior> oldMethod)
{
	for (std::vector<std::shared_ptr<UML::CommonBehavior::Behavior>>::iterator i = _method.begin();
	  i != _method.end();
	  i++)
		if (*i == oldMethod)
		{
			_method.erase(i);
			return;
		}
}

void UML::Classification::BehavioralFeature::clearMethod(void)
{
	_method.clear();
}

const std::vector<std::shared_ptr<UML::Classification::Parameter>> & UML::Classification::BehavioralFeature::getOwnedParameter(void) const
{
	return _ownedParameter;
}

void UML::Classification::BehavioralFeature::addOwnedParameter(std::shared_ptr<UML::Classification::Parameter> newOwnedParameter)
{
	for (std::vector<std::shared_ptr<UML::Classification::Parameter>>::iterator i = _ownedParameter.begin();
	  i != _ownedParameter.end();
	  i++)
		if (*i == newOwnedParameter)
			return;

	_ownedParameter.push_back(newOwnedParameter);

	addOwnedMember(newOwnedParameter);
}

void UML::Classification::BehavioralFeature::removeOwnedParameter(std::shared_ptr<UML::Classification::Parameter> oldOwnedParameter)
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

void UML::Classification::BehavioralFeature::clearOwnedParameter(void)
{
	for (std::vector<std::shared_ptr<UML::Classification::Parameter>>::iterator i = _ownedParameter.begin();
	  i != _ownedParameter.end();
	  i++)
	{
		removeOwnedMember(*i);
	}

	_ownedParameter.clear();
}

const std::vector<std::shared_ptr<UML::Classification::ParameterSet>> & UML::Classification::BehavioralFeature::getOwnedParameterSet(void) const
{
	return _ownedParameterSet;
}

void UML::Classification::BehavioralFeature::addOwnedParameterSet(std::shared_ptr<UML::Classification::ParameterSet> newOwnedParameterSet)
{
	for (std::vector<std::shared_ptr<UML::Classification::ParameterSet>>::iterator i = _ownedParameterSet.begin();
	  i != _ownedParameterSet.end();
	  i++)
		if (*i == newOwnedParameterSet)
			return;

	_ownedParameterSet.push_back(newOwnedParameterSet);

	addOwnedMember(newOwnedParameterSet);
}

void UML::Classification::BehavioralFeature::removeOwnedParameterSet(std::shared_ptr<UML::Classification::ParameterSet> oldOwnedParameterSet)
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

void UML::Classification::BehavioralFeature::clearOwnedParameterSet(void)
{
	for (std::vector<std::shared_ptr<UML::Classification::ParameterSet>>::iterator i = _ownedParameterSet.begin();
	  i != _ownedParameterSet.end();
	  i++)
	{
		removeOwnedMember(*i);
	}

	_ownedParameterSet.clear();
}

const std::vector<std::shared_ptr<UML::CommonStructure::Type>> & UML::Classification::BehavioralFeature::getRaisedException(void) const
{
	return _raisedException;
}

void UML::Classification::BehavioralFeature::addRaisedException(std::shared_ptr<UML::CommonStructure::Type> newRaisedException)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::Type>>::iterator i = _raisedException.begin();
	  i != _raisedException.end();
	  i++)
		if (*i == newRaisedException)
			return;

	_raisedException.push_back(newRaisedException);
}

void UML::Classification::BehavioralFeature::removeRaisedException(std::shared_ptr<UML::CommonStructure::Type> oldRaisedException)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::Type>>::iterator i = _raisedException.begin();
	  i != _raisedException.end();
	  i++)
		if (*i == oldRaisedException)
		{
			_raisedException.erase(i);
			return;
		}
}

void UML::Classification::BehavioralFeature::clearRaisedException(void)
{
	_raisedException.clear();
}

bool UML::Classification::BehavioralFeature::isDistinguishableFrom(const std::shared_ptr<UML::CommonStructure::NamedElement> & n,
	  const std::shared_ptr<UML::CommonStructure::Namespace> & ns)
{
	//
	// Behavior:
	//	result = ((n.oclIsKindOf(BehavioralFeature) and ns.getNamesOfMember(self)->intersection(ns.getNamesOfMember(n))->notEmpty()) implies
	//	    Set{self}->including(n.oclAsType(BehavioralFeature))->isUnique(ownedParameter->collect(p|
	//	    Tuple { name=p.name, type=p.type,effect=p.effect,direction=p.direction,isException=p.isException,
	//	                isStream=p.isStream,isOrdered=p.isOrdered,isUnique=p.isUnique,lower=p.lower, upper=p.upper }))
	//	    )
	//
	return 0;
}

std::vector<std::shared_ptr<UML::Classification::Parameter>> UML::Classification::BehavioralFeature::inputParameters(void)
{
	//
	// Behavior:
	//	result = (ownedParameter->select(direction=ParameterDirectionKind::_'in' or direction=ParameterDirectionKind::inout))
	//
	return std::vector<std::shared_ptr<UML::Classification::Parameter>>();
}

std::vector<std::shared_ptr<UML::Classification::Parameter>> UML::Classification::BehavioralFeature::outputParameters(void)
{
	//
	// Behavior:
	//	result = (ownedParameter->select(direction=ParameterDirectionKind::out or direction=ParameterDirectionKind::inout or direction=ParameterDirectionKind::return))
	//
	return std::vector<std::shared_ptr<UML::Classification::Parameter>>();
}
