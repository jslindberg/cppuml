///
/// @header UML::Actions::VariableAction
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class VariableAction
///
/// @description
///
/// VariableAction is an abstract class for Actions that operate on a specified Variable.
///
/// Rule:  scope_of_variable
/// Description:
///	The VariableAction must be in the scope of the variable.
/// Body:
///	variable.isAccessibleBy(self)
///

#ifndef UML_ACTIONS_VARIABLEACTION
#define UML_ACTIONS_VARIABLEACTION

#include <Action.h>
#include <ActionsEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace Activities
	{
		class Variable;
	}
}

namespace UML
{
namespace Actions
{

class VariableAction :
  public virtual Action
{
protected:
	mutable std::shared_ptr<UML::Activities::Variable>	_variable;
	///
	/// @var variable
	/// @description
	/// Attribute variable has no special properties.
	///
	/// The Variable to be read or written.
	///

public:
	VariableAction(void);
	///
	/// @var variable
	/// @description
	/// Attribute variable has no special properties.
	///
	/// The Variable to be read or written.
	///
	virtual std::shared_ptr<UML::Activities::Variable> 	getVariable(void) const;

	virtual void	setVariable(std::shared_ptr<UML::Activities::Variable> newVariable);
	virtual void	clearVariable(void);

};

} // Actions
} // UML

#endif // UML_ACTIONS_VARIABLEACTION