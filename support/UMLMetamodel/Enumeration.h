///
/// @header UML::SimpleClassifiers::Enumeration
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
