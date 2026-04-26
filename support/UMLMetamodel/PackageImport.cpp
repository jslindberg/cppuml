///
/// @header UML::CommonStructure::PackageImport
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class PackageImport
///
/// @description
///
/// A PackageImport is a Relationship that imports all the non-private members of a Package into the Namespace owning the PackageImport, so that those Elements may be referred to by their unqualified names in the importingNamespace.
///
/// Rule:  public_or_private
/// Description:
///	The visibility of a PackageImport is either public or private.
/// Body:
///	visibility = VisibilityKind::public or visibility = VisibilityKind::private
///

#include <PackageImport.h>

#include <Package.h>
#include <Namespace.h>

UML::CommonStructure::PackageImport::PackageImport(void) :
  _visibility(PUBLIC)
{
}

std::shared_ptr<UML::Packages::Package> UML::CommonStructure::PackageImport::getImportedPackage(void) const
{
	return _importedPackage;
}

void UML::CommonStructure::PackageImport::setImportedPackage(std::shared_ptr<UML::Packages::Package> newImportedPackage)
{
	_importedPackage	= newImportedPackage;

	addTarget(newImportedPackage);
}

void UML::CommonStructure::PackageImport::clearImportedPackage(void)
{
	removeTarget(_importedPackage);

	_importedPackage.reset();
}

std::shared_ptr<UML::CommonStructure::Namespace> UML::CommonStructure::PackageImport::getImportingNamespace(void) const
{
	return _importingNamespace;
}

void UML::CommonStructure::PackageImport::setImportingNamespace(std::shared_ptr<UML::CommonStructure::Namespace> newImportingNamespace)
{
	_importingNamespace	= newImportingNamespace;

	addSource(newImportingNamespace);
	setOwner(newImportingNamespace);
}

void UML::CommonStructure::PackageImport::clearImportingNamespace(void)
{
	removeSource(_importingNamespace);

	_importingNamespace.reset();
}

UML::CommonStructure::VisibilityKind UML::CommonStructure::PackageImport::getVisibility(void) const
{
	return _visibility;
}

void UML::CommonStructure::PackageImport::setVisibility(VisibilityKind newVisibility)
{
	_visibility	= newVisibility;
}
