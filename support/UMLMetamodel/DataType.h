///
/// @header UML::SimpleClassifiers::DataType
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
/// @class DataType
///
/// @description
///
/// A DataType is a type whose instances are identified only by their value.
///

#ifndef UML_SIMPLECLASSIFIERS_DATATYPE
#define UML_SIMPLECLASSIFIERS_DATATYPE

#include <Classifier.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace Classification
	{
		class Property;
		class Operation;
	}
}

namespace UML
{
namespace SimpleClassifiers
{

class DataType :
  public virtual UML::Classification::Classifier
{
protected:
	mutable std::vector<std::shared_ptr<UML::Classification::Property>>	_ownedAttribute;
	///
	/// @var ownedAttribute
	/// @description
	/// Attribute ownedAttribute has the following properties:
	///   Subsets attribute UML::Classification::Classifier::attribute
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///   Ordered
	///
	/// The attributes owned by the DataType.
	///

	mutable std::vector<std::shared_ptr<UML::Classification::Operation>>	_ownedOperation;
	///
	/// @var ownedOperation
	/// @description
	/// Attribute ownedOperation has the following properties:
	///   Subsets attribute UML::Classification::Classifier::feature
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///   Subsets association A_redefinitionContext_redefinableElement
	///   Ordered
	///
	/// The Operations owned by the DataType.
	///

public:
	DataType(void);
	///
	/// @var ownedAttribute
	/// @description
	/// Attribute ownedAttribute has the following properties:
	///   Subsets attribute UML::Classification::Classifier::attribute
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///   Ordered
	///
	/// The attributes owned by the DataType.
	///
	virtual const std::vector<std::shared_ptr<UML::Classification::Property>> & 	getOwnedAttribute(void) const;

	virtual void	addOwnedAttribute(std::shared_ptr<UML::Classification::Property> newOwnedAttribute);
	virtual void	removeOwnedAttribute(std::shared_ptr<UML::Classification::Property> oldOwnedAttribute);
	virtual void	clearOwnedAttribute(void);

	///
	/// @var ownedOperation
	/// @description
	/// Attribute ownedOperation has the following properties:
	///   Subsets attribute UML::Classification::Classifier::feature
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///   Subsets association A_redefinitionContext_redefinableElement
	///   Ordered
	///
	/// The Operations owned by the DataType.
	///
	virtual const std::vector<std::shared_ptr<UML::Classification::Operation>> & 	getOwnedOperation(void) const;

	virtual void	addOwnedOperation(std::shared_ptr<UML::Classification::Operation> newOwnedOperation);
	virtual void	removeOwnedOperation(std::shared_ptr<UML::Classification::Operation> oldOwnedOperation);
	virtual void	clearOwnedOperation(void);

};

} // SimpleClassifiers
} // UML

#endif // UML_SIMPLECLASSIFIERS_DATATYPE
