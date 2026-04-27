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

#include <Profile.h>

#include <ElementImport.h>
#include <PackageImport.h>

UML::Packages::Profile::Profile(void)
{
}

const std::vector<std::shared_ptr<UML::CommonStructure::ElementImport>> & UML::Packages::Profile::getMetaclassReference(void) const
{
	return _metaclassReference;
}

void UML::Packages::Profile::addMetaclassReference(std::shared_ptr<UML::CommonStructure::ElementImport> newMetaclassReference)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::ElementImport>>::iterator i = _metaclassReference.begin();
	  i != _metaclassReference.end();
	  i++)
		if (*i == newMetaclassReference)
			return;

	_metaclassReference.push_back(newMetaclassReference);

	addElementImport(newMetaclassReference);
}

void UML::Packages::Profile::removeMetaclassReference(std::shared_ptr<UML::CommonStructure::ElementImport> oldMetaclassReference)
{
	removeElementImport(oldMetaclassReference);

	for (std::vector<std::shared_ptr<UML::CommonStructure::ElementImport>>::iterator i = _metaclassReference.begin();
	  i != _metaclassReference.end();
	  i++)
		if (*i == oldMetaclassReference)
		{
			_metaclassReference.erase(i);
			return;
		}
}

void UML::Packages::Profile::clearMetaclassReference(void)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::ElementImport>>::iterator i = _metaclassReference.begin();
	  i != _metaclassReference.end();
	  i++)
	{
		removeElementImport(*i);
	}

	_metaclassReference.clear();
}

const std::vector<std::shared_ptr<UML::CommonStructure::PackageImport>> & UML::Packages::Profile::getMetamodelReference(void) const
{
	return _metamodelReference;
}

void UML::Packages::Profile::addMetamodelReference(std::shared_ptr<UML::CommonStructure::PackageImport> newMetamodelReference)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::PackageImport>>::iterator i = _metamodelReference.begin();
	  i != _metamodelReference.end();
	  i++)
		if (*i == newMetamodelReference)
			return;

	_metamodelReference.push_back(newMetamodelReference);

	addPackageImport(newMetamodelReference);
}

void UML::Packages::Profile::removeMetamodelReference(std::shared_ptr<UML::CommonStructure::PackageImport> oldMetamodelReference)
{
	removePackageImport(oldMetamodelReference);

	for (std::vector<std::shared_ptr<UML::CommonStructure::PackageImport>>::iterator i = _metamodelReference.begin();
	  i != _metamodelReference.end();
	  i++)
		if (*i == oldMetamodelReference)
		{
			_metamodelReference.erase(i);
			return;
		}
}

void UML::Packages::Profile::clearMetamodelReference(void)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::PackageImport>>::iterator i = _metamodelReference.begin();
	  i != _metamodelReference.end();
	  i++)
	{
		removePackageImport(*i);
	}

	_metamodelReference.clear();
}
