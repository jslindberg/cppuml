///
/// @header UML::CommonStructure::Namespace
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
/// @class Namespace
///
/// @description
///
/// A Namespace is an Element in a model that owns and/or imports a set of NamedElements that can be identified by name.
///
/// Rule:  members_distinguishable
/// Description:
///	All the members of a Namespace are distinguishable within it.
/// Body:
///	membersAreDistinguishable()
///
/// Rule:  cannot_import_self
/// Description:
///	A Namespace cannot have a PackageImport to itself.
/// Body:
///	packageImport.importedPackage.oclAsType(Namespace)->excludes(self)
///
/// Rule:  cannot_import_ownedMembers
/// Description:
///	A Namespace cannot have an ElementImport to one of its ownedMembers.
/// Body:
///	elementImport.importedElement.oclAsType(Element)->excludesAll(ownedMember)
///

#include <Namespace.h>

#include <ElementImport.h>
#include <PackageableElement.h>
#include <NamedElement.h>
#include <Constraint.h>
#include <PackageImport.h>

UML::CommonStructure::Namespace::Namespace(void)
{
}

const std::vector<std::shared_ptr<UML::CommonStructure::ElementImport>> & UML::CommonStructure::Namespace::getElementImport(void) const
{
	return _elementImport;
}

void UML::CommonStructure::Namespace::addElementImport(std::shared_ptr<UML::CommonStructure::ElementImport> newElementImport)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::ElementImport>>::iterator i = _elementImport.begin();
	  i != _elementImport.end();
	  i++)
		if (*i == newElementImport)
			return;

	_elementImport.push_back(newElementImport);

	addOwnedElement(newElementImport);
	// Attribute ElementImport subsets the unnavigable association directedRelationship
}

void UML::CommonStructure::Namespace::removeElementImport(std::shared_ptr<UML::CommonStructure::ElementImport> oldElementImport)
{
	removeOwnedElement(oldElementImport);
	// Attribute ElementImport subsets the unnavigable association directedRelationship

	for (std::vector<std::shared_ptr<UML::CommonStructure::ElementImport>>::iterator i = _elementImport.begin();
	  i != _elementImport.end();
	  i++)
		if (*i == oldElementImport)
		{
			_elementImport.erase(i);
			return;
		}
}

void UML::CommonStructure::Namespace::clearElementImport(void)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::ElementImport>>::iterator i = _elementImport.begin();
	  i != _elementImport.end();
	  i++)
	{
		removeOwnedElement(*i);
		// Attribute ElementImport subsets the unnavigable association directedRelationship
	}

	_elementImport.clear();
}

const std::vector<std::shared_ptr<UML::CommonStructure::PackageableElement>> & UML::CommonStructure::Namespace::getImportedMember(void) const
{
	return _importedMember;
}

void UML::CommonStructure::Namespace::addImportedMember(std::shared_ptr<UML::CommonStructure::PackageableElement> newImportedMember)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::PackageableElement>>::iterator i = _importedMember.begin();
	  i != _importedMember.end();
	  i++)
		if (*i == newImportedMember)
			return;

	_importedMember.push_back(newImportedMember);

	addMember(newImportedMember);
}

void UML::CommonStructure::Namespace::removeImportedMember(std::shared_ptr<UML::CommonStructure::PackageableElement> oldImportedMember)
{
	removeMember(oldImportedMember);

	for (std::vector<std::shared_ptr<UML::CommonStructure::PackageableElement>>::iterator i = _importedMember.begin();
	  i != _importedMember.end();
	  i++)
		if (*i == oldImportedMember)
		{
			_importedMember.erase(i);
			return;
		}
}

void UML::CommonStructure::Namespace::clearImportedMember(void)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::PackageableElement>>::iterator i = _importedMember.begin();
	  i != _importedMember.end();
	  i++)
	{
		removeMember(*i);
	}

	_importedMember.clear();
}

const std::vector<std::shared_ptr<UML::CommonStructure::NamedElement>> & UML::CommonStructure::Namespace::getMember(void) const
{
	return _member;
}

void UML::CommonStructure::Namespace::addMember(std::shared_ptr<UML::CommonStructure::NamedElement> newMember)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::NamedElement>>::iterator i = _member.begin();
	  i != _member.end();
	  i++)
		if (*i == newMember)
			return;

	_member.push_back(newMember);
}

void UML::CommonStructure::Namespace::removeMember(std::shared_ptr<UML::CommonStructure::NamedElement> oldMember)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::NamedElement>>::iterator i = _member.begin();
	  i != _member.end();
	  i++)
		if (*i == oldMember)
		{
			_member.erase(i);
			return;
		}
}

void UML::CommonStructure::Namespace::clearMember(void)
{
	_member.clear();
}

const std::vector<std::shared_ptr<UML::CommonStructure::NamedElement>> & UML::CommonStructure::Namespace::getOwnedMember(void) const
{
	return _ownedMember;
}

void UML::CommonStructure::Namespace::addOwnedMember(std::shared_ptr<UML::CommonStructure::NamedElement> newOwnedMember)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::NamedElement>>::iterator i = _ownedMember.begin();
	  i != _ownedMember.end();
	  i++)
		if (*i == newOwnedMember)
			return;

	_ownedMember.push_back(newOwnedMember);

	addOwnedElement(newOwnedMember);
	addMember(newOwnedMember);
}

void UML::CommonStructure::Namespace::removeOwnedMember(std::shared_ptr<UML::CommonStructure::NamedElement> oldOwnedMember)
{
	removeOwnedElement(oldOwnedMember);
	removeMember(oldOwnedMember);

	for (std::vector<std::shared_ptr<UML::CommonStructure::NamedElement>>::iterator i = _ownedMember.begin();
	  i != _ownedMember.end();
	  i++)
		if (*i == oldOwnedMember)
		{
			_ownedMember.erase(i);
			return;
		}
}

void UML::CommonStructure::Namespace::clearOwnedMember(void)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::NamedElement>>::iterator i = _ownedMember.begin();
	  i != _ownedMember.end();
	  i++)
	{
		removeOwnedElement(*i);
		removeMember(*i);
	}

	_ownedMember.clear();
}

const std::vector<std::shared_ptr<UML::CommonStructure::Constraint>> & UML::CommonStructure::Namespace::getOwnedRule(void) const
{
	return _ownedRule;
}

void UML::CommonStructure::Namespace::addOwnedRule(std::shared_ptr<UML::CommonStructure::Constraint> newOwnedRule)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::Constraint>>::iterator i = _ownedRule.begin();
	  i != _ownedRule.end();
	  i++)
		if (*i == newOwnedRule)
			return;

	_ownedRule.push_back(newOwnedRule);

	addOwnedMember(newOwnedRule);
}

void UML::CommonStructure::Namespace::removeOwnedRule(std::shared_ptr<UML::CommonStructure::Constraint> oldOwnedRule)
{
	removeOwnedMember(oldOwnedRule);

	for (std::vector<std::shared_ptr<UML::CommonStructure::Constraint>>::iterator i = _ownedRule.begin();
	  i != _ownedRule.end();
	  i++)
		if (*i == oldOwnedRule)
		{
			_ownedRule.erase(i);
			return;
		}
}

void UML::CommonStructure::Namespace::clearOwnedRule(void)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::Constraint>>::iterator i = _ownedRule.begin();
	  i != _ownedRule.end();
	  i++)
	{
		removeOwnedMember(*i);
	}

	_ownedRule.clear();
}

const std::vector<std::shared_ptr<UML::CommonStructure::PackageImport>> & UML::CommonStructure::Namespace::getPackageImport(void) const
{
	return _packageImport;
}

void UML::CommonStructure::Namespace::addPackageImport(std::shared_ptr<UML::CommonStructure::PackageImport> newPackageImport)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::PackageImport>>::iterator i = _packageImport.begin();
	  i != _packageImport.end();
	  i++)
		if (*i == newPackageImport)
			return;

	_packageImport.push_back(newPackageImport);

	addOwnedElement(newPackageImport);
	// Attribute PackageImport subsets the unnavigable association directedRelationship
}

void UML::CommonStructure::Namespace::removePackageImport(std::shared_ptr<UML::CommonStructure::PackageImport> oldPackageImport)
{
	removeOwnedElement(oldPackageImport);
	// Attribute PackageImport subsets the unnavigable association directedRelationship

	for (std::vector<std::shared_ptr<UML::CommonStructure::PackageImport>>::iterator i = _packageImport.begin();
	  i != _packageImport.end();
	  i++)
		if (*i == oldPackageImport)
		{
			_packageImport.erase(i);
			return;
		}
}

void UML::CommonStructure::Namespace::clearPackageImport(void)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::PackageImport>>::iterator i = _packageImport.begin();
	  i != _packageImport.end();
	  i++)
	{
		removeOwnedElement(*i);
		// Attribute PackageImport subsets the unnavigable association directedRelationship
	}

	_packageImport.clear();
}

std::vector<std::shared_ptr<UML::CommonStructure::PackageableElement>> UML::CommonStructure::Namespace::excludeCollisions(const std::vector<std::shared_ptr<UML::CommonStructure::PackageableElement>> & imps)
{
	//
	// Behavior:
	//	result = (imps->reject(imp1  | imps->exists(imp2 | not imp1.isDistinguishableFrom(imp2, self))))
	//
	return std::vector<std::shared_ptr<UML::CommonStructure::PackageableElement>>();
}

std::vector<std::string> UML::CommonStructure::Namespace::getNamesOfMember(const std::shared_ptr<UML::CommonStructure::NamedElement> & element)
{
	//
	// Behavior:
	//	result = (if self.ownedMember ->includes(element)
	//	  then Set{element.name}
	//	  else let elementImports : Set(ElementImport) = self.elementImport->select(ei | ei.importedElement = element) in
	//	    if elementImports->notEmpty()
	//	    then
	//	       elementImports->collect(el | el.getName())->asSet()
	//	    else 
	//	       self.packageImport->select(pi | pi.importedPackage.visibleMembers().oclAsType(NamedElement)->includes(element))-> collect(pi | pi.importedPackage.getNamesOfMember(element))->asSet()
	//	    endif
	//	  endif)
	//
	return std::vector<std::string>();
}

std::vector<std::shared_ptr<UML::CommonStructure::PackageableElement>> UML::CommonStructure::Namespace::importMembers(const std::vector<std::shared_ptr<UML::CommonStructure::PackageableElement>> & imps)
{
	//
	// Behavior:
	//	result = (self.excludeCollisions(imps)->select(imp | self.ownedMember->forAll(mem | imp.isDistinguishableFrom(mem, self))))
	//
	return std::vector<std::shared_ptr<UML::CommonStructure::PackageableElement>>();
}

std::vector<std::shared_ptr<UML::CommonStructure::PackageableElement>> UML::CommonStructure::Namespace::importedMember(void)
{
	//
	// Behavior:
	//	result = (self.importMembers(elementImport.importedElement->asSet()->union(packageImport.importedPackage->collect(p | p.visibleMembers()))->asSet()))
	//
	return std::vector<std::shared_ptr<UML::CommonStructure::PackageableElement>>();
}

bool UML::CommonStructure::Namespace::membersAreDistinguishable(void)
{
	//
	// Behavior:
	//	result = (member->forAll( memb |
	//	     member->excluding(memb)->forAll(other |
	//	         memb.isDistinguishableFrom(other, self))))
	//
	return 0;
}
