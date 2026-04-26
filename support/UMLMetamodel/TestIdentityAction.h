///
/// @header UML::Actions::TestIdentityAction
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class TestIdentityAction
///
/// @description
///
/// A TestIdentityAction is an Action that tests if two values are identical objects.
///
/// Rule:  multiplicity
/// Description:
///	The multiplicity of the InputPins is 1..1.
/// Body:
///	first.is(1,1) and second.is(1,1)
///
/// Rule:  no_type
/// Description:
///	The InputPins have no type.
/// Body:
///	first.type= null and second.type = null
///
/// Rule:  result_is_boolean
/// Description:
///	The type of the result OutputPin is Boolean. 
/// Body:
///	result.type=Boolean
///

#ifndef UML_ACTIONS_TESTIDENTITYACTION
#define UML_ACTIONS_TESTIDENTITYACTION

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
}

namespace UML
{
namespace Actions
{

class TestIdentityAction :
  public virtual Action
{
protected:
	mutable std::shared_ptr<UML::Actions::InputPin>	_first;
	///
	/// @var first
	/// @description
	/// Attribute first has the following properties:
	///   Subsets attribute UML::Actions::Action::input
	///
	/// The InputPin on which the first input object is placed.
	///

	mutable std::shared_ptr<UML::Actions::OutputPin>	_result;
	///
	/// @var result
	/// @description
	/// Attribute result has the following properties:
	///   Subsets attribute UML::Actions::Action::output
	///
	/// The OutputPin whose Boolean value indicates whether the two input objects are identical.
	///

	mutable std::shared_ptr<UML::Actions::InputPin>	_second;
	///
	/// @var second
	/// @description
	/// Attribute second has the following properties:
	///   Subsets attribute UML::Actions::Action::input
	///
	/// The OutputPin on which the second input object is placed.
	///

public:
	TestIdentityAction(void);
	///
	/// @var first
	/// @description
	/// Attribute first has the following properties:
	///   Subsets attribute UML::Actions::Action::input
	///
	/// The InputPin on which the first input object is placed.
	///
	virtual std::shared_ptr<UML::Actions::InputPin> 	getFirst(void) const;

	virtual void	setFirst(std::shared_ptr<UML::Actions::InputPin> newFirst);
	virtual void	clearFirst(void);

	///
	/// @var result
	/// @description
	/// Attribute result has the following properties:
	///   Subsets attribute UML::Actions::Action::output
	///
	/// The OutputPin whose Boolean value indicates whether the two input objects are identical.
	///
	virtual std::shared_ptr<UML::Actions::OutputPin> 	getResult(void) const;

	virtual void	setResult(std::shared_ptr<UML::Actions::OutputPin> newResult);
	virtual void	clearResult(void);

	///
	/// @var second
	/// @description
	/// Attribute second has the following properties:
	///   Subsets attribute UML::Actions::Action::input
	///
	/// The OutputPin on which the second input object is placed.
	///
	virtual std::shared_ptr<UML::Actions::InputPin> 	getSecond(void) const;

	virtual void	setSecond(std::shared_ptr<UML::Actions::InputPin> newSecond);
	virtual void	clearSecond(void);

};

} // Actions
} // UML

#endif // UML_ACTIONS_TESTIDENTITYACTION