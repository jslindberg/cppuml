///
/// @header UML::Packages::PackageMerge
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class PackageMerge
///
/// @description
///
/// A package merge defines how the contents of one package are extended by the contents of another package.
///

#include <PackageMerge.h>

#include <Package.h>

UML::Packages::PackageMerge::PackageMerge(void)
{
}

std::shared_ptr<UML::Packages::Package> UML::Packages::PackageMerge::getMergedPackage(void) const
{
	return _mergedPackage;
}

void UML::Packages::PackageMerge::setMergedPackage(std::shared_ptr<UML::Packages::Package> newMergedPackage)
{
	_mergedPackage	= newMergedPackage;

	addTarget(newMergedPackage);
}

void UML::Packages::PackageMerge::clearMergedPackage(void)
{
	removeTarget(_mergedPackage);

	_mergedPackage.reset();
}

std::shared_ptr<UML::Packages::Package> UML::Packages::PackageMerge::getReceivingPackage(void) const
{
	return _receivingPackage;
}

void UML::Packages::PackageMerge::setReceivingPackage(std::shared_ptr<UML::Packages::Package> newReceivingPackage)
{
	_receivingPackage	= newReceivingPackage;

	addSource(newReceivingPackage);
	setOwner(newReceivingPackage);
}

void UML::Packages::PackageMerge::clearReceivingPackage(void)
{
	removeSource(_receivingPackage);

	_receivingPackage.reset();
}
