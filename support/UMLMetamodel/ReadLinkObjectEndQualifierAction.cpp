///
/// @header UML::Actions::ReadLinkObjectEndQualifierAction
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
/// @class ReadLinkObjectEndQualifierAction
///
/// @description
///
/// A ReadLinkObjectEndQualifierAction is an Action that retrieves a qualifier end value from a link object.
///
/// Rule:  multiplicity_of_object
/// Description:
///	The multiplicity of the object InputPin is 1..1.
/// Body:
///	object.is(1,1)
///
/// Rule:  type_of_object
/// Description:
///	The type of the object InputPin is the AssociationClass that owns the Association end that has the given qualifier Property.
/// Body:
///	object.type = qualifier.associationEnd.association
///
/// Rule:  multiplicity_of_qualifier
/// Description:
///	The multiplicity of the qualifier Property is 1..1.
/// Body:
///	qualifier.is(1,1)
///
/// Rule:  ends_of_association
/// Description:
///	The ends of the Association must not be static.
/// Body:
///	qualifier.associationEnd.association.memberEnd->forAll(e | not e.isStatic)
///
/// Rule:  multiplicity_of_result
/// Description:
///	The multiplicity of the result OutputPin is 1..1.
/// Body:
///	result.is(1,1)
///
/// Rule:  same_type
/// Description:
///	The type of the result OutputPin is the same as the type of the qualifier Property.
/// Body:
///	result.type = qualifier.type
///
/// Rule:  association_of_association
/// Description:
///	The association of the Association end of the qualifier Property must be an AssociationClass.
/// Body:
///	qualifier.associationEnd.association.oclIsKindOf(AssociationClass)
///
/// Rule:  qualifier_attribute
/// Description:
///	The qualifier Property must be a qualifier of an Association end.
/// Body:
///	qualifier.associationEnd <> null
///

#include <ReadLinkObjectEndQualifierAction.h>

#include <InputPin.h>
#include <OutputPin.h>
#include <Property.h>

UML::Actions::ReadLinkObjectEndQualifierAction::ReadLinkObjectEndQualifierAction(void)
{
}

std::shared_ptr<UML::Actions::InputPin> UML::Actions::ReadLinkObjectEndQualifierAction::getObject(void) const
{
	return _object;
}

void UML::Actions::ReadLinkObjectEndQualifierAction::setObject(std::shared_ptr<UML::Actions::InputPin> newObject)
{
	_object	= newObject;

	addInput(newObject);
}

void UML::Actions::ReadLinkObjectEndQualifierAction::clearObject(void)
{
	removeInput(_object);

	_object.reset();
}

std::shared_ptr<UML::Classification::Property> UML::Actions::ReadLinkObjectEndQualifierAction::getQualifier(void) const
{
	return _qualifier;
}

void UML::Actions::ReadLinkObjectEndQualifierAction::setQualifier(std::shared_ptr<UML::Classification::Property> newQualifier)
{
	_qualifier	= newQualifier;
}

void UML::Actions::ReadLinkObjectEndQualifierAction::clearQualifier(void)
{
	_qualifier.reset();
}

std::shared_ptr<UML::Actions::OutputPin> UML::Actions::ReadLinkObjectEndQualifierAction::getResult(void) const
{
	return _result;
}

void UML::Actions::ReadLinkObjectEndQualifierAction::setResult(std::shared_ptr<UML::Actions::OutputPin> newResult)
{
	_result	= newResult;

	addOutput(newResult);
}

void UML::Actions::ReadLinkObjectEndQualifierAction::clearResult(void)
{
	removeOutput(_result);

	_result.reset();
}
