///
/// @header UML::Actions::ClearAssociationAction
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
