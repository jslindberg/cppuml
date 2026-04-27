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

#ifndef UML_COMMONSTRUCTURE_ELEMENTIMPORT
#define UML_COMMONSTRUCTURE_ELEMENTIMPORT

#include <DirectedRelationship.h>
#include <CommonStructureEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace CommonStructure
	{
		class PackageableElement;
		class Namespace;
	}
}

namespace UML
{
namespace CommonStructure
{

class ElementImport :
  public virtual DirectedRelationship
{
protected:
	std::string	_alias;
	///
	/// @var alias
	/// @description
	/// Attribute alias has no special properties.
	///
	/// Specifies the name that should be added to the importing Namespace in lieu of the name of the imported PackagableElement. The alias must not clash with any other member in the importing Namespace. By default, no alias is used.
	///

	mutable std::shared_ptr<UML::CommonStructure::PackageableElement>	_importedElement;
	///
	/// @var importedElement
	/// @description
	/// Attribute importedElement has the following properties:
	///   Subsets attribute UML::CommonStructure::DirectedRelationship::target
	///
	/// Specifies the PackageableElement whose name is to be added to a Namespace.
	///

	mutable std::shared_ptr<UML::CommonStructure::Namespace>	_importingNamespace;
	///
	/// @var importingNamespace
	/// @description
	/// Attribute importingNamespace has the following properties:
	///   Subsets attribute UML::CommonStructure::DirectedRelationship::source
	///   Subsets attribute UML::CommonStructure::Element::owner
	///
	/// Specifies the Namespace that imports a PackageableElement from another Namespace.
	///

	VisibilityKind	_visibility;
	///
	/// @var visibility
	/// @description
	/// Attribute visibility has no special properties.
	///
	/// Specifies the visibility of the imported PackageableElement within the importingNamespace, i.e., whether the  importedElement will in turn be visible to other Namespaces. If the ElementImport is public, the importedElement will be visible outside the importingNamespace while, if the ElementImport is private, it will not.
	///

public:
	ElementImport(void);
	///
	/// @var alias
	/// @description
	/// Attribute alias has no special properties.
	///
	/// Specifies the name that should be added to the importing Namespace in lieu of the name of the imported PackagableElement. The alias must not clash with any other member in the importing Namespace. By default, no alias is used.
	///
	virtual const std::string & 	getAlias(void) const;

	virtual void	setAlias(const std::string & newAlias);
	virtual void	clearAlias(void);

	///
	/// @var importedElement
	/// @description
	/// Attribute importedElement has the following properties:
	///   Subsets attribute UML::CommonStructure::DirectedRelationship::target
	///
	/// Specifies the PackageableElement whose name is to be added to a Namespace.
	///
	virtual std::shared_ptr<UML::CommonStructure::PackageableElement> 	getImportedElement(void) const;

	virtual void	setImportedElement(std::shared_ptr<UML::CommonStructure::PackageableElement> newImportedElement);
	virtual void	clearImportedElement(void);

	///
	/// @var importingNamespace
	/// @description
	/// Attribute importingNamespace has the following properties:
	///   Subsets attribute UML::CommonStructure::DirectedRelationship::source
	///   Subsets attribute UML::CommonStructure::Element::owner
	///
	/// Specifies the Namespace that imports a PackageableElement from another Namespace.
	///
	virtual std::shared_ptr<UML::CommonStructure::Namespace> 	getImportingNamespace(void) const;

	virtual void	setImportingNamespace(std::shared_ptr<UML::CommonStructure::Namespace> newImportingNamespace);
	virtual void	clearImportingNamespace(void);

	///
	/// @var visibility
	/// @description
	/// Attribute visibility has no special properties.
	///
	/// Specifies the visibility of the imported PackageableElement within the importingNamespace, i.e., whether the  importedElement will in turn be visible to other Namespaces. If the ElementImport is public, the importedElement will be visible outside the importingNamespace while, if the ElementImport is private, it will not.
	///
	virtual VisibilityKind 	getVisibility(void) const;

	virtual void	setVisibility(VisibilityKind newVisibility);


	///
	/// @method getName
	/// @return std::string
	/// @description
	///
	/// The query getName() returns the name under which the imported PackageableElement will be known in the importing namespace.
	///
	virtual std::string	getName(void);
};

} // CommonStructure
} // UML

#endif // UML_COMMONSTRUCTURE_ELEMENTIMPORT
