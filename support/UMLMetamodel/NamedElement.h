///
/// @header UML::CommonStructure::NamedElement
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
/// @class NamedElement
///
/// @description
///
/// A NamedElement is an Element in a model that may have a name. The name may be given directly and/or via the use of a StringExpression.
///
/// Rule:  visibility_needs_ownership
/// Description:
///	If a NamedElement is owned by something other than a Namespace, it does not have a visibility. One that is not owned by anything (and hence must be a Package, as this is the only kind of NamedElement that overrides mustBeOwned()) may have a visibility.
/// Body:
///	(namespace = null and owner <> null) implies visibility = null
///
/// Rule:  has_qualified_name
/// Description:
///	When there is a name, and all of the containing Namespaces have a name, the qualifiedName is constructed from the name of the NamedElement and the names of the containing Namespaces.
/// Body:
///	(name <> null and allNamespaces()->select(ns | ns.name = null)->isEmpty()) implies
///	  qualifiedName = allNamespaces()->iterate( ns : Namespace; agg: String = name | ns.name.concat(self.separator()).concat(agg))
///
/// Rule:  has_no_qualified_name
/// Description:
///	If there is no name, or one of the containing Namespaces has no name, there is no qualifiedName.
/// Body:
///	name=null or allNamespaces()->select( ns | ns.name=null )->notEmpty() implies qualifiedName = null
///

#ifndef UML_COMMONSTRUCTURE_NAMEDELEMENT
#define UML_COMMONSTRUCTURE_NAMEDELEMENT

#include <Element.h>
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
		class Dependency;
		class Namespace;
		class NamedElement;
	}
	namespace Values
	{
		class StringExpression;
	}
	namespace Packages
	{
		class Package;
	}
}

namespace UML
{
namespace CommonStructure
{

class NamedElement :
  public virtual Element
{
protected:
	mutable std::vector<std::shared_ptr<UML::CommonStructure::Dependency>>	_clientDependency;
	///
	/// @var clientDependency
	/// @description
	/// Attribute clientDependency has the following properties:
	///   Subsets association A_source_directedRelationship
	///   Derived
	///
	/// Indicates the Dependencies that reference this NamedElement as a client.
	///

	std::string	_name;
	///
	/// @var name
	/// @description
	/// Attribute name has no special properties.
	///
	/// The name of the NamedElement.
	///

	mutable std::shared_ptr<UML::Values::StringExpression>	_nameExpression;
	///
	/// @var nameExpression
	/// @description
	/// Attribute nameExpression has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// The StringExpression used to define the name of this NamedElement.
	///

	mutable std::shared_ptr<UML::CommonStructure::Namespace>	_namespaceKW;
	///
	/// @var namespace
	/// @description
	/// Attribute namespace has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::owner
	///   Subsets association A_member_memberNamespace
	///   Derived
	///   Read Only
	///   Derived Union
	///
	/// Specifies the Namespace that owns the NamedElement.
	///

	std::string	_qualifiedName;
	///
	/// @var qualifiedName
	/// @description
	/// Attribute qualifiedName has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///
	/// A name that allows the NamedElement to be identified within a hierarchy of nested Namespaces. It is constructed from the names of the containing Namespaces starting at the root of the hierarchy and ending with the name of the NamedElement itself.
	///

	VisibilityKind	_visibility;
	///
	/// @var visibility
	/// @description
	/// Attribute visibility has no special properties.
	///
	/// Determines whether and how the NamedElement is visible outside its owning Namespace.
	///

public:
	NamedElement(void);
	///
	/// @var clientDependency
	/// @description
	/// Attribute clientDependency has the following properties:
	///   Subsets association A_source_directedRelationship
	///   Derived
	///
	/// Indicates the Dependencies that reference this NamedElement as a client.
	///
	virtual const std::vector<std::shared_ptr<UML::CommonStructure::Dependency>> & 	getClientDependency(void) const;

protected:
	virtual void	addClientDependency(std::shared_ptr<UML::CommonStructure::Dependency> newClientDependency);
	virtual void	removeClientDependency(std::shared_ptr<UML::CommonStructure::Dependency> oldClientDependency);
	virtual void	clearClientDependency(void);
public:
	///
	/// @var name
	/// @description
	/// Attribute name has no special properties.
	///
	/// The name of the NamedElement.
	///
	virtual const std::string & 	getName(void) const;

	virtual void	setName(const std::string & newName);
	virtual void	clearName(void);

	///
	/// @var nameExpression
	/// @description
	/// Attribute nameExpression has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// The StringExpression used to define the name of this NamedElement.
	///
	virtual std::shared_ptr<UML::Values::StringExpression> 	getNameExpression(void) const;

	virtual void	setNameExpression(std::shared_ptr<UML::Values::StringExpression> newNameExpression);
	virtual void	clearNameExpression(void);

	///
	/// @var namespace
	/// @description
	/// Attribute namespace has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::owner
	///   Subsets association A_member_memberNamespace
	///   Derived
	///   Read Only
	///   Derived Union
	///
	/// Specifies the Namespace that owns the NamedElement.
	///
	virtual std::shared_ptr<UML::CommonStructure::Namespace> 	getNamespaceKW(void) const;

protected:
	virtual void	setNamespaceKW(std::shared_ptr<UML::CommonStructure::Namespace> newNamespaceKW);
	virtual void	clearNamespaceKW(void);
public:
	///
	/// @var qualifiedName
	/// @description
	/// Attribute qualifiedName has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///
	/// A name that allows the NamedElement to be identified within a hierarchy of nested Namespaces. It is constructed from the names of the containing Namespaces starting at the root of the hierarchy and ending with the name of the NamedElement itself.
	///
	virtual const std::string & 	getQualifiedName(void) const;

protected:
	virtual void	setQualifiedName(const std::string & newQualifiedName);
	virtual void	clearQualifiedName(void);
public:
	///
	/// @var visibility
	/// @description
	/// Attribute visibility has no special properties.
	///
	/// Determines whether and how the NamedElement is visible outside its owning Namespace.
	///
	virtual VisibilityKind 	getVisibility(void) const;

	virtual void	setVisibility(VisibilityKind newVisibility);


	///
	/// @method allNamespaces
	/// @return std::vector<std::shared_ptr<UML::CommonStructure::Namespace>>
	/// @description
	///
	/// The query allNamespaces() gives the sequence of Namespaces in which the NamedElement is nested, working outwards.
	///
	virtual std::vector<std::shared_ptr<UML::CommonStructure::Namespace>>	allNamespaces(void);

	///
	/// @method allOwningPackages
	/// @return std::vector<std::shared_ptr<UML::Packages::Package>>
	/// @description
	///
	/// The query allOwningPackages() returns the set of all the enclosing Namespaces of this NamedElement, working outwards, that are Packages, up to but not including the first such Namespace that is not a Package.
	///
	virtual std::vector<std::shared_ptr<UML::Packages::Package>>	allOwningPackages(void);

	///
	/// @method isDistinguishableFrom
	/// @return bool
	/// @param n : const std::shared_ptr<UML::CommonStructure::NamedElement> &
	/// @param ns : const std::shared_ptr<UML::CommonStructure::Namespace> &
	/// @description
	///
	/// The query isDistinguishableFrom() determines whether two NamedElements may logically co-exist within a Namespace. By default, two named elements are distinguishable if (a) they have types neither of which is a kind of the other or (b) they have different names.
	///
	virtual bool	isDistinguishableFrom(const std::shared_ptr<UML::CommonStructure::NamedElement> & n,
	  const std::shared_ptr<UML::CommonStructure::Namespace> & ns);

	///
	/// @method qualifiedName
	/// @return std::string
	/// @description
	///
	/// When a NamedElement has a name, and all of its containing Namespaces have a name, the qualifiedName is constructed from the name of the NamedElement and the names of the containing Namespaces.
	///
	virtual std::string	qualifiedName(void);

	///
	/// @method separator
	/// @return std::string
	/// @description
	///
	/// The query separator() gives the string that is used to separate names when constructing a qualifiedName.
	///
	virtual std::string	separator(void);

	///
	/// @method clientDependency
	/// @return std::vector<std::shared_ptr<UML::CommonStructure::Dependency>>
	///
	virtual std::vector<std::shared_ptr<UML::CommonStructure::Dependency>>	clientDependency(void);
};

} // CommonStructure
} // UML

#endif // UML_COMMONSTRUCTURE_NAMEDELEMENT
