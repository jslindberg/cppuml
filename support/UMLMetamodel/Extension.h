///
/// @header UML::Packages::Extension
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
/// @class Extension
///
/// @description
///
/// An extension is used to indicate that the properties of a metaclass are extended through a stereotype, and gives the ability to flexibly add (and later remove) stereotypes to classes.
///
/// Rule:  non_owned_end
/// Description:
///	The non-owned end of an Extension is typed by a Class.
/// Body:
///	metaclassEnd()->notEmpty() and metaclassEnd().type.oclIsKindOf(Class)
///
/// Rule:  is_binary
/// Description:
///	An Extension is binary, i.e., it has only two memberEnds.
/// Body:
///	memberEnd->size() = 2
///

#ifndef UML_PACKAGES_EXTENSION
#define UML_PACKAGES_EXTENSION

#include <Association.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace StructuredClassifiers
	{
		class Class;
	}
	namespace Packages
	{
		class ExtensionEnd;
	}
	namespace Classification
	{
		class Property;
	}
}

namespace UML
{
namespace Packages
{

class Extension :
  public virtual UML::StructuredClassifiers::Association
{
protected:
	bool	_isRequired;
	///
	/// @var isRequired
	/// @description
	/// Attribute isRequired has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///
	/// Indicates whether an instance of the extending stereotype must be created when an instance of the extended class is created. The attribute value is derived from the value of the lower property of the ExtensionEnd referenced by Extension::ownedEnd; a lower value of 1 means that isRequired is true, but otherwise it is false. Since the default value of ExtensionEnd::lower is 0, the default value of isRequired is false.
	///

	mutable std::shared_ptr<UML::StructuredClassifiers::Class>	_metaclass;
	///
	/// @var metaclass
	/// @description
	/// Attribute metaclass has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///
	/// References the Class that is extended through an Extension. The property is derived from the type of the memberEnd that is not the ownedEnd.
	///

	mutable std::shared_ptr<UML::Packages::ExtensionEnd>	_ownedEnd;
	///
	/// @var ownedEnd
	/// @description
	/// Attribute ownedEnd has the following properties:
	///   Redefines attribute UML::StructuredClassifiers::Association::_ownedEnd
	///
	/// References the end of the extension that is typed by a Stereotype.
	///

public:
	Extension(void);
	///
	/// @var isRequired
	/// @description
	/// Attribute isRequired has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///
	/// Indicates whether an instance of the extending stereotype must be created when an instance of the extended class is created. The attribute value is derived from the value of the lower property of the ExtensionEnd referenced by Extension::ownedEnd; a lower value of 1 means that isRequired is true, but otherwise it is false. Since the default value of ExtensionEnd::lower is 0, the default value of isRequired is false.
	///
	virtual bool 	getIsRequired(void) const;

protected:
	virtual void	setIsRequired(bool newIsRequired);
	virtual void	clearIsRequired(void);
public:
	///
	/// @var metaclass
	/// @description
	/// Attribute metaclass has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///
	/// References the Class that is extended through an Extension. The property is derived from the type of the memberEnd that is not the ownedEnd.
	///
	virtual std::shared_ptr<UML::StructuredClassifiers::Class> 	getMetaclass(void) const;

protected:
	virtual void	setMetaclass(std::shared_ptr<UML::StructuredClassifiers::Class> newMetaclass);
	virtual void	clearMetaclass(void);
public:
	///
	/// @var ownedEnd
	/// @description
	/// Attribute ownedEnd has the following properties:
	///   Redefines attribute UML::StructuredClassifiers::Association::_ownedEnd
	///
	/// References the end of the extension that is typed by a Stereotype.
	///
	virtual std::shared_ptr<UML::Packages::ExtensionEnd> 	getOwnedEndRedefined(void) const;

	virtual void	setOwnedEndRedefined(std::shared_ptr<UML::Packages::ExtensionEnd> newOwnedEnd);
	virtual void	clearOwnedEndRedefined(void);


	///
	/// @method isRequired
	/// @return bool
	/// @description
	///
	/// The query isRequired() is true if the owned end has a multiplicity with the lower bound of 1.
	///
	virtual bool	isRequired(void);

	///
	/// @method metaclass
	/// @return std::shared_ptr<UML::StructuredClassifiers::Class>
	/// @description
	///
	/// The query metaclass() returns the metaclass that is being extended (as opposed to the extending stereotype).
	///
	virtual std::shared_ptr<UML::StructuredClassifiers::Class>	metaclass(void);

	///
	/// @method metaclassEnd
	/// @return std::shared_ptr<UML::Classification::Property>
	/// @description
	///
	/// The query metaclassEnd() returns the Property that is typed by a metaclass (as opposed to a stereotype).
	///
	virtual std::shared_ptr<UML::Classification::Property>	metaclassEnd(void);
};

} // Packages
} // UML

#endif // UML_PACKAGES_EXTENSION
