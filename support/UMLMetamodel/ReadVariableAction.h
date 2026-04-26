///
/// @header UML::Actions::ReadVariableAction
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class ReadVariableAction
///
/// @description
///
/// A ReadVariableAction is a VariableAction that retrieves the values of a Variable.
///
/// Rule:  type_and_ordering
/// Description:
///	The type and ordering of the result OutputPin are the same as the type and ordering of the variable.
/// Body:
///	result.type =variable.type and 
///	result.isOrdered = variable.isOrdered
///
/// Rule:  compatible_multiplicity
/// Description:
///	The multiplicity of the variable must be compatible with the multiplicity of the output pin.
/// Body:
///	variable.compatibleWith(result)
///

#ifndef UML_ACTIONS_READVARIABLEACTION
#define UML_ACTIONS_READVARIABLEACTION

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
		class OutputPin;
	}
}

namespace UML
{
namespace Actions
{

class ReadVariableAction :
  public virtual VariableAction
{
protected:
	mutable std::shared_ptr<UML::Actions::OutputPin>	_result;
	///
	/// @var result
	/// @description
	/// Attribute result has the following properties:
	///   Subsets attribute UML::Actions::Action::output
	///
	/// The OutputPin on which the result values are placed.
	///

public:
	ReadVariableAction(void);
	///
	/// @var result
	/// @description
	/// Attribute result has the following properties:
	///   Subsets attribute UML::Actions::Action::output
	///
	/// The OutputPin on which the result values are placed.
	///
	virtual std::shared_ptr<UML::Actions::OutputPin> 	getResult(void) const;

	virtual void	setResult(std::shared_ptr<UML::Actions::OutputPin> newResult);
	virtual void	clearResult(void);

};

} // Actions
} // UML

#endif // UML_ACTIONS_READVARIABLEACTION