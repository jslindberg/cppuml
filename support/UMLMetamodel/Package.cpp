///
/// @header UML::Packages::Package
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
/// @class Package
///
/// @description
///
/// A package can have one or more profile applications to indicate which profiles have been applied. Because a profile is a package, it is possible to apply a profile not only to packages, but also to profiles.
/// Package specializes TemplateableElement and PackageableElement specializes ParameterableElement to specify that a package can be used as a template and a PackageableElement as a template parameter.
/// A package is used to group elements, and provides a namespace for the grouped elements.
///
/// Rule:  elements_public_or_private
/// Description:
///	If an element that is owned by a package has visibility, it is public or private.
/// Body:
///	packagedElement->forAll(e | e.visibility<> null implies e.visibility = VisibilityKind::public or e.visibility = VisibilityKind::private)
///

#include <Package.h>

#include <Package.h>
#include <Stereotype.h>
#include <PackageMerge.h>
#include <ProfileApplication.h>
#include <Profile.h>
#include <Type.h>
#include <PackageableElement.h>
#include <NamedElement.h>

UML::Packages::Package::Package(void)
{
}

const std::string & UML::Packages::Package::getURI(void) const
{
	return _URI;
}

void UML::Packages::Package::setURI(const std::string & newURI)
{
	_URI	= newURI;
}

void UML::Packages::Package::clearURI(void)
{
	_URI.clear();
}

const std::vector<std::shared_ptr<UML::Packages::Package>> & UML::Packages::Package::getNestedPackage(void) const
{
	return _nestedPackage;
}

void UML::Packages::Package::addNestedPackage(std::shared_ptr<UML::Packages::Package> newNestedPackage)
{
	for (std::vector<std::shared_ptr<UML::Packages::Package>>::iterator i = _nestedPackage.begin();
	  i != _nestedPackage.end();
	  i++)
		if (*i == newNestedPackage)
			return;

	_nestedPackage.push_back(newNestedPackage);

	addPackagedElement(newNestedPackage);
}

void UML::Packages::Package::removeNestedPackage(std::shared_ptr<UML::Packages::Package> oldNestedPackage)
{
	removePackagedElement(oldNestedPackage);

	for (std::vector<std::shared_ptr<UML::Packages::Package>>::iterator i = _nestedPackage.begin();
	  i != _nestedPackage.end();
	  i++)
		if (*i == oldNestedPackage)
		{
			_nestedPackage.erase(i);
			return;
		}
}

void UML::Packages::Package::clearNestedPackage(void)
{
	for (std::vector<std::shared_ptr<UML::Packages::Package>>::iterator i = _nestedPackage.begin();
	  i != _nestedPackage.end();
	  i++)
	{
		removePackagedElement(*i);
	}

	_nestedPackage.clear();
}

std::shared_ptr<UML::Packages::Package> UML::Packages::Package::getNestingPackage(void) const
{
	return _nestingPackage;
}

void UML::Packages::Package::setNestingPackage(std::shared_ptr<UML::Packages::Package> newNestingPackage)
{
	_nestingPackage	= newNestingPackage;

	// Attribute NestingPackage subsets the unnavigable association owningPackage
}

void UML::Packages::Package::clearNestingPackage(void)
{
	// Attribute NestingPackage subsets the unnavigable association owningPackage

	_nestingPackage.reset();
}

const std::vector<std::shared_ptr<UML::Packages::Stereotype>> & UML::Packages::Package::getOwnedStereotype(void) const
{
	return _ownedStereotype;
}

void UML::Packages::Package::addOwnedStereotype(std::shared_ptr<UML::Packages::Stereotype> newOwnedStereotype)
{
	for (std::vector<std::shared_ptr<UML::Packages::Stereotype>>::iterator i = _ownedStereotype.begin();
	  i != _ownedStereotype.end();
	  i++)
		if (*i == newOwnedStereotype)
			return;

	_ownedStereotype.push_back(newOwnedStereotype);

	addPackagedElement(newOwnedStereotype);
}

void UML::Packages::Package::removeOwnedStereotype(std::shared_ptr<UML::Packages::Stereotype> oldOwnedStereotype)
{
	removePackagedElement(oldOwnedStereotype);

	for (std::vector<std::shared_ptr<UML::Packages::Stereotype>>::iterator i = _ownedStereotype.begin();
	  i != _ownedStereotype.end();
	  i++)
		if (*i == oldOwnedStereotype)
		{
			_ownedStereotype.erase(i);
			return;
		}
}

void UML::Packages::Package::clearOwnedStereotype(void)
{
	for (std::vector<std::shared_ptr<UML::Packages::Stereotype>>::iterator i = _ownedStereotype.begin();
	  i != _ownedStereotype.end();
	  i++)
	{
		removePackagedElement(*i);
	}

	_ownedStereotype.clear();
}

const std::vector<std::shared_ptr<UML::CommonStructure::Type>> & UML::Packages::Package::getOwnedType(void) const
{
	return _ownedType;
}

void UML::Packages::Package::addOwnedType(std::shared_ptr<UML::CommonStructure::Type> newOwnedType)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::Type>>::iterator i = _ownedType.begin();
	  i != _ownedType.end();
	  i++)
		if (*i == newOwnedType)
			return;

	_ownedType.push_back(newOwnedType);

	addPackagedElement(newOwnedType);
}

void UML::Packages::Package::removeOwnedType(std::shared_ptr<UML::CommonStructure::Type> oldOwnedType)
{
	removePackagedElement(oldOwnedType);

	for (std::vector<std::shared_ptr<UML::CommonStructure::Type>>::iterator i = _ownedType.begin();
	  i != _ownedType.end();
	  i++)
		if (*i == oldOwnedType)
		{
			_ownedType.erase(i);
			return;
		}
}

void UML::Packages::Package::clearOwnedType(void)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::Type>>::iterator i = _ownedType.begin();
	  i != _ownedType.end();
	  i++)
	{
		removePackagedElement(*i);
	}

	_ownedType.clear();
}

const std::vector<std::shared_ptr<UML::Packages::PackageMerge>> & UML::Packages::Package::getPackageMerge(void) const
{
	return _packageMerge;
}

void UML::Packages::Package::addPackageMerge(std::shared_ptr<UML::Packages::PackageMerge> newPackageMerge)
{
	for (std::vector<std::shared_ptr<UML::Packages::PackageMerge>>::iterator i = _packageMerge.begin();
	  i != _packageMerge.end();
	  i++)
		if (*i == newPackageMerge)
			return;

	_packageMerge.push_back(newPackageMerge);

	addOwnedElement(newPackageMerge);
	// Attribute PackageMerge subsets the unnavigable association directedRelationship
}

void UML::Packages::Package::removePackageMerge(std::shared_ptr<UML::Packages::PackageMerge> oldPackageMerge)
{
	removeOwnedElement(oldPackageMerge);
	// Attribute PackageMerge subsets the unnavigable association directedRelationship

	for (std::vector<std::shared_ptr<UML::Packages::PackageMerge>>::iterator i = _packageMerge.begin();
	  i != _packageMerge.end();
	  i++)
		if (*i == oldPackageMerge)
		{
			_packageMerge.erase(i);
			return;
		}
}

void UML::Packages::Package::clearPackageMerge(void)
{
	for (std::vector<std::shared_ptr<UML::Packages::PackageMerge>>::iterator i = _packageMerge.begin();
	  i != _packageMerge.end();
	  i++)
	{
		removeOwnedElement(*i);
		// Attribute PackageMerge subsets the unnavigable association directedRelationship
	}

	_packageMerge.clear();
}

const std::vector<std::shared_ptr<UML::CommonStructure::PackageableElement>> & UML::Packages::Package::getPackagedElement(void) const
{
	return _packagedElement;
}

void UML::Packages::Package::addPackagedElement(std::shared_ptr<UML::CommonStructure::PackageableElement> newPackagedElement)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::PackageableElement>>::iterator i = _packagedElement.begin();
	  i != _packagedElement.end();
	  i++)
		if (*i == newPackagedElement)
			return;

	_packagedElement.push_back(newPackagedElement);

	addOwnedMember(newPackagedElement);
}

void UML::Packages::Package::removePackagedElement(std::shared_ptr<UML::CommonStructure::PackageableElement> oldPackagedElement)
{
	removeOwnedMember(oldPackagedElement);

	for (std::vector<std::shared_ptr<UML::CommonStructure::PackageableElement>>::iterator i = _packagedElement.begin();
	  i != _packagedElement.end();
	  i++)
		if (*i == oldPackagedElement)
		{
			_packagedElement.erase(i);
			return;
		}
}

void UML::Packages::Package::clearPackagedElement(void)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::PackageableElement>>::iterator i = _packagedElement.begin();
	  i != _packagedElement.end();
	  i++)
	{
		removeOwnedMember(*i);
	}

	_packagedElement.clear();
}

const std::vector<std::shared_ptr<UML::Packages::ProfileApplication>> & UML::Packages::Package::getProfileApplication(void) const
{
	return _profileApplication;
}

void UML::Packages::Package::addProfileApplication(std::shared_ptr<UML::Packages::ProfileApplication> newProfileApplication)
{
	for (std::vector<std::shared_ptr<UML::Packages::ProfileApplication>>::iterator i = _profileApplication.begin();
	  i != _profileApplication.end();
	  i++)
		if (*i == newProfileApplication)
			return;

	_profileApplication.push_back(newProfileApplication);

	addOwnedElement(newProfileApplication);
	// Attribute ProfileApplication subsets the unnavigable association directedRelationship
}

void UML::Packages::Package::removeProfileApplication(std::shared_ptr<UML::Packages::ProfileApplication> oldProfileApplication)
{
	removeOwnedElement(oldProfileApplication);
	// Attribute ProfileApplication subsets the unnavigable association directedRelationship

	for (std::vector<std::shared_ptr<UML::Packages::ProfileApplication>>::iterator i = _profileApplication.begin();
	  i != _profileApplication.end();
	  i++)
		if (*i == oldProfileApplication)
		{
			_profileApplication.erase(i);
			return;
		}
}

void UML::Packages::Package::clearProfileApplication(void)
{
	for (std::vector<std::shared_ptr<UML::Packages::ProfileApplication>>::iterator i = _profileApplication.begin();
	  i != _profileApplication.end();
	  i++)
	{
		removeOwnedElement(*i);
		// Attribute ProfileApplication subsets the unnavigable association directedRelationship
	}

	_profileApplication.clear();
}

std::vector<std::shared_ptr<UML::Packages::Stereotype>> UML::Packages::Package::allApplicableStereotypes(void)
{
	//
	// Behavior:
	//	result = (let ownedPackages : Bag(Package) = ownedMember->select(oclIsKindOf(Package))->collect(oclAsType(Package)) in
	//	   ownedStereotype->union(ownedPackages.allApplicableStereotypes())->flatten()->asSet()
	//	  )
	//
	return std::vector<std::shared_ptr<UML::Packages::Stereotype>>();
}

std::shared_ptr<UML::Packages::Profile> UML::Packages::Package::containingProfile(void)
{
	//
	// Behavior:
	//	result = (if self.oclIsKindOf(Profile) then 
	//	  	self.oclAsType(Profile)
	//	  else
	//	  	self.namespace.oclAsType(Package).containingProfile()
	//	  endif)
	//
	return std::shared_ptr<UML::Packages::Profile>();
}

bool UML::Packages::Package::makesVisible(const std::shared_ptr<UML::CommonStructure::NamedElement> & el)
{
	//
	// Precondition:
	//	member->includes(el)
	//
	//
	// Behavior:
	//	member->includes(el)
	//
	//
	// Behavior:
	//	result = (ownedMember->includes(el) or
	//	  (elementImport->select(ei|ei.importedElement = VisibilityKind::public)->collect(importedElement.oclAsType(NamedElement))->includes(el)) or
	//	  (packageImport->select(visibility = VisibilityKind::public)->collect(importedPackage.member->includes(el))->notEmpty()))
	//
	return 0;
}

bool UML::Packages::Package::mustBeOwned(void)
{
	//
	// Behavior:
	//	result = (false)
	//
	return 0;
}

std::vector<std::shared_ptr<UML::Packages::Package>> UML::Packages::Package::nestedPackage(void)
{
	//
	// Behavior:
	//	result = (packagedElement->select(oclIsKindOf(Package))->collect(oclAsType(Package))->asSet())
	//
	return std::vector<std::shared_ptr<UML::Packages::Package>>();
}

std::vector<std::shared_ptr<UML::Packages::Stereotype>> UML::Packages::Package::ownedStereotype(void)
{
	//
	// Behavior:
	//	result = (packagedElement->select(oclIsKindOf(Stereotype))->collect(oclAsType(Stereotype))->asSet())
	//
	return std::vector<std::shared_ptr<UML::Packages::Stereotype>>();
}

std::vector<std::shared_ptr<UML::CommonStructure::Type>> UML::Packages::Package::ownedType(void)
{
	//
	// Behavior:
	//	result = (packagedElement->select(oclIsKindOf(Type))->collect(oclAsType(Type))->asSet())
	//
	return std::vector<std::shared_ptr<UML::CommonStructure::Type>>();
}

std::vector<std::shared_ptr<UML::CommonStructure::PackageableElement>> UML::Packages::Package::visibleMembers(void)
{
	//
	// Behavior:
	//	result = (member->select( m | m.oclIsKindOf(PackageableElement) and self.makesVisible(m))->collect(oclAsType(PackageableElement))->asSet())
	//
	return std::vector<std::shared_ptr<UML::CommonStructure::PackageableElement>>();
}
