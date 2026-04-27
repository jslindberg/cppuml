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

#ifndef UML_PACKAGES_PACKAGE
#define UML_PACKAGES_PACKAGE

#include <PackageableElement.h>
#include <TemplateableElement.h>
#include <Namespace.h>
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
		class Stereotype;
		class PackageMerge;
		class ProfileApplication;
		class Profile;
	}
	namespace CommonStructure
	{
		class Type;
		class PackageableElement;
		class NamedElement;
	}
}

namespace UML
{
namespace Packages
{

class Package :
  public virtual UML::CommonStructure::PackageableElement,
  public virtual UML::CommonStructure::TemplateableElement,
  public virtual UML::CommonStructure::Namespace
{
protected:
	std::string	_URI;
	///
	/// @var URI
	/// @description
	/// Attribute URI has no special properties.
	///
	/// Provides an identifier for the package that can be used for many purposes. A URI is the universally unique identification of the package following the IETF URI specification, RFC 2396 http://www.ietf.org/rfc/rfc2396.txt and it must comply with those syntax rules.
	///

	mutable std::vector<std::shared_ptr<UML::Packages::Package>>	_nestedPackage;
	///
	/// @var nestedPackage
	/// @description
	/// Attribute nestedPackage has the following properties:
	///   Subsets attribute UML::Packages::Package::packagedElement
	///   Derived
	///
	/// References the packaged elements that are Packages.
	///

	mutable std::shared_ptr<UML::Packages::Package>	_nestingPackage;
	///
	/// @var nestingPackage
	/// @description
	/// Attribute nestingPackage has the following properties:
	///   Subsets association A_packagedElement_owningPackage
	///
	/// References the Package that owns this Package.
	///

	mutable std::vector<std::shared_ptr<UML::Packages::Stereotype>>	_ownedStereotype;
	///
	/// @var ownedStereotype
	/// @description
	/// Attribute ownedStereotype has the following properties:
	///   Subsets attribute UML::Packages::Package::packagedElement
	///   Derived
	///   Read Only
	///
	/// References the Stereotypes that are owned by the Package.
	///

	mutable std::vector<std::shared_ptr<UML::CommonStructure::Type>>	_ownedType;
	///
	/// @var ownedType
	/// @description
	/// Attribute ownedType has the following properties:
	///   Subsets attribute UML::Packages::Package::packagedElement
	///   Derived
	///
	/// References the packaged elements that are Types.
	///

	mutable std::vector<std::shared_ptr<UML::Packages::PackageMerge>>	_packageMerge;
	///
	/// @var packageMerge
	/// @description
	/// Attribute packageMerge has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///   Subsets association A_source_directedRelationship
	///
	/// References the PackageMerges that are owned by this Package.
	///

	mutable std::vector<std::shared_ptr<UML::CommonStructure::PackageableElement>>	_packagedElement;
	///
	/// @var packagedElement
	/// @description
	/// Attribute packagedElement has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///
	/// Specifies the packageable elements that are owned by this Package.
	///

	mutable std::vector<std::shared_ptr<UML::Packages::ProfileApplication>>	_profileApplication;
	///
	/// @var profileApplication
	/// @description
	/// Attribute profileApplication has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///   Subsets association A_source_directedRelationship
	///
	/// References the ProfileApplications that indicate which profiles have been applied to the Package.
	///

public:
	Package(void);
	///
	/// @var URI
	/// @description
	/// Attribute URI has no special properties.
	///
	/// Provides an identifier for the package that can be used for many purposes. A URI is the universally unique identification of the package following the IETF URI specification, RFC 2396 http://www.ietf.org/rfc/rfc2396.txt and it must comply with those syntax rules.
	///
	virtual const std::string & 	getURI(void) const;

	virtual void	setURI(const std::string & newURI);
	virtual void	clearURI(void);

	///
	/// @var nestedPackage
	/// @description
	/// Attribute nestedPackage has the following properties:
	///   Subsets attribute UML::Packages::Package::packagedElement
	///   Derived
	///
	/// References the packaged elements that are Packages.
	///
	virtual const std::vector<std::shared_ptr<UML::Packages::Package>> & 	getNestedPackage(void) const;

protected:
	virtual void	addNestedPackage(std::shared_ptr<UML::Packages::Package> newNestedPackage);
	virtual void	removeNestedPackage(std::shared_ptr<UML::Packages::Package> oldNestedPackage);
	virtual void	clearNestedPackage(void);
public:
	///
	/// @var nestingPackage
	/// @description
	/// Attribute nestingPackage has the following properties:
	///   Subsets association A_packagedElement_owningPackage
	///
	/// References the Package that owns this Package.
	///
	virtual std::shared_ptr<UML::Packages::Package> 	getNestingPackage(void) const;

	virtual void	setNestingPackage(std::shared_ptr<UML::Packages::Package> newNestingPackage);
	virtual void	clearNestingPackage(void);

	///
	/// @var ownedStereotype
	/// @description
	/// Attribute ownedStereotype has the following properties:
	///   Subsets attribute UML::Packages::Package::packagedElement
	///   Derived
	///   Read Only
	///
	/// References the Stereotypes that are owned by the Package.
	///
	virtual const std::vector<std::shared_ptr<UML::Packages::Stereotype>> & 	getOwnedStereotype(void) const;

protected:
	virtual void	addOwnedStereotype(std::shared_ptr<UML::Packages::Stereotype> newOwnedStereotype);
	virtual void	removeOwnedStereotype(std::shared_ptr<UML::Packages::Stereotype> oldOwnedStereotype);
	virtual void	clearOwnedStereotype(void);
public:
	///
	/// @var ownedType
	/// @description
	/// Attribute ownedType has the following properties:
	///   Subsets attribute UML::Packages::Package::packagedElement
	///   Derived
	///
	/// References the packaged elements that are Types.
	///
	virtual const std::vector<std::shared_ptr<UML::CommonStructure::Type>> & 	getOwnedType(void) const;

protected:
	virtual void	addOwnedType(std::shared_ptr<UML::CommonStructure::Type> newOwnedType);
	virtual void	removeOwnedType(std::shared_ptr<UML::CommonStructure::Type> oldOwnedType);
	virtual void	clearOwnedType(void);
public:
	///
	/// @var packageMerge
	/// @description
	/// Attribute packageMerge has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///   Subsets association A_source_directedRelationship
	///
	/// References the PackageMerges that are owned by this Package.
	///
	virtual const std::vector<std::shared_ptr<UML::Packages::PackageMerge>> & 	getPackageMerge(void) const;

	virtual void	addPackageMerge(std::shared_ptr<UML::Packages::PackageMerge> newPackageMerge);
	virtual void	removePackageMerge(std::shared_ptr<UML::Packages::PackageMerge> oldPackageMerge);
	virtual void	clearPackageMerge(void);

	///
	/// @var packagedElement
	/// @description
	/// Attribute packagedElement has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///
	/// Specifies the packageable elements that are owned by this Package.
	///
	virtual const std::vector<std::shared_ptr<UML::CommonStructure::PackageableElement>> & 	getPackagedElement(void) const;

	virtual void	addPackagedElement(std::shared_ptr<UML::CommonStructure::PackageableElement> newPackagedElement);
	virtual void	removePackagedElement(std::shared_ptr<UML::CommonStructure::PackageableElement> oldPackagedElement);
	virtual void	clearPackagedElement(void);

	///
	/// @var profileApplication
	/// @description
	/// Attribute profileApplication has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///   Subsets association A_source_directedRelationship
	///
	/// References the ProfileApplications that indicate which profiles have been applied to the Package.
	///
	virtual const std::vector<std::shared_ptr<UML::Packages::ProfileApplication>> & 	getProfileApplication(void) const;

	virtual void	addProfileApplication(std::shared_ptr<UML::Packages::ProfileApplication> newProfileApplication);
	virtual void	removeProfileApplication(std::shared_ptr<UML::Packages::ProfileApplication> oldProfileApplication);
	virtual void	clearProfileApplication(void);


	///
	/// @method allApplicableStereotypes
	/// @return std::vector<std::shared_ptr<UML::Packages::Stereotype>>
	/// @description
	///
	/// The query allApplicableStereotypes() returns all the directly or indirectly owned stereotypes, including stereotypes contained in sub-profiles.
	///
	virtual std::vector<std::shared_ptr<UML::Packages::Stereotype>>	allApplicableStereotypes(void);

	///
	/// @method containingProfile
	/// @return std::shared_ptr<UML::Packages::Profile>
	/// @description
	///
	/// The query containingProfile() returns the closest profile directly or indirectly containing this package (or this package itself, if it is a profile).
	///
	virtual std::shared_ptr<UML::Packages::Profile>	containingProfile(void);

	///
	/// @method makesVisible
	/// @return bool
	/// @param el : const std::shared_ptr<UML::CommonStructure::NamedElement> &
	/// @description
	///
	/// The query makesVisible() defines whether a Package makes an element visible outside itself. Elements with no visibility and elements with public visibility are made visible.
	///
	virtual bool	makesVisible(const std::shared_ptr<UML::CommonStructure::NamedElement> & el);

	///
	/// @method mustBeOwned
	/// @return bool
	/// @description
	///
	/// The query mustBeOwned() indicates whether elements of this type must have an owner.
	///
	virtual bool	mustBeOwned(void);

	///
	/// @method nestedPackage
	/// @return std::vector<std::shared_ptr<UML::Packages::Package>>
	/// @description
	///
	/// Derivation for Package::/nestedPackage 
	///
	virtual std::vector<std::shared_ptr<UML::Packages::Package>>	nestedPackage(void);

	///
	/// @method ownedStereotype
	/// @return std::vector<std::shared_ptr<UML::Packages::Stereotype>>
	/// @description
	///
	/// Derivation for Package::/ownedStereotype 
	///
	virtual std::vector<std::shared_ptr<UML::Packages::Stereotype>>	ownedStereotype(void);

	///
	/// @method ownedType
	/// @return std::vector<std::shared_ptr<UML::CommonStructure::Type>>
	/// @description
	///
	/// Derivation for Package::/ownedType
	///
	virtual std::vector<std::shared_ptr<UML::CommonStructure::Type>>	ownedType(void);

	///
	/// @method visibleMembers
	/// @return std::vector<std::shared_ptr<UML::CommonStructure::PackageableElement>>
	/// @description
	///
	/// The query visibleMembers() defines which members of a Package can be accessed outside it.
	///
	virtual std::vector<std::shared_ptr<UML::CommonStructure::PackageableElement>>	visibleMembers(void);
};

} // Packages
} // UML

#endif // UML_PACKAGES_PACKAGE
