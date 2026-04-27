///
/// @header UML::CommonStructure::PackageImport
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

#ifndef UML_COMMONSTRUCTURE_PACKAGEIMPORT
#define UML_COMMONSTRUCTURE_PACKAGEIMPORT

#include <DirectedRelationship.h>
#include <CommonStructureEnumerations.h>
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
	namespace CommonStructure
	{
		class Namespace;
	}
}

namespace UML
{
namespace CommonStructure
{

class PackageImport :
  public virtual DirectedRelationship
{
protected:
	mutable std::shared_ptr<UML::Packages::Package>	_importedPackage;
	///
	/// @var importedPackage
	/// @description
	/// Attribute importedPackage has the following properties:
	///   Subsets attribute UML::CommonStructure::DirectedRelationship::target
	///
	/// Specifies the Package whose members are imported into a Namespace.
	///

	mutable std::shared_ptr<UML::CommonStructure::Namespace>	_importingNamespace;
	///
	/// @var importingNamespace
	/// @description
	/// Attribute importingNamespace has the following properties:
	///   Subsets attribute UML::CommonStructure::DirectedRelationship::source
	///   Subsets attribute UML::CommonStructure::Element::owner
	///
	/// Specifies the Namespace that imports the members from a Package.
	///

	VisibilityKind	_visibility;
	///
	/// @var visibility
	/// @description
	/// Attribute visibility has no special properties.
	///
	/// Specifies the visibility of the imported PackageableElements within the importingNamespace, i.e., whether imported Elements will in turn be visible to other Namespaces. If the PackageImport is public, the imported Elements will be visible outside the importingNamespace, while, if the PackageImport is private, they will not.
	///

public:
	PackageImport(void);
	///
	/// @var importedPackage
	/// @description
	/// Attribute importedPackage has the following properties:
	///   Subsets attribute UML::CommonStructure::DirectedRelationship::target
	///
	/// Specifies the Package whose members are imported into a Namespace.
	///
	virtual std::shared_ptr<UML::Packages::Package> 	getImportedPackage(void) const;

	virtual void	setImportedPackage(std::shared_ptr<UML::Packages::Package> newImportedPackage);
	virtual void	clearImportedPackage(void);

	///
	/// @var importingNamespace
	/// @description
	/// Attribute importingNamespace has the following properties:
	///   Subsets attribute UML::CommonStructure::DirectedRelationship::source
	///   Subsets attribute UML::CommonStructure::Element::owner
	///
	/// Specifies the Namespace that imports the members from a Package.
	///
	virtual std::shared_ptr<UML::CommonStructure::Namespace> 	getImportingNamespace(void) const;

	virtual void	setImportingNamespace(std::shared_ptr<UML::CommonStructure::Namespace> newImportingNamespace);
	virtual void	clearImportingNamespace(void);

	///
	/// @var visibility
	/// @description
	/// Attribute visibility has no special properties.
	///
	/// Specifies the visibility of the imported PackageableElements within the importingNamespace, i.e., whether imported Elements will in turn be visible to other Namespaces. If the PackageImport is public, the imported Elements will be visible outside the importingNamespace, while, if the PackageImport is private, they will not.
	///
	virtual VisibilityKind 	getVisibility(void) const;

	virtual void	setVisibility(VisibilityKind newVisibility);

};

} // CommonStructure
} // UML

#endif // UML_COMMONSTRUCTURE_PACKAGEIMPORT
