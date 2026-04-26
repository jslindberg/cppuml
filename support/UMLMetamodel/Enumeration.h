///
/// @header UML::SimpleClassifiers::Enumeration
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class Enumeration
///
/// @description
///
/// An Enumeration is a DataType whose values are enumerated in the model as EnumerationLiterals.
///
/// Rule:  immutable
/// Body:
///	ownedAttribute->forAll(isReadOnly)
///

#ifndef UML_SIMPLECLASSIFIERS_ENUMERATION
#define UML_SIMPLECLASSIFIERS_ENUMERATION

#include <DataType.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace SimpleClassifiers
	{
		class EnumerationLiteral;
	}
}

namespace UML
{
namespace SimpleClassifiers
{

class Enumeration :
  public virtual DataType
{
protected:
	mutable std::vector<std::shared_ptr<UML::SimpleClassifiers::EnumerationLiteral>>	_ownedLiteral;
	///
	/// @var ownedLiteral
	/// @description
	/// Attribute ownedLiteral has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///   Ordered
	///
	/// The ordered set of literals owned by this Enumeration.
	///

public:
	Enumeration(void);
	///
	/// @var ownedLiteral
	/// @description
	/// Attribute ownedLiteral has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///   Ordered
	///
	/// The ordered set of literals owned by this Enumeration.
	///
	virtual const std::vector<std::shared_ptr<UML::SimpleClassifiers::EnumerationLiteral>> & 	getOwnedLiteral(void) const;

	virtual void	addOwnedLiteral(std::shared_ptr<UML::SimpleClassifiers::EnumerationLiteral> newOwnedLiteral);
	virtual void	removeOwnedLiteral(std::shared_ptr<UML::SimpleClassifiers::EnumerationLiteral> oldOwnedLiteral);
	virtual void	clearOwnedLiteral(void);

};

} // SimpleClassifiers
} // UML

#endif // UML_SIMPLECLASSIFIERS_ENUMERATION