///
/// @header UML::Deployments::Manifestation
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
