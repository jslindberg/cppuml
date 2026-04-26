///
/// @header UML::Actions::WriteVariableAction
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class WriteVariableAction
///
/// @description
///
/// WriteVariableAction is an abstract class for VariableActions that change Variable values.
///
/// Rule:  value_type
/// Description:
///	The type of the value InputPin must conform to the type of the variable.
/// Body:
///	value <> null implies value.type.conformsTo(variable.type)
///
/// Rule:  multiplicity
/// Description:
///	The multiplicity of the value InputPin is 1..1.
/// Body:
///	value<>null implies value.is(1,1)
///

#ifndef UML_ACTIONS_WRITEVARIABLEACTION
#define UML_ACTIONS_WRITEVARIABLEACTION

#include <VariableAction.h>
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
	}
}

namespace UML
{
namespace Actions
{

class WriteVariableAction :
  public virtual VariableAction
{
protected:
	mutable std::shared_ptr<UML::Actions::InputPin>	_value;
	///
	/// @var value
	/// @description
	/// Attribute value has the following properties:
	///   Subsets attribute UML::Actions::Action::input
	///
	/// The InputPin that gives the value to be added or removed from the Variable.
	///

public:
	WriteVariableAction(void);
	///
	/// @var value
	/// @description
	/// Attribute value has the following properties:
	///   Subsets attribute UML::Actions::Action::input
	///
	/// The InputPin that gives the value to be added or removed from the Variable.
	///
	virtual std::shared_ptr<UML::Actions::InputPin> 	getValue(void) const;

	virtual void	setValue(std::shared_ptr<UML::Actions::InputPin> newValue);
	virtual void	clearValue(void);

};

} // Actions
} // UML

#endif // UML_ACTIONS_WRITEVARIABLEACTION