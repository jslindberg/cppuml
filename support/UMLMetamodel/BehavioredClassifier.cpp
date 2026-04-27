///
/// @header UML::SimpleClassifiers::BehavioredClassifier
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
/// @class BehavioredClassifier
///
/// @description
///
/// A BehavioredClassifier may have InterfaceRealizations, and owns a set of Behaviors one of which may specify the behavior of the BehavioredClassifier itself.
///
/// Rule:  class_behavior
/// Description:
///	If a behavior is classifier behavior, it does not have a specification.
/// Body:
///	classifierBehavior->notEmpty() implies classifierBehavior.specification->isEmpty()
///

#include <BehavioredClassifier.h>

#include <Behavior.h>
#include <InterfaceRealization.h>

UML::SimpleClassifiers::BehavioredClassifier::BehavioredClassifier(void)
{
}

std::shared_ptr<UML::CommonBehavior::Behavior> UML::SimpleClassifiers::BehavioredClassifier::getClassifierBehavior(void) const
{
	return _classifierBehavior;
}

void UML::SimpleClassifiers::BehavioredClassifier::setClassifierBehavior(std::shared_ptr<UML::CommonBehavior::Behavior> newClassifierBehavior)
{
	_classifierBehavior	= newClassifierBehavior;

	addOwnedBehavior(newClassifierBehavior);
}

void UML::SimpleClassifiers::BehavioredClassifier::clearClassifierBehavior(void)
{
	removeOwnedBehavior(_classifierBehavior);

	_classifierBehavior.reset();
}

const std::vector<std::shared_ptr<UML::SimpleClassifiers::InterfaceRealization>> & UML::SimpleClassifiers::BehavioredClassifier::getInterfaceRealization(void) const
{
	return _interfaceRealization;
}

void UML::SimpleClassifiers::BehavioredClassifier::addInterfaceRealization(std::shared_ptr<UML::SimpleClassifiers::InterfaceRealization> newInterfaceRealization)
{
	for (std::vector<std::shared_ptr<UML::SimpleClassifiers::InterfaceRealization>>::iterator i = _interfaceRealization.begin();
	  i != _interfaceRealization.end();
	  i++)
		if (*i == newInterfaceRealization)
			return;

	_interfaceRealization.push_back(newInterfaceRealization);

	addOwnedElement(newInterfaceRealization);
	addClientDependency(newInterfaceRealization);
}

void UML::SimpleClassifiers::BehavioredClassifier::removeInterfaceRealization(std::shared_ptr<UML::SimpleClassifiers::InterfaceRealization> oldInterfaceRealization)
{
	removeOwnedElement(oldInterfaceRealization);
	removeClientDependency(oldInterfaceRealization);

	for (std::vector<std::shared_ptr<UML::SimpleClassifiers::InterfaceRealization>>::iterator i = _interfaceRealization.begin();
	  i != _interfaceRealization.end();
	  i++)
		if (*i == oldInterfaceRealization)
		{
			_interfaceRealization.erase(i);
			return;
		}
}

void UML::SimpleClassifiers::BehavioredClassifier::clearInterfaceRealization(void)
{
	for (std::vector<std::shared_ptr<UML::SimpleClassifiers::InterfaceRealization>>::iterator i = _interfaceRealization.begin();
	  i != _interfaceRealization.end();
	  i++)
	{
		removeOwnedElement(*i);
		removeClientDependency(*i);
	}

	_interfaceRealization.clear();
}

const std::vector<std::shared_ptr<UML::CommonBehavior::Behavior>> & UML::SimpleClassifiers::BehavioredClassifier::getOwnedBehavior(void) const
{
	return _ownedBehavior;
}

void UML::SimpleClassifiers::BehavioredClassifier::addOwnedBehavior(std::shared_ptr<UML::CommonBehavior::Behavior> newOwnedBehavior)
{
	for (std::vector<std::shared_ptr<UML::CommonBehavior::Behavior>>::iterator i = _ownedBehavior.begin();
	  i != _ownedBehavior.end();
	  i++)
		if (*i == newOwnedBehavior)
			return;

	_ownedBehavior.push_back(newOwnedBehavior);

	addOwnedMember(newOwnedBehavior);
}

void UML::SimpleClassifiers::BehavioredClassifier::removeOwnedBehavior(std::shared_ptr<UML::CommonBehavior::Behavior> oldOwnedBehavior)
{
	removeOwnedMember(oldOwnedBehavior);

	for (std::vector<std::shared_ptr<UML::CommonBehavior::Behavior>>::iterator i = _ownedBehavior.begin();
	  i != _ownedBehavior.end();
	  i++)
		if (*i == oldOwnedBehavior)
		{
			_ownedBehavior.erase(i);
			return;
		}
}

void UML::SimpleClassifiers::BehavioredClassifier::clearOwnedBehavior(void)
{
	for (std::vector<std::shared_ptr<UML::CommonBehavior::Behavior>>::iterator i = _ownedBehavior.begin();
	  i != _ownedBehavior.end();
	  i++)
	{
		removeOwnedMember(*i);
	}

	_ownedBehavior.clear();
}
