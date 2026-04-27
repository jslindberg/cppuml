///
/// @header UML::Packages::PackageMerge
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
