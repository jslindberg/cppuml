///
/// @header UML::Actions::ValueSpecificationAction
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
/// @class ValueSpecificationAction
///
/// @description
///
/// A ValueSpecificationAction is an Action that evaluates a ValueSpecification and provides a result.
///
/// Rule:  multiplicity
/// Description:
///	The multiplicity of the result OutputPin is 1..1
/// Body:
///	result.is(1,1)
///
/// Rule:  compatible_type
/// Description:
///	The type of the value ValueSpecification must conform to the type of the result OutputPin.
/// Body:
///	value.type.conformsTo(result.type)
///

#ifndef UML_ACTIONS_VALUESPECIFICATIONACTION
#define UML_ACTIONS_VALUESPECIFICATIONACTION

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
		class OutputPin;
	}
	namespace Values
	{
		class ValueSpecification;
	}
}

namespace UML
{
namespace Actions
{

class ValueSpecificationAction :
  public virtual Action
{
protected:
	mutable std::shared_ptr<UML::Actions::OutputPin>	_result;
	///
	/// @var result
	/// @description
	/// Attribute result has the following properties:
	///   Subsets attribute UML::Actions::Action::output
	///
	/// The OutputPin on which the result value is placed.
	///

	mutable std::shared_ptr<UML::Values::ValueSpecification>	_value;
	///
	/// @var value
	/// @description
	/// Attribute value has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// The ValueSpecification to be evaluated.
	///

public:
	ValueSpecificationAction(void);
	///
	/// @var result
	/// @description
	/// Attribute result has the following properties:
	///   Subsets attribute UML::Actions::Action::output
	///
	/// The OutputPin on which the result value is placed.
	///
	virtual std::shared_ptr<UML::Actions::OutputPin> 	getResult(void) const;

	virtual void	setResult(std::shared_ptr<UML::Actions::OutputPin> newResult);
	virtual void	clearResult(void);

	///
	/// @var value
	/// @description
	/// Attribute value has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// The ValueSpecification to be evaluated.
	///
	virtual std::shared_ptr<UML::Values::ValueSpecification> 	getValue(void) const;

	virtual void	setValue(std::shared_ptr<UML::Values::ValueSpecification> newValue);
	virtual void	clearValue(void);

};

} // Actions
} // UML

#endif // UML_ACTIONS_VALUESPECIFICATIONACTION
