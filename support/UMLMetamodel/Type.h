///
/// @header UML::CommonStructure::Type
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class Type
///
/// @description
///
/// A Type constrains the values represented by a TypedElement.
///

#ifndef UML_COMMONSTRUCTURE_TYPE
#define UML_COMMONSTRUCTURE_TYPE

#include <PackageableElement.h>
#include <CommonStructureEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace Packages
	{
		class Package;
	}
	namespace CommonStructure
	{
		class Type;
	}
}

namespace UML
{
namespace CommonStructure
{

class Type :
  public virtual PackageableElement
{
protected:
	mutable std::shared_ptr<UML::Packages::Package>	_package;
	///
	/// @var package
	/// @description
	/// Attribute package has the following properties:
	///   Subsets association A_packagedElement_owningPackage
	///
	/// Specifies the owning Package of this Type, if any.
	///

public:
	Type(void);
	///
	/// @var package
	/// @description
	/// Attribute package has the following properties:
	///   Subsets association A_packagedElement_owningPackage
	///
	/// Specifies the owning Package of this Type, if any.
	///
	virtual std::shared_ptr<UML::Packages::Package> 	getPackage(void) const;

	virtual void	setPackage(std::shared_ptr<UML::Packages::Package> newPackage);
	virtual void	clearPackage(void);


	///
	/// @method conformsTo
	/// @return bool
	/// @param other : const std::shared_ptr<UML::CommonStructure::Type> &
	/// @description
	///
	/// The query conformsTo() gives true for a Type that conforms to another. By default, two Types do not conform to each other. This query is intended to be redefined for specific conformance situations.
	///
	virtual bool	conformsTo(const std::shared_ptr<UML::CommonStructure::Type> & other);
};

} // CommonStructure
} // UML

#endif // UML_COMMONSTRUCTURE_TYPE