///
/// @header UML::Packages::Stereotype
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
/// @class Stereotype
///
/// @description
///
/// A stereotype defines how an existing metaclass may be extended, and enables the use of platform or domain specific terminology or notation in place of, or in addition to, the ones used for the extended metaclass.
///
/// Rule:  binaryAssociationsOnly
/// Description:
///	Stereotypes may only participate in binary associations.
/// Body:
///	ownedAttribute.association->forAll(memberEnd->size()=2)
///
/// Rule:  generalize
/// Description:
///	A Stereotype may only generalize or specialize another Stereotype.
/// Body:
///	allParents()->forAll(oclIsKindOf(Stereotype)) 
///	and Classifier.allInstances()->forAll(c | c.allParents()->exists(oclIsKindOf(Stereotype)) implies c.oclIsKindOf(Stereotype))
///
/// Rule:  name_not_clash
/// Description:
///	Stereotype names should not clash with keyword names for the extended model element.
/// Body:
///	<empty>
///
/// Rule:  associationEndOwnership
/// Description:
///	Where a stereotype’s property is an association end for an association other than a kind of extension, and the other end is not a stereotype, the other end must be owned by the association itself.
/// Body:
///	ownedAttribute
///	->select(association->notEmpty() and not association.oclIsKindOf(Extension) and not type.oclIsKindOf(Stereotype))
///	->forAll(opposite.owner = association)
///
/// Rule:  base_property_upper_bound
/// Description:
///	The upper bound of base-properties is exactly 1.
/// Body:
///	<empty>
///
/// Rule:  base_property_multiplicity_single_extension
/// Description:
///	If a Stereotype extends only one metaclass, the multiplicity of the corresponding base-property shall be 1..1.
/// Body:
///	<empty>
///
/// Rule:  base_property_multiplicity_multiple_extension
/// Description:
///	If a Stereotype extends more than one metaclass, the multiplicity of the corresponding base-properties shall be [0..1]. At any point in time, only one of these base-properties can contain a metaclass instance during runtime.
/// Body:
///	<empty>
///

#ifndef UML_PACKAGES_STEREOTYPE
#define UML_PACKAGES_STEREOTYPE

#include <Class.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace Packages
	{
		class Image;
		class Profile;
	}
}

namespace UML
{
namespace Packages
{

class Stereotype :
  public virtual UML::StructuredClassifiers::Class
{
protected:
	mutable std::vector<std::shared_ptr<UML::Packages::Image>>	_icon;
	///
	/// @var icon
	/// @description
	/// Attribute icon has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// Stereotype can change the graphical appearance of the extended model element by using attached icons. When this association is not null, it references the location of the icon content to be displayed within diagrams presenting the extended model elements.
	///

	mutable std::shared_ptr<UML::Packages::Profile>	_profile;
	///
	/// @var profile
	/// @description
	/// Attribute profile has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///
	/// The profile that directly or indirectly contains this stereotype.
	///

public:
	Stereotype(void);
	///
	/// @var icon
	/// @description
	/// Attribute icon has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// Stereotype can change the graphical appearance of the extended model element by using attached icons. When this association is not null, it references the location of the icon content to be displayed within diagrams presenting the extended model elements.
	///
	virtual const std::vector<std::shared_ptr<UML::Packages::Image>> & 	getIcon(void) const;

	virtual void	addIcon(std::shared_ptr<UML::Packages::Image> newIcon);
	virtual void	removeIcon(std::shared_ptr<UML::Packages::Image> oldIcon);
	virtual void	clearIcon(void);

	///
	/// @var profile
	/// @description
	/// Attribute profile has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///
	/// The profile that directly or indirectly contains this stereotype.
	///
	virtual std::shared_ptr<UML::Packages::Profile> 	getProfile(void) const;

protected:
	virtual void	setProfile(std::shared_ptr<UML::Packages::Profile> newProfile);
	virtual void	clearProfile(void);
public:

	///
	/// @method containingProfile
	/// @return std::shared_ptr<UML::Packages::Profile>
	/// @description
	///
	/// The query containingProfile returns the closest profile directly or indirectly containing this stereotype.
	///
	virtual std::shared_ptr<UML::Packages::Profile>	containingProfile(void);

	///
	/// @method profile
	/// @return std::shared_ptr<UML::Packages::Profile>
	/// @description
	///
	/// A stereotype must be contained, directly or indirectly, in a profile.
	///
	virtual std::shared_ptr<UML::Packages::Profile>	profile(void);
};

} // Packages
} // UML

#endif // UML_PACKAGES_STEREOTYPE
