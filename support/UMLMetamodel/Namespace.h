///
/// @header UML::CommonStructure::Namespace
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
/// @class Namespace
///
/// @description
///
/// A Namespace is an Element in a model that owns and/or imports a set of NamedElements that can be identified by name.
///
/// Rule:  members_distinguishable
/// Description:
///	All the members of a Namespace are distinguishable within it.
/// Body:
///	membersAreDistinguishable()
///
/// Rule:  cannot_import_self
/// Description:
///	A Namespace cannot have a PackageImport to itself.
/// Body:
///	packageImport.importedPackage.oclAsType(Namespace)->excludes(self)
///
/// Rule:  cannot_import_ownedMembers
/// Description:
///	A Namespace cannot have an ElementImport to one of its ownedMembers.
/// Body:
///	elementImport.importedElement.oclAsType(Element)->excludesAll(ownedMember)
///

#ifndef UML_COMMONSTRUCTURE_NAMESPACE
#define UML_COMMONSTRUCTURE_NAMESPACE

#include <NamedElement.h>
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
		class ElementImport;
		class PackageableElement;
		class NamedElement;
		class Constraint;
		class PackageImport;
	}
}

namespace UML
{
namespace CommonStructure
{

class Namespace :
  public virtual NamedElement
{
protected:
	mutable std::vector<std::shared_ptr<UML::CommonStructure::ElementImport>>	_elementImport;
	///
	/// @var elementImport
	/// @description
	/// Attribute elementImport has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///   Subsets association A_source_directedRelationship
	///
	/// References the ElementImports owned by the Namespace.
	///

	mutable std::vector<std::shared_ptr<UML::CommonStructure::PackageableElement>>	_importedMember;
	///
	/// @var importedMember
	/// @description
	/// Attribute importedMember has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::member
	///   Derived
	///   Read Only
	///
	/// References the PackageableElements that are members of this Namespace as a result of either PackageImports or ElementImports.
	///

	mutable std::vector<std::shared_ptr<UML::CommonStructure::NamedElement>>	_member;
	///
	/// @var member
	/// @description
	/// Attribute member has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///   Derived Union
	///
	/// A collection of NamedElements identifiable within the Namespace, either by being owned or by being introduced by importing or inheritance.
	///

	mutable std::vector<std::shared_ptr<UML::CommonStructure::NamedElement>>	_ownedMember;
	///
	/// @var ownedMember
	/// @description
	/// Attribute ownedMember has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///   Subsets attribute UML::CommonStructure::Namespace::member
	///   Derived
	///   Read Only
	///   Derived Union
	///
	/// A collection of NamedElements owned by the Namespace.
	///

	mutable std::vector<std::shared_ptr<UML::CommonStructure::Constraint>>	_ownedRule;
	///
	/// @var ownedRule
	/// @description
	/// Attribute ownedRule has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///
	/// Specifies a set of Constraints owned by this Namespace.
	///

	mutable std::vector<std::shared_ptr<UML::CommonStructure::PackageImport>>	_packageImport;
	///
	/// @var packageImport
	/// @description
	/// Attribute packageImport has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///   Subsets association A_source_directedRelationship
	///
	/// References the PackageImports owned by the Namespace.
	///

public:
	Namespace(void);
	///
	/// @var elementImport
	/// @description
	/// Attribute elementImport has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///   Subsets association A_source_directedRelationship
	///
	/// References the ElementImports owned by the Namespace.
	///
	virtual const std::vector<std::shared_ptr<UML::CommonStructure::ElementImport>> & 	getElementImport(void) const;

	virtual void	addElementImport(std::shared_ptr<UML::CommonStructure::ElementImport> newElementImport);
	virtual void	removeElementImport(std::shared_ptr<UML::CommonStructure::ElementImport> oldElementImport);
	virtual void	clearElementImport(void);

	///
	/// @var importedMember
	/// @description
	/// Attribute importedMember has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::member
	///   Derived
	///   Read Only
	///
	/// References the PackageableElements that are members of this Namespace as a result of either PackageImports or ElementImports.
	///
	virtual const std::vector<std::shared_ptr<UML::CommonStructure::PackageableElement>> & 	getImportedMember(void) const;

protected:
	virtual void	addImportedMember(std::shared_ptr<UML::CommonStructure::PackageableElement> newImportedMember);
	virtual void	removeImportedMember(std::shared_ptr<UML::CommonStructure::PackageableElement> oldImportedMember);
	virtual void	clearImportedMember(void);
public:
	///
	/// @var member
	/// @description
	/// Attribute member has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///   Derived Union
	///
	/// A collection of NamedElements identifiable within the Namespace, either by being owned or by being introduced by importing or inheritance.
	///
	virtual const std::vector<std::shared_ptr<UML::CommonStructure::NamedElement>> & 	getMember(void) const;

protected:
	virtual void	addMember(std::shared_ptr<UML::CommonStructure::NamedElement> newMember);
	virtual void	removeMember(std::shared_ptr<UML::CommonStructure::NamedElement> oldMember);
	virtual void	clearMember(void);
public:
	///
	/// @var ownedMember
	/// @description
	/// Attribute ownedMember has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///   Subsets attribute UML::CommonStructure::Namespace::member
	///   Derived
	///   Read Only
	///   Derived Union
	///
	/// A collection of NamedElements owned by the Namespace.
	///
	virtual const std::vector<std::shared_ptr<UML::CommonStructure::NamedElement>> & 	getOwnedMember(void) const;

protected:
	virtual void	addOwnedMember(std::shared_ptr<UML::CommonStructure::NamedElement> newOwnedMember);
	virtual void	removeOwnedMember(std::shared_ptr<UML::CommonStructure::NamedElement> oldOwnedMember);
	virtual void	clearOwnedMember(void);
public:
	///
	/// @var ownedRule
	/// @description
	/// Attribute ownedRule has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///
	/// Specifies a set of Constraints owned by this Namespace.
	///
	virtual const std::vector<std::shared_ptr<UML::CommonStructure::Constraint>> & 	getOwnedRule(void) const;

	virtual void	addOwnedRule(std::shared_ptr<UML::CommonStructure::Constraint> newOwnedRule);
	virtual void	removeOwnedRule(std::shared_ptr<UML::CommonStructure::Constraint> oldOwnedRule);
	virtual void	clearOwnedRule(void);

	///
	/// @var packageImport
	/// @description
	/// Attribute packageImport has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///   Subsets association A_source_directedRelationship
	///
	/// References the PackageImports owned by the Namespace.
	///
	virtual const std::vector<std::shared_ptr<UML::CommonStructure::PackageImport>> & 	getPackageImport(void) const;

	virtual void	addPackageImport(std::shared_ptr<UML::CommonStructure::PackageImport> newPackageImport);
	virtual void	removePackageImport(std::shared_ptr<UML::CommonStructure::PackageImport> oldPackageImport);
	virtual void	clearPackageImport(void);


	///
	/// @method excludeCollisions
	/// @return std::vector<std::shared_ptr<UML::CommonStructure::PackageableElement>>
	/// @param imps : const std::vector<std::shared_ptr<UML::CommonStructure::PackageableElement>> &
	/// @description
	///
	/// The query excludeCollisions() excludes from a set of PackageableElements any that would not be distinguishable from each other in this Namespace.
	///
	virtual std::vector<std::shared_ptr<UML::CommonStructure::PackageableElement>>	excludeCollisions(const std::vector<std::shared_ptr<UML::CommonStructure::PackageableElement>> & imps);

	///
	/// @method getNamesOfMember
	/// @return std::vector<std::string>
	/// @param element : const std::shared_ptr<UML::CommonStructure::NamedElement> &
	/// @description
	///
	/// The query getNamesOfMember() gives a set of all of the names that a member would have in a Namespace, taking importing into account. In general a member can have multiple names in a Namespace if it is imported more than once with different aliases.
	///
	virtual std::vector<std::string>	getNamesOfMember(const std::shared_ptr<UML::CommonStructure::NamedElement> & element);

	///
	/// @method importMembers
	/// @return std::vector<std::shared_ptr<UML::CommonStructure::PackageableElement>>
	/// @param imps : const std::vector<std::shared_ptr<UML::CommonStructure::PackageableElement>> &
	/// @description
	///
	/// The query importMembers() defines which of a set of PackageableElements are actually imported into the Namespace. This excludes hidden ones, i.e., those which have names that conflict with names of ownedMembers, and it also excludes PackageableElements that would have the indistinguishable names when imported.
	///
	virtual std::vector<std::shared_ptr<UML::CommonStructure::PackageableElement>>	importMembers(const std::vector<std::shared_ptr<UML::CommonStructure::PackageableElement>> & imps);

	///
	/// @method importedMember
	/// @return std::vector<std::shared_ptr<UML::CommonStructure::PackageableElement>>
	/// @description
	///
	/// The importedMember property is derived as the PackageableElements that are members of this Namespace as a result of either PackageImports or ElementImports.
	///
	virtual std::vector<std::shared_ptr<UML::CommonStructure::PackageableElement>>	importedMember(void);

	///
	/// @method membersAreDistinguishable
	/// @return bool
	/// @description
	///
	/// The Boolean query membersAreDistinguishable() determines whether all of the Namespace's members are distinguishable within it.
	///
	virtual bool	membersAreDistinguishable(void);
};

} // CommonStructure
} // UML

#endif // UML_COMMONSTRUCTURE_NAMESPACE
