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

#include <ReadSelfAction.h>

#include <OutputPin.h>

UML::Actions::ReadSelfAction::ReadSelfAction(void)
{
}

std::shared_ptr<UML::Actions::OutputPin> UML::Actions::ReadSelfAction::getResult(void) const
{
	return _result;
}

void UML::Actions::ReadSelfAction::setResult(std::shared_ptr<UML::Actions::OutputPin> newResult)
{
	_result	= newResult;

	addOutput(newResult);
}

void UML::Actions::ReadSelfAction::clearResult(void)
{
	removeOutput(_result);

	_result.reset();
}
