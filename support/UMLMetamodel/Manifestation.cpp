///
/// @header UML::Deployments::Manifestation
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class Manifestation
///
/// @description
///
/// A manifestation is the concrete physical rendering of one or more model elements by an artifact.
///

#include <Manifestation.h>

#include <PackageableElement.h>

UML::Deployments::Manifestation::Manifestation(void)
{
}

std::shared_ptr<UML::CommonStructure::PackageableElement> UML::Deployments::Manifestation::getUtilizedElement(void) const
{
	return _utilizedElement;
}

void UML::Deployments::Manifestation::setUtilizedElement(std::shared_ptr<UML::CommonStructure::PackageableElement> newUtilizedElement)
{
	_utilizedElement	= newUtilizedElement;

	addSupplier(newUtilizedElement);
}

void UML::Deployments::Manifestation::clearUtilizedElement(void)
{
	removeSupplier(_utilizedElement);

	_utilizedElement.reset();
}
