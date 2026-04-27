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

#include <Stereotype.h>

#include <Image.h>
#include <Profile.h>

UML::Packages::Stereotype::Stereotype(void)
{
}

const std::vector<std::shared_ptr<UML::Packages::Image>> & UML::Packages::Stereotype::getIcon(void) const
{
	return _icon;
}

void UML::Packages::Stereotype::addIcon(std::shared_ptr<UML::Packages::Image> newIcon)
{
	for (std::vector<std::shared_ptr<UML::Packages::Image>>::iterator i = _icon.begin();
	  i != _icon.end();
	  i++)
		if (*i == newIcon)
			return;

	_icon.push_back(newIcon);

	addOwnedElement(newIcon);
}

void UML::Packages::Stereotype::removeIcon(std::shared_ptr<UML::Packages::Image> oldIcon)
{
	removeOwnedElement(oldIcon);

	for (std::vector<std::shared_ptr<UML::Packages::Image>>::iterator i = _icon.begin();
	  i != _icon.end();
	  i++)
		if (*i == oldIcon)
		{
			_icon.erase(i);
			return;
		}
}

void UML::Packages::Stereotype::clearIcon(void)
{
	for (std::vector<std::shared_ptr<UML::Packages::Image>>::iterator i = _icon.begin();
	  i != _icon.end();
	  i++)
	{
		removeOwnedElement(*i);
	}

	_icon.clear();
}

std::shared_ptr<UML::Packages::Profile> UML::Packages::Stereotype::getProfile(void) const
{
	return _profile;
}

void UML::Packages::Stereotype::setProfile(std::shared_ptr<UML::Packages::Profile> newProfile)
{
	_profile	= newProfile;
}

void UML::Packages::Stereotype::clearProfile(void)
{
	_profile.reset();
}

std::shared_ptr<UML::Packages::Profile> UML::Packages::Stereotype::containingProfile(void)
{
	//
	// Behavior:
	//	result = (self.namespace.oclAsType(Package).containingProfile())
	//
	return std::shared_ptr<UML::Packages::Profile>();
}

std::shared_ptr<UML::Packages::Profile> UML::Packages::Stereotype::profile(void)
{
	//
	// Behavior:
	//	result = (self.containingProfile())
	//
	return std::shared_ptr<UML::Packages::Profile>();
}
