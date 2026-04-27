///
/// @header UML::Packages::ProfileApplication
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
/// @class ProfileApplication
///
/// @description
///
/// A profile application is used to show which profiles have been applied to a package.
///

#ifndef UML_PACKAGES_PROFILEAPPLICATION
#define UML_PACKAGES_PROFILEAPPLICATION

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
		class Profile;
		class Package;
	}
}

namespace UML
{
namespace Packages
{

class ProfileApplication :
  public virtual UML::CommonStructure::DirectedRelationship
{
protected:
	mutable std::shared_ptr<UML::Packages::Profile>	_appliedProfile;
	///
	/// @var appliedProfile
	/// @description
	/// Attribute appliedProfile has the following properties:
	///   Subsets attribute UML::CommonStructure::DirectedRelationship::target
	///
	/// References the Profiles that are applied to a Package through this ProfileApplication.
	///

	mutable std::shared_ptr<UML::Packages::Package>	_applyingPackage;
	///
	/// @var applyingPackage
	/// @description
	/// Attribute applyingPackage has the following properties:
	///   Subsets attribute UML::CommonStructure::DirectedRelationship::source
	///   Subsets attribute UML::CommonStructure::Element::owner
	///
	/// The package that owns the profile application.
	///

	bool	_isStrict;
	///
	/// @var isStrict
	/// @description
	/// Attribute isStrict has no special properties.
	///
	/// Specifies that the Profile filtering rules for the metaclasses of the referenced metamodel shall be strictly applied.
	///

public:
	ProfileApplication(void);
	///
	/// @var appliedProfile
	/// @description
	/// Attribute appliedProfile has the following properties:
	///   Subsets attribute UML::CommonStructure::DirectedRelationship::target
	///
	/// References the Profiles that are applied to a Package through this ProfileApplication.
	///
	virtual std::shared_ptr<UML::Packages::Profile> 	getAppliedProfile(void) const;

	virtual void	setAppliedProfile(std::shared_ptr<UML::Packages::Profile> newAppliedProfile);
	virtual void	clearAppliedProfile(void);

	///
	/// @var applyingPackage
	/// @description
	/// Attribute applyingPackage has the following properties:
	///   Subsets attribute UML::CommonStructure::DirectedRelationship::source
	///   Subsets attribute UML::CommonStructure::Element::owner
	///
	/// The package that owns the profile application.
	///
	virtual std::shared_ptr<UML::Packages::Package> 	getApplyingPackage(void) const;

	virtual void	setApplyingPackage(std::shared_ptr<UML::Packages::Package> newApplyingPackage);
	virtual void	clearApplyingPackage(void);

	///
	/// @var isStrict
	/// @description
	/// Attribute isStrict has no special properties.
	///
	/// Specifies that the Profile filtering rules for the metaclasses of the referenced metamodel shall be strictly applied.
	///
	virtual bool 	getIsStrict(void) const;

	virtual void	setIsStrict(bool newIsStrict);
	virtual void	clearIsStrict(void);

};

} // Packages
} // UML

#endif // UML_PACKAGES_PROFILEAPPLICATION
