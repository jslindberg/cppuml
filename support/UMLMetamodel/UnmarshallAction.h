///
/// @header UML::Actions::UnmarshallAction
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
/// @class UnmarshallAction
///
/// @description
///
/// An UnmarshallAction is an Action that retrieves the values of the StructuralFeatures of an object and places them on OutputPins. 
///
/// Rule:  structural_feature
/// Description:
///	The unmarshallType must have at least one StructuralFeature.
/// Body:
///	unmarshallType.allAttributes()->size() >= 1
///
/// Rule:  number_of_result
/// Description:
///	The number of result outputPins must be the same as the number of attributes of the unmarshallType.
/// Body:
///	unmarshallType.allAttributes()->size() = result->size()
///
/// Rule:  type_ordering_and_multiplicity
/// Description:
///	The type, ordering and multiplicity of each attribute of the unmarshallType must be compatible with the type, ordering and multiplicity of the corresponding result OutputPin.
/// Body:
///	let attribute:OrderedSet(Property) = unmarshallType.allAttributes() in
///	Sequence{1..result->size()}->forAll(i | 
///		attribute->at(i).type.conformsTo(result->at(i).type) and
///		attribute->at(i).isOrdered=result->at(i).isOrdered and
///		attribute->at(i).compatibleWith(result->at(i)))
///
/// Rule:  multiplicity_of_object
/// Description:
///	The multiplicity of the object InputPin is 1..1
/// Body:
///	object.is(1,1)
///
/// Rule:  object_type
/// Description:
///	The type of the object InputPin conform to the unmarshallType.
/// Body:
///	object.type.conformsTo(unmarshallType)
///

#ifndef UML_ACTIONS_UNMARSHALLACTION
#define UML_ACTIONS_UNMARSHALLACTION

#include <Action.h>
#include <ActionsEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace Actions
	{
		class InputPin;
		class OutputPin;
	}
	namespace Classification
	{
		class Classifier;
	}
}

namespace UML
{
namespace Actions
{

class UnmarshallAction :
  public virtual Action
{
protected:
	mutable std::shared_ptr<UML::Actions::InputPin>	_object;
	///
	/// @var object
	/// @description
	/// Attribute object has the following properties:
	///   Subsets attribute UML::Actions::Action::input
	///
	/// The InputPin that gives the object to be unmarshalled.
	///

	mutable std::vector<std::shared_ptr<UML::Actions::OutputPin>>	_result;
	///
	/// @var result
	/// @description
	/// Attribute result has the following properties:
	///   Subsets attribute UML::Actions::Action::output
	///   Ordered
	///
	/// The OutputPins on which are placed the values of the StructuralFeatures of the input object.
	///

	mutable std::shared_ptr<UML::Classification::Classifier>	_unmarshallType;
	///
	/// @var unmarshallType
	/// @description
	/// Attribute unmarshallType has no special properties.
	///
	/// The type of the object to be unmarshalled.
	///

public:
	UnmarshallAction(void);
	///
	/// @var object
	/// @description
	/// Attribute object has the following properties:
	///   Subsets attribute UML::Actions::Action::input
	///
	/// The InputPin that gives the object to be unmarshalled.
	///
	virtual std::shared_ptr<UML::Actions::InputPin> 	getObject(void) const;

	virtual void	setObject(std::shared_ptr<UML::Actions::InputPin> newObject);
	virtual void	clearObject(void);

	///
	/// @var result
	/// @description
	/// Attribute result has the following properties:
	///   Subsets attribute UML::Actions::Action::output
	///   Ordered
	///
	/// The OutputPins on which are placed the values of the StructuralFeatures of the input object.
	///
	virtual const std::vector<std::shared_ptr<UML::Actions::OutputPin>> & 	getResult(void) const;

	virtual void	addResult(std::shared_ptr<UML::Actions::OutputPin> newResult);
	virtual void	removeResult(std::shared_ptr<UML::Actions::OutputPin> oldResult);
	virtual void	clearResult(void);

	///
	/// @var unmarshallType
	/// @description
	/// Attribute unmarshallType has no special properties.
	///
	/// The type of the object to be unmarshalled.
	///
	virtual std::shared_ptr<UML::Classification::Classifier> 	getUnmarshallType(void) const;

	virtual void	setUnmarshallType(std::shared_ptr<UML::Classification::Classifier> newUnmarshallType);
	virtual void	clearUnmarshallType(void);

};

} // Actions
} // UML

#endif // UML_ACTIONS_UNMARSHALLACTION
