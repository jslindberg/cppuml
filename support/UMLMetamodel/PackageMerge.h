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

#ifndef UML_PACKAGES_PACKAGEMERGE
#define UML_PACKAGES_PACKAGEMERGE

#include <DirectedRelationship.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace Packages
	{
		class Package;
	}
}

namespace UML
{
namespace Packages
{

class PackageMerge :
  public virtual UML::CommonStructure::DirectedRelationship
{
protected:
	mutable std::shared_ptr<UML::Packages::Package>	_mergedPackage;
	///
	/// @var mergedPackage
	/// @description
	/// Attribute mergedPackage has the following properties:
	///   Subsets attribute UML::CommonStructure::DirectedRelationship::target
	///
	/// References the Package that is to be merged with the receiving package of the PackageMerge.
	///

	mutable std::shared_ptr<UML::Packages::Package>	_receivingPackage;
	///
	/// @var receivingPackage
	/// @description
	/// Attribute receivingPackage has the following properties:
	///   Subsets attribute UML::CommonStructure::DirectedRelationship::source
	///   Subsets attribute UML::CommonStructure::Element::owner
	///
	/// References the Package that is being extended with the contents of the merged package of the PackageMerge.
	///

public:
	PackageMerge(void);
	///
	/// @var mergedPackage
	/// @description
	/// Attribute mergedPackage has the following properties:
	///   Subsets attribute UML::CommonStructure::DirectedRelationship::target
	///
	/// References the Package that is to be merged with the receiving package of the PackageMerge.
	///
	virtual std::shared_ptr<UML::Packages::Package> 	getMergedPackage(void) const;

	virtual void	setMergedPackage(std::shared_ptr<UML::Packages::Package> newMergedPackage);
	virtual void	clearMergedPackage(void);

	///
	/// @var receivingPackage
	/// @description
	/// Attribute receivingPackage has the following properties:
	///   Subsets attribute UML::CommonStructure::DirectedRelationship::source
	///   Subsets attribute UML::CommonStructure::Element::owner
	///
	/// References the Package that is being extended with the contents of the merged package of the PackageMerge.
	///
	virtual std::shared_ptr<UML::Packages::Package> 	getReceivingPackage(void) const;

	virtual void	setReceivingPackage(std::shared_ptr<UML::Packages::Package> newReceivingPackage);
	virtual void	clearReceivingPackage(void);

};

} // Packages
} // UML

#endif // UML_PACKAGES_PACKAGEMERGE
