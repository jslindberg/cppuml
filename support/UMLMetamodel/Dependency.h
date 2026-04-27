///
/// @header UML::CommonStructure::Dependency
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
/// @class Dependency
///
/// @description
///
/// A Dependency is a Relationship that signifies that a single model Element or a set of model Elements requires other model Elements for their specification or implementation. This means that the complete semantics of the client Element(s) are either semantically or structurally dependent on the definition of the supplier Element(s).
///

#ifndef UML_COMMONSTRUCTURE_DEPENDENCY
#define UML_COMMONSTRUCTURE_DEPENDENCY

#include <DirectedRelationship.h>
#include <PackageableElement.h>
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
		class NamedElement;
	}
}

namespace UML
{
namespace CommonStructure
{

class Dependency :
  public virtual DirectedRelationship,
  public virtual PackageableElement
{
protected:
	mutable std::vector<std::shared_ptr<UML::CommonStructure::NamedElement>>	_client;
	///
	/// @var client
	/// @description
	/// Attribute client has the following properties:
	///   Subsets attribute UML::CommonStructure::DirectedRelationship::source
	///
	/// The Element(s) dependent on the supplier Element(s). In some cases (such as a trace Abstraction) the assignment of direction (that is, the designation of the client Element) is at the discretion of the modeler and is a stipulation.
	///

	mutable std::vector<std::shared_ptr<UML::CommonStructure::NamedElement>>	_supplier;
	///
	/// @var supplier
	/// @description
	/// Attribute supplier has the following properties:
	///   Subsets attribute UML::CommonStructure::DirectedRelationship::target
	///
	/// The Element(s) on which the client Element(s) depend in some respect. The modeler may stipulate a sense of Dependency direction suitable for their domain.
	///

public:
	Dependency(void);
	///
	/// @var client
	/// @description
	/// Attribute client has the following properties:
	///   Subsets attribute UML::CommonStructure::DirectedRelationship::source
	///
	/// The Element(s) dependent on the supplier Element(s). In some cases (such as a trace Abstraction) the assignment of direction (that is, the designation of the client Element) is at the discretion of the modeler and is a stipulation.
	///
	virtual const std::vector<std::shared_ptr<UML::CommonStructure::NamedElement>> & 	getClient(void) const;

	virtual void	addClient(std::shared_ptr<UML::CommonStructure::NamedElement> newClient);
	virtual void	removeClient(std::shared_ptr<UML::CommonStructure::NamedElement> oldClient);
	virtual void	clearClient(void);

	///
	/// @var supplier
	/// @description
	/// Attribute supplier has the following properties:
	///   Subsets attribute UML::CommonStructure::DirectedRelationship::target
	///
	/// The Element(s) on which the client Element(s) depend in some respect. The modeler may stipulate a sense of Dependency direction suitable for their domain.
	///
	virtual const std::vector<std::shared_ptr<UML::CommonStructure::NamedElement>> & 	getSupplier(void) const;

	virtual void	addSupplier(std::shared_ptr<UML::CommonStructure::NamedElement> newSupplier);
	virtual void	removeSupplier(std::shared_ptr<UML::CommonStructure::NamedElement> oldSupplier);
	virtual void	clearSupplier(void);

};

} // CommonStructure
} // UML

#endif // UML_COMMONSTRUCTURE_DEPENDENCY
