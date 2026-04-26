///
/// @header UML::Actions::ClearAssociationAction
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class ClearAssociationAction
///
/// @description
///
/// A ClearAssociationAction is an Action that destroys all links of an Association in which a particular object participates.
///
/// Rule:  multiplicity
/// Description:
///	The multiplicity of the object InputPin is 1..1.
/// Body:
///	object.is(1,1)
///
/// Rule:  same_type
/// Description:
///	The type of the InputPin must conform to the type of at least one of the memberEnds of the association.
/// Body:
///	association.memberEnd->exists(self.object.type.conformsTo(type))
///

#include <ClearAssociationAction.h>

#include <Association.h>
#include <InputPin.h>

UML::Actions::ClearAssociationAction::ClearAssociationAction(void)
{
}

std::shared_ptr<UML::StructuredClassifiers::Association> UML::Actions::ClearAssociationAction::getAssociation(void) const
{
	return _association;
}

void UML::Actions::ClearAssociationAction::setAssociation(std::shared_ptr<UML::StructuredClassifiers::Association> newAssociation)
{
	_association	= newAssociation;
}

void UML::Actions::ClearAssociationAction::clearAssociation(void)
{
	_association.reset();
}

std::shared_ptr<UML::Actions::InputPin> UML::Actions::ClearAssociationAction::getObject(void) const
{
	return _object;
}

void UML::Actions::ClearAssociationAction::setObject(std::shared_ptr<UML::Actions::InputPin> newObject)
{
	_object	= newObject;

	addInput(newObject);
}

void UML::Actions::ClearAssociationAction::clearObject(void)
{
	removeInput(_object);

	_object.reset();
}
