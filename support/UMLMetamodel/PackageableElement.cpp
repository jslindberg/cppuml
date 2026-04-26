///
/// @header UML::CommonStructure::PackageableElement
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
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
