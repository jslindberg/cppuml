///
/// @header UML::Actions::WriteStructuralFeatureAction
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
/// @class WriteStructuralFeatureAction
///
/// @description
///
/// WriteStructuralFeatureAction is an abstract class for StructuralFeatureActions that change StructuralFeature values.
///
/// Rule:  multiplicity_of_result
/// Description:
///	The multiplicity of the result OutputPin must be 1..1.
/// Body:
///	result <> null implies result.is(1,1)
///
/// Rule:  type_of_value
/// Description:
///	The type of the value InputPin must conform to the type of the structuralFeature.
/// Body:
///	value <> null implies value.type.conformsTo(structuralFeature.type)
///
/// Rule:  multiplicity_of_value
/// Description:
///	The multiplicity of the value InputPin is 1..1.
/// Body:
///	value<>null implies value.is(1,1)
///
/// Rule:  type_of_result
/// Description:
///	The type of the result OutputPin is the same as the type of the inherited object InputPin.
/// Body:
///	result <> null implies result.type = object.type
///

#ifndef UML_ACTIONS_WRITESTRUCTURALFEATUREACTION
#define UML_ACTIONS_WRITESTRUCTURALFEATUREACTION

#include <StructuralFeatureAction.h>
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
		class OutputPin;
		class InputPin;
	}
}

namespace UML
{
namespace Actions
{

class WriteStructuralFeatureAction :
  public virtual StructuralFeatureAction
{
protected:
	mutable std::shared_ptr<UML::Actions::OutputPin>	_result;
	///
	/// @var result
	/// @description
	/// Attribute result has the following properties:
	///   Subsets attribute UML::Actions::Action::output
	///
	/// The OutputPin on which is put the input object as modified by the WriteStructuralFeatureAction.
	///

	mutable std::shared_ptr<UML::Actions::InputPin>	_value;
	///
	/// @var value
	/// @description
	/// Attribute value has the following properties:
	///   Subsets attribute UML::Actions::Action::input
	///
	/// The InputPin that provides the value to be added or removed from the StructuralFeature.
	///

public:
	WriteStructuralFeatureAction(void);
	///
	/// @var result
	/// @description
	/// Attribute result has the following properties:
	///   Subsets attribute UML::Actions::Action::output
	///
	/// The OutputPin on which is put the input object as modified by the WriteStructuralFeatureAction.
	///
	virtual std::shared_ptr<UML::Actions::OutputPin> 	getResult(void) const;

	virtual void	setResult(std::shared_ptr<UML::Actions::OutputPin> newResult);
	virtual void	clearResult(void);

	///
	/// @var value
	/// @description
	/// Attribute value has the following properties:
	///   Subsets attribute UML::Actions::Action::input
	///
	/// The InputPin that provides the value to be added or removed from the StructuralFeature.
	///
	virtual std::shared_ptr<UML::Actions::InputPin> 	getValue(void) const;

	virtual void	setValue(std::shared_ptr<UML::Actions::InputPin> newValue);
	virtual void	clearValue(void);

};

} // Actions
} // UML

#endif // UML_ACTIONS_WRITESTRUCTURALFEATUREACTION
