///
/// @header UML::Packages::Profile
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
/// @class Profile
///
/// @description
///
/// A profile defines limited extensions to a reference metamodel with the purpose of adapting the metamodel to a specific platform or domain.
///
/// Rule:  metaclass_reference_not_specialized
/// Description:
///	An element imported as a metaclassReference is not specialized or generalized in a Profile.
/// Body:
///	metaclassReference.importedElement->
///		select(c | c.oclIsKindOf(Classifier) and
///			(c.oclAsType(Classifier).allParents()->collect(namespace)->includes(self)))->isEmpty()
///	and 
///	packagedElement->
///	    select(oclIsKindOf(Classifier))->collect(oclAsType(Classifier).allParents())->
///	       intersection(metaclassReference.importedElement->select(oclIsKindOf(Classifier))->collect(oclAsType(Classifier)))->isEmpty()
///
/// Rule:  references_same_metamodel
/// Description:
///	All elements imported either as metaclassReferences or through metamodelReferences are members of the same base reference metamodel.
/// Body:
///	metamodelReference.importedPackage.elementImport.importedElement.allOwningPackages()->
///	  union(metaclassReference.importedElement.allOwningPackages() )->notEmpty()
///

#ifndef UML_PACKAGES_PROFILE
#define UML_PACKAGES_PROFILE

#include <Package.h>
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
		class PackageImport;
	}
}

namespace UML
{
namespace Packages
{

class Profile :
  public virtual Package
{
protected:
	mutable std::vector<std::shared_ptr<UML::CommonStructure::ElementImport>>	_metaclassReference;
	///
	/// @var metaclassReference
	/// @description
	/// Attribute metaclassReference has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::elementImport
	///
	/// References a metaclass that may be extended.
	///

	mutable std::vector<std::shared_ptr<UML::CommonStructure::PackageImport>>	_metamodelReference;
	///
	/// @var metamodelReference
	/// @description
	/// Attribute metamodelReference has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::packageImport
	///
	/// References a package containing (directly or indirectly) metaclasses that may be extended.
	///

public:
	Profile(void);
	///
	/// @var metaclassReference
	/// @description
	/// Attribute metaclassReference has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::elementImport
	///
	/// References a metaclass that may be extended.
	///
	virtual const std::vector<std::shared_ptr<UML::CommonStructure::ElementImport>> & 	getMetaclassReference(void) const;

	virtual void	addMetaclassReference(std::shared_ptr<UML::CommonStructure::ElementImport> newMetaclassReference);
	virtual void	removeMetaclassReference(std::shared_ptr<UML::CommonStructure::ElementImport> oldMetaclassReference);
	virtual void	clearMetaclassReference(void);

	///
	/// @var metamodelReference
	/// @description
	/// Attribute metamodelReference has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::packageImport
	///
	/// References a package containing (directly or indirectly) metaclasses that may be extended.
	///
	virtual const std::vector<std::shared_ptr<UML::CommonStructure::PackageImport>> & 	getMetamodelReference(void) const;

	virtual void	addMetamodelReference(std::shared_ptr<UML::CommonStructure::PackageImport> newMetamodelReference);
	virtual void	removeMetamodelReference(std::shared_ptr<UML::CommonStructure::PackageImport> oldMetamodelReference);
	virtual void	clearMetamodelReference(void);

};

} // Packages
} // UML

#endif // UML_PACKAGES_PROFILE
