///
/// @header UML::Actions::ReadSelfAction
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class ReadSelfAction
///
/// @description
///
/// A ReadSelfAction is an Action that retrieves the context object of the Behavior execution within which the ReadSelfAction execution is taking place.
///
/// Rule:  contained
/// Description:
///	A ReadSelfAction must have a context Classifier.
/// Body:
///	_'context' <> null
///
/// Rule:  multiplicity
/// Description:
///	The multiplicity of the result OutputPin is 1..1.
/// Body:
///	result.is(1,1)
///
/// Rule:  not_static
/// Description:
///	If the ReadSelfAction is contained in an Behavior that is acting as a method, then the Operation of the method must not be static.
/// Body:
///	let behavior: Behavior = self.containingBehavior() in
///	behavior.specification<>null implies not behavior.specification.isStatic
///
/// Rule:  type
/// Description:
///	The type of the result OutputPin is the context Classifier.
/// Body:
///	result.type = _'context'
///

#ifndef UML_ACTIONS_READSELFACTION
#define UML_ACTIONS_READSELFACTION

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
}

namespace UML
{
namespace Actions
{

class ReadSelfAction :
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
	/// The OutputPin on which the context object is placed.
	///

public:
	ReadSelfAction(void);
	///
	/// @var result
	/// @description
	/// Attribute result has the following properties:
	///   Subsets attribute UML::Actions::Action::output
	///
	/// The OutputPin on which the context object is placed.
	///
	virtual std::shared_ptr<UML::Actions::OutputPin> 	getResult(void) const;

	virtual void	setResult(std::shared_ptr<UML::Actions::OutputPin> newResult);
	virtual void	clearResult(void);

};

} // Actions
} // UML

#endif // UML_ACTIONS_READSELFACTION