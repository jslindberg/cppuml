///
/// @header UML::Actions::CreateLinkObjectAction
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class CreateLinkObjectAction
///
/// @description
///
/// A CreateLinkObjectAction is a CreateLinkAction for creating link objects (AssociationClasse instances).
///
/// Rule:  multiplicity
/// Description:
///	The multiplicity of the OutputPin is 1..1.
/// Body:
///	result.is(1,1)
///
/// Rule:  type_of_result
/// Description:
///	The type of the result OutputPin must be the same as the Association of the CreateLinkObjectAction.
/// Body:
///	result.type = association()
///
/// Rule:  association_class
/// Description:
///	The Association must be an AssociationClass.
/// Body:
///	self.association().oclIsKindOf(AssociationClass)
///

#include <CreateLinkObjectAction.h>

#include <OutputPin.h>

UML::Actions::CreateLinkObjectAction::CreateLinkObjectAction(void)
{
}

std::shared_ptr<UML::Actions::OutputPin> UML::Actions::CreateLinkObjectAction::getResult(void) const
{
	return _result;
}

void UML::Actions::CreateLinkObjectAction::setResult(std::shared_ptr<UML::Actions::OutputPin> newResult)
{
	_result	= newResult;

	addOutput(newResult);
}

void UML::Actions::CreateLinkObjectAction::clearResult(void)
{
	removeOutput(_result);

	_result.reset();
}
