///
/// @header UML::Actions::AddVariableValueAction
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class AddVariableValueAction
///
/// @description
///
/// An AddVariableValueAction is a WriteVariableAction for adding values to a Variable.
///
/// Rule:  required_value
/// Description:
///	A value InputPin is required.
/// Body:
///	value <> null
///
/// Rule:  insertAt_pin
/// Description:
///	AddVariableValueActions for ordered Variables must have a single InputPin for the insertion point with type UnlimtedNatural and multiplicity of 1..1 if isReplaceAll=false, otherwise the Action has no InputPin for the insertion point.
/// Body:
///	if not variable.isOrdered then insertAt = null
///	else 
///	  not isReplaceAll implies
///	  	insertAt<>null and 
///	  	insertAt->forAll(type=UnlimitedNatural and is(1,1.oclAsType(UnlimitedNatural)))
///	endif
///

#include <AddVariableValueAction.h>

#include <InputPin.h>

UML::Actions::AddVariableValueAction::AddVariableValueAction(void) :
  _isReplaceAll(false)
{
}

std::shared_ptr<UML::Actions::InputPin> UML::Actions::AddVariableValueAction::getInsertAt(void) const
{
	return _insertAt;
}

void UML::Actions::AddVariableValueAction::setInsertAt(std::shared_ptr<UML::Actions::InputPin> newInsertAt)
{
	_insertAt	= newInsertAt;

	addInput(newInsertAt);
}

void UML::Actions::AddVariableValueAction::clearInsertAt(void)
{
	removeInput(_insertAt);

	_insertAt.reset();
}

bool UML::Actions::AddVariableValueAction::getIsReplaceAll(void) const
{
	return _isReplaceAll;
}

void UML::Actions::AddVariableValueAction::setIsReplaceAll(bool newIsReplaceAll)
{
	_isReplaceAll	= newIsReplaceAll;
}

void UML::Actions::AddVariableValueAction::clearIsReplaceAll(void)
{
	_isReplaceAll	= false;
}
