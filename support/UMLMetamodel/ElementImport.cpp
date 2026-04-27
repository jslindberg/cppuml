///
/// @header UML::CommonStructure::ElementImport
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
/// @class ElementImport
///
/// @description
///
/// An ElementImport identifies a NamedElement in a Namespace other than the one that owns that NamedElement and allows the NamedElement to be referenced using an unqualified name in the Namespace owning the ElementImport.
///
/// Rule:  imported_element_is_public
/// Description:
///	An importedElement has either public visibility or no visibility at all.
/// Body:
///	importedElement.visibility <> null implies importedElement.visibility = VisibilityKind::public
///
/// Rule:  visibility_public_or_private
/// Description:
///	The visibility of an ElementImport is either public or private.
/// Body:
///	visibility = VisibilityKind::public or visibility = VisibilityKind::private
///

#include <ElementImport.h>

#include <PackageableElement.h>
#include <Namespace.h>

UML::CommonStructure::ElementImport::ElementImport(void) :
  _visibility(PUBLIC)
{
}

const std::string & UML::CommonStructure::ElementImport::getAlias(void) const
{
	return _alias;
}

void UML::CommonStructure::ElementImport::setAlias(const std::string & newAlias)
{
	_alias	= newAlias;
}

void UML::CommonStructure::ElementImport::clearAlias(void)
{
	_alias.clear();
}

std::shared_ptr<UML::CommonStructure::PackageableElement> UML::CommonStructure::ElementImport::getImportedElement(void) const
{
	return _importedElement;
}

void UML::CommonStructure::ElementImport::setImportedElement(std::shared_ptr<UML::CommonStructure::PackageableElement> newImportedElement)
{
	_importedElement	= newImportedElement;

	addTarget(newImportedElement);
}

void UML::CommonStructure::ElementImport::clearImportedElement(void)
{
	removeTarget(_importedElement);

	_importedElement.reset();
}

std::shared_ptr<UML::CommonStructure::Namespace> UML::CommonStructure::ElementImport::getImportingNamespace(void) const
{
	return _importingNamespace;
}

void UML::CommonStructure::ElementImport::setImportingNamespace(std::shared_ptr<UML::CommonStructure::Namespace> newImportingNamespace)
{
	_importingNamespace	= newImportingNamespace;

	addSource(newImportingNamespace);
	setOwner(newImportingNamespace);
}

void UML::CommonStructure::ElementImport::clearImportingNamespace(void)
{
	removeSource(_importingNamespace);

	_importingNamespace.reset();
}

UML::CommonStructure::VisibilityKind UML::CommonStructure::ElementImport::getVisibility(void) const
{
	return _visibility;
}

void UML::CommonStructure::ElementImport::setVisibility(VisibilityKind newVisibility)
{
	_visibility	= newVisibility;
}

std::string UML::CommonStructure::ElementImport::getName(void)
{
	//
	// Behavior:
	//	result = (if alias->notEmpty() then
	//	    alias
	//	  else
	//	    importedElement.name
	//	  endif)
	//
	return std::string();
}
