///
/// @header UML::UseCases::UseCase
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
/// @class UseCase
///
/// @description
///
/// A UseCase specifies a set of actions performed by its subjects, which yields an observable result that is of value for one or more Actors or other stakeholders of each subject.
///
/// Rule:  binary_associations
/// Description:
///	UseCases can only be involved in binary Associations.
/// Body:
///	Association.allInstances()->forAll(a | a.memberEnd.type->includes(self) implies a.memberEnd->size() = 2)
///
/// Rule:  no_association_to_use_case
/// Description:
///	UseCases cannot have Associations to UseCases specifying the same subject.
/// Body:
///	Association.allInstances()->forAll(a | a.memberEnd.type->includes(self) implies 
///	   (
///	   let usecases: Set(UseCase) = a.memberEnd.type->select(oclIsKindOf(UseCase))->collect(oclAsType(UseCase))->asSet() in
///	   usecases->size() > 1 implies usecases->collect(subject)->size() > 1
///	   )
///	)
///
/// Rule:  cannot_include_self
/// Description:
///	A UseCase cannot include UseCases that directly or indirectly include it.
/// Body:
///	not allIncludedUseCases()->includes(self)
///
/// Rule:  must_have_name
/// Description:
///	A UseCase must have a name.
/// Body:
///	name -> notEmpty ()
///

#include <UseCase.h>

#include <Extend.h>
#include <ExtensionPoint.h>
#include <Include.h>
#include <UseCase.h>
#include <Classifier.h>

UML::UseCases::UseCase::UseCase(void)
{
}

const std::vector<std::shared_ptr<UML::UseCases::Extend>> & UML::UseCases::UseCase::getExtend(void) const
{
	return _extend;
}

void UML::UseCases::UseCase::addExtend(std::shared_ptr<UML::UseCases::Extend> newExtend)
{
	for (std::vector<std::shared_ptr<UML::UseCases::Extend>>::iterator i = _extend.begin();
	  i != _extend.end();
	  i++)
		if (*i == newExtend)
			return;

	_extend.push_back(newExtend);

	addOwnedMember(newExtend);
	// Attribute Extend subsets the unnavigable association directedRelationship
}

void UML::UseCases::UseCase::removeExtend(std::shared_ptr<UML::UseCases::Extend> oldExtend)
{
	removeOwnedMember(oldExtend);
	// Attribute Extend subsets the unnavigable association directedRelationship

	for (std::vector<std::shared_ptr<UML::UseCases::Extend>>::iterator i = _extend.begin();
	  i != _extend.end();
	  i++)
		if (*i == oldExtend)
		{
			_extend.erase(i);
			return;
		}
}

void UML::UseCases::UseCase::clearExtend(void)
{
	for (std::vector<std::shared_ptr<UML::UseCases::Extend>>::iterator i = _extend.begin();
	  i != _extend.end();
	  i++)
	{
		removeOwnedMember(*i);
		// Attribute Extend subsets the unnavigable association directedRelationship
	}

	_extend.clear();
}

const std::vector<std::shared_ptr<UML::UseCases::ExtensionPoint>> & UML::UseCases::UseCase::getExtensionPoint(void) const
{
	return _extensionPoint;
}

void UML::UseCases::UseCase::addExtensionPoint(std::shared_ptr<UML::UseCases::ExtensionPoint> newExtensionPoint)
{
	for (std::vector<std::shared_ptr<UML::UseCases::ExtensionPoint>>::iterator i = _extensionPoint.begin();
	  i != _extensionPoint.end();
	  i++)
		if (*i == newExtensionPoint)
			return;

	_extensionPoint.push_back(newExtensionPoint);

	addOwnedMember(newExtensionPoint);
}

void UML::UseCases::UseCase::removeExtensionPoint(std::shared_ptr<UML::UseCases::ExtensionPoint> oldExtensionPoint)
{
	removeOwnedMember(oldExtensionPoint);

	for (std::vector<std::shared_ptr<UML::UseCases::ExtensionPoint>>::iterator i = _extensionPoint.begin();
	  i != _extensionPoint.end();
	  i++)
		if (*i == oldExtensionPoint)
		{
			_extensionPoint.erase(i);
			return;
		}
}

void UML::UseCases::UseCase::clearExtensionPoint(void)
{
	for (std::vector<std::shared_ptr<UML::UseCases::ExtensionPoint>>::iterator i = _extensionPoint.begin();
	  i != _extensionPoint.end();
	  i++)
	{
		removeOwnedMember(*i);
	}

	_extensionPoint.clear();
}

const std::vector<std::shared_ptr<UML::UseCases::Include>> & UML::UseCases::UseCase::getInclude(void) const
{
	return _include;
}

void UML::UseCases::UseCase::addInclude(std::shared_ptr<UML::UseCases::Include> newInclude)
{
	for (std::vector<std::shared_ptr<UML::UseCases::Include>>::iterator i = _include.begin();
	  i != _include.end();
	  i++)
		if (*i == newInclude)
			return;

	_include.push_back(newInclude);

	addOwnedMember(newInclude);
	// Attribute Include subsets the unnavigable association directedRelationship
}

void UML::UseCases::UseCase::removeInclude(std::shared_ptr<UML::UseCases::Include> oldInclude)
{
	removeOwnedMember(oldInclude);
	// Attribute Include subsets the unnavigable association directedRelationship

	for (std::vector<std::shared_ptr<UML::UseCases::Include>>::iterator i = _include.begin();
	  i != _include.end();
	  i++)
		if (*i == oldInclude)
		{
			_include.erase(i);
			return;
		}
}

void UML::UseCases::UseCase::clearInclude(void)
{
	for (std::vector<std::shared_ptr<UML::UseCases::Include>>::iterator i = _include.begin();
	  i != _include.end();
	  i++)
	{
		removeOwnedMember(*i);
		// Attribute Include subsets the unnavigable association directedRelationship
	}

	_include.clear();
}

const std::vector<std::shared_ptr<UML::Classification::Classifier>> & UML::UseCases::UseCase::getSubject(void) const
{
	return _subject;
}

void UML::UseCases::UseCase::addSubject(std::shared_ptr<UML::Classification::Classifier> newSubject)
{
	for (std::vector<std::shared_ptr<UML::Classification::Classifier>>::iterator i = _subject.begin();
	  i != _subject.end();
	  i++)
		if (*i == newSubject)
			return;

	_subject.push_back(newSubject);
}

void UML::UseCases::UseCase::removeSubject(std::shared_ptr<UML::Classification::Classifier> oldSubject)
{
	for (std::vector<std::shared_ptr<UML::Classification::Classifier>>::iterator i = _subject.begin();
	  i != _subject.end();
	  i++)
		if (*i == oldSubject)
		{
			_subject.erase(i);
			return;
		}
}

void UML::UseCases::UseCase::clearSubject(void)
{
	_subject.clear();
}

std::vector<std::shared_ptr<UML::UseCases::UseCase>> UML::UseCases::UseCase::allIncludedUseCases(void)
{
	//
	// Behavior:
	//	result = (self.include.addition->union(self.include.addition->collect(uc | uc.allIncludedUseCases()))->asSet())
	//
	return std::vector<std::shared_ptr<UML::UseCases::UseCase>>();
}
