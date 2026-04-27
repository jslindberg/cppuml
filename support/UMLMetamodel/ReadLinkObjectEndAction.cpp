///
/// @header UML::Actions::ReadLinkObjectEndAction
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
/// @class ReadLinkObjectEndAction
///
/// @description
///
/// A ReadLinkObjectEndAction is an Action that retrieves an end object from a link object.
///
/// Rule:  property
/// Description:
///	The end Property must be an Association memberEnd.
/// Body:
///	end.association <> null
///
/// Rule:  multiplicity_of_object
/// Description:
///	The multiplicity of the object InputPin is 1..1.
/// Body:
///	object.is(1,1)
///
/// Rule:  ends_of_association
/// Description:
///	The ends of the association must not be static.
/// Body:
///	end.association.memberEnd->forAll(e | not e.isStatic)
///
/// Rule:  type_of_result
/// Description:
///	The type of the result OutputPin is the same as the type of the end Property.
/// Body:
///	result.type = end.type
///
/// Rule:  multiplicity_of_result
/// Description:
///	The multiplicity of the result OutputPin is 1..1.
/// Body:
///	result.is(1,1)
///
/// Rule:  type_of_object
/// Description:
///	The type of the object InputPin is the AssociationClass that owns the end Property.
/// Body:
///	object.type = end.association
///
/// Rule:  association_of_association
/// Description:
///	The association of the end must be an AssociationClass.
/// Body:
///	end.association.oclIsKindOf(AssociationClass)
///

#include <ReadLinkObjectEndAction.h>

#include <Property.h>
#include <InputPin.h>
#include <OutputPin.h>

UML::Actions::ReadLinkObjectEndAction::ReadLinkObjectEndAction(void)
{
}

std::shared_ptr<UML::Classification::Property> UML::Actions::ReadLinkObjectEndAction::getEnd(void) const
{
	return _end;
}

void UML::Actions::ReadLinkObjectEndAction::setEnd(std::shared_ptr<UML::Classification::Property> newEnd)
{
	_end	= newEnd;
}

void UML::Actions::ReadLinkObjectEndAction::clearEnd(void)
{
	_end.reset();
}

std::shared_ptr<UML::Actions::InputPin> UML::Actions::ReadLinkObjectEndAction::getObject(void) const
{
	return _object;
}

void UML::Actions::ReadLinkObjectEndAction::setObject(std::shared_ptr<UML::Actions::InputPin> newObject)
{
	_object	= newObject;

	addInput(newObject);
}

void UML::Actions::ReadLinkObjectEndAction::clearObject(void)
{
	removeInput(_object);

	_object.reset();
}

std::shared_ptr<UML::Actions::OutputPin> UML::Actions::ReadLinkObjectEndAction::getResult(void) const
{
	return _result;
}

void UML::Actions::ReadLinkObjectEndAction::setResult(std::shared_ptr<UML::Actions::OutputPin> newResult)
{
	_result	= newResult;

	addOutput(newResult);
}

void UML::Actions::ReadLinkObjectEndAction::clearResult(void)
{
	removeOutput(_result);

	_result.reset();
}
