///
/// @header UML::Classification::Slot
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
/// @class Slot
///
/// @description
///
/// A Slot designates that an entity modeled by an InstanceSpecification has a value or values for a specific StructuralFeature.
///

#ifndef UML_CLASSIFICATION_SLOT
#define UML_CLASSIFICATION_SLOT

#include <Element.h>
#include <ClassificationEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace Classification
	{
		class StructuralFeature;
		class InstanceSpecification;
	}
	namespace Values
	{
		class ValueSpecification;
	}
}

namespace UML
{
namespace Classification
{

class Slot :
  public virtual UML::CommonStructure::Element
{
protected:
	mutable std::shared_ptr<UML::Classification::StructuralFeature>	_definingFeature;
	///
	/// @var definingFeature
	/// @description
	/// Attribute definingFeature has no special properties.
	///
	/// The StructuralFeature that specifies the values that may be held by the Slot.
	///

	mutable std::shared_ptr<UML::Classification::InstanceSpecification>	_owningInstance;
	///
	/// @var owningInstance
	/// @description
	/// Attribute owningInstance has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::owner
	///
	/// The InstanceSpecification that owns this Slot.
	///

	mutable std::vector<std::shared_ptr<UML::Values::ValueSpecification>>	_value;
	///
	/// @var value
	/// @description
	/// Attribute value has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///   Ordered
	///
	/// The value or values held by the Slot.
	///

public:
	Slot(void);
	///
	/// @var definingFeature
	/// @description
	/// Attribute definingFeature has no special properties.
	///
	/// The StructuralFeature that specifies the values that may be held by the Slot.
	///
	virtual std::shared_ptr<UML::Classification::StructuralFeature> 	getDefiningFeature(void) const;

	virtual void	setDefiningFeature(std::shared_ptr<UML::Classification::StructuralFeature> newDefiningFeature);
	virtual void	clearDefiningFeature(void);

	///
	/// @var owningInstance
	/// @description
	/// Attribute owningInstance has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::owner
	///
	/// The InstanceSpecification that owns this Slot.
	///
	virtual std::shared_ptr<UML::Classification::InstanceSpecification> 	getOwningInstance(void) const;

	virtual void	setOwningInstance(std::shared_ptr<UML::Classification::InstanceSpecification> newOwningInstance);
	virtual void	clearOwningInstance(void);

	///
	/// @var value
	/// @description
	/// Attribute value has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///   Ordered
	///
	/// The value or values held by the Slot.
	///
	virtual const std::vector<std::shared_ptr<UML::Values::ValueSpecification>> & 	getValue(void) const;

	virtual void	addValue(std::shared_ptr<UML::Values::ValueSpecification> newValue);
	virtual void	removeValue(std::shared_ptr<UML::Values::ValueSpecification> oldValue);
	virtual void	clearValue(void);

};

} // Classification
} // UML

#endif // UML_CLASSIFICATION_SLOT
