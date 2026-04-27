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

#include <NamedElement.h>

#include <Dependency.h>
#include <Namespace.h>
#include <NamedElement.h>
#include <StringExpression.h>
#include <Package.h>

UML::CommonStructure::NamedElement::NamedElement(void)
{
}

const std::vector<std::shared_ptr<UML::CommonStructure::Dependency>> & UML::CommonStructure::NamedElement::getClientDependency(void) const
{
	return _clientDependency;
}

void UML::CommonStructure::NamedElement::addClientDependency(std::shared_ptr<UML::CommonStructure::Dependency> newClientDependency)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::Dependency>>::iterator i = _clientDependency.begin();
	  i != _clientDependency.end();
	  i++)
		if (*i == newClientDependency)
			return;

	_clientDependency.push_back(newClientDependency);

	// Attribute ClientDependency subsets the unnavigable association directedRelationship
}

void UML::CommonStructure::NamedElement::removeClientDependency(std::shared_ptr<UML::CommonStructure::Dependency> oldClientDependency)
{
	// Attribute ClientDependency subsets the unnavigable association directedRelationship

	for (std::vector<std::shared_ptr<UML::CommonStructure::Dependency>>::iterator i = _clientDependency.begin();
	  i != _clientDependency.end();
	  i++)
		if (*i == oldClientDependency)
		{
			_clientDependency.erase(i);
			return;
		}
}

void UML::CommonStructure::NamedElement::clearClientDependency(void)
{
		// Attribute ClientDependency subsets the unnavigable association directedRelationship

	_clientDependency.clear();
}

const std::string & UML::CommonStructure::NamedElement::getName(void) const
{
	return _name;
}

void UML::CommonStructure::NamedElement::setName(const std::string & newName)
{
	_name	= newName;
}

void UML::CommonStructure::NamedElement::clearName(void)
{
	_name.clear();
}

std::shared_ptr<UML::Values::StringExpression> UML::CommonStructure::NamedElement::getNameExpression(void) const
{
	return _nameExpression;
}

void UML::CommonStructure::NamedElement::setNameExpression(std::shared_ptr<UML::Values::StringExpression> newNameExpression)
{
	_nameExpression	= newNameExpression;

	addOwnedElement(newNameExpression);
}

void UML::CommonStructure::NamedElement::clearNameExpression(void)
{
	removeOwnedElement(_nameExpression);

	_nameExpression.reset();
}

std::shared_ptr<UML::CommonStructure::Namespace> UML::CommonStructure::NamedElement::getNamespaceKW(void) const
{
	return _namespaceKW;
}

void UML::CommonStructure::NamedElement::setNamespaceKW(std::shared_ptr<UML::CommonStructure::Namespace> newNamespaceKW)
{
	_namespaceKW	= newNamespaceKW;

	setOwner(newNamespaceKW);
	// Attribute NamespaceKW subsets the unnavigable association memberNamespace
}

void UML::CommonStructure::NamedElement::clearNamespaceKW(void)
{
	// Attribute NamespaceKW subsets the unnavigable association memberNamespace

	_namespaceKW.reset();
}

const std::string & UML::CommonStructure::NamedElement::getQualifiedName(void) const
{
	return _qualifiedName;
}

void UML::CommonStructure::NamedElement::setQualifiedName(const std::string & newQualifiedName)
{
	_qualifiedName	= newQualifiedName;
}

void UML::CommonStructure::NamedElement::clearQualifiedName(void)
{
	_qualifiedName.clear();
}

UML::CommonStructure::VisibilityKind UML::CommonStructure::NamedElement::getVisibility(void) const
{
	return _visibility;
}

void UML::CommonStructure::NamedElement::setVisibility(VisibilityKind newVisibility)
{
	_visibility	= newVisibility;
}

std::vector<std::shared_ptr<UML::CommonStructure::Namespace>> UML::CommonStructure::NamedElement::allNamespaces(void)
{
	//
	// Behavior:
	//	result = (if owner.oclIsKindOf(TemplateParameter) and
	//	    owner.oclAsType(TemplateParameter).signature.template.oclIsKindOf(Namespace) then
	//	      let enclosingNamespace : Namespace =
	//	        owner.oclAsType(TemplateParameter).signature.template.oclAsType(Namespace) in
	//	          enclosingNamespace.allNamespaces()->prepend(enclosingNamespace)
	//	  else
	//	    if namespace->isEmpty()
	//	      then OrderedSet{}
	//	    else
	//	      namespace.allNamespaces()->prepend(namespace)
	//	    endif
	//	  endif)
	//
	return std::vector<std::shared_ptr<UML::CommonStructure::Namespace>>();
}

std::vector<std::shared_ptr<UML::Packages::Package>> UML::CommonStructure::NamedElement::allOwningPackages(void)
{
	//
	// Behavior:
	//	result = (if namespace.oclIsKindOf(Package)
	//	  then
	//	    let owningPackage : Package = namespace.oclAsType(Package) in
	//	      owningPackage->union(owningPackage.allOwningPackages())
	//	  else
	//	    null
	//	  endif)
	//
	return std::vector<std::shared_ptr<UML::Packages::Package>>();
}

bool UML::CommonStructure::NamedElement::isDistinguishableFrom(const std::shared_ptr<UML::CommonStructure::NamedElement> & n,
	  const std::shared_ptr<UML::CommonStructure::Namespace> & ns)
{
	//
	// Behavior:
	//	result = ((self.oclIsKindOf(n.oclType()) or n.oclIsKindOf(self.oclType())) implies
	//	      ns.getNamesOfMember(self)->intersection(ns.getNamesOfMember(n))->isEmpty()
	//	  )
	//
	return 0;
}

std::string UML::CommonStructure::NamedElement::qualifiedName(void)
{
	//
	// Behavior:
	//	result = (if self.name <> null and self.allNamespaces()->select( ns | ns.name=null )->isEmpty()
	//	  then 
	//	      self.allNamespaces()->iterate( ns : Namespace; agg: String = self.name | ns.name.concat(self.separator()).concat(agg))
	//	  else
	//	     null
	//	  endif)
	//
	return std::string();
}

std::string UML::CommonStructure::NamedElement::separator(void)
{
	//
	// Behavior:
	//	result = ('::')
	//
	return std::string();
}

std::vector<std::shared_ptr<UML::CommonStructure::Dependency>> UML::CommonStructure::NamedElement::clientDependency(void)
{
	//
	// Behavior:
	//	result = (Dependency.allInstances()->select(d | d.client->includes(self)))
	//
	return std::vector<std::shared_ptr<UML::CommonStructure::Dependency>>();
}
