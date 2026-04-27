///
/// @header UML::CommonStructure::PackageableElement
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
/// @class PackageableElement
///
/// @description
///
/// A PackageableElement is a NamedElement that may be owned directly by a Package. A PackageableElement is also able to serve as the parameteredElement of a TemplateParameter.
///
/// Rule:  namespace_needs_visibility
/// Description:
///	A PackageableElement owned by a Namespace must have a visibility.
/// Body:
///	visibility = null implies namespace = null
///

#include <PackageableElement.h>


UML::CommonStructure::PackageableElement::PackageableElement(void)
{
	_visibility	= PUBLIC;
}

UML::CommonStructure::VisibilityKind UML::CommonStructure::PackageableElement::getVisibilityRedefined(void) const
{
	return getVisibility();
}

void UML::CommonStructure::PackageableElement::setVisibilityRedefined(VisibilityKind newVisibility)
{
	UML::CommonStructure::NamedElement::setVisibility(newVisibility);
}
