///
/// @header UML::Actions::LinkEndData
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
/// @class LinkEndData
///
/// @description
///
/// LinkEndData is an Element that identifies on end of a link to be read or written by a LinkAction. As a link (that is not a link object) cannot be passed as a runtime value to or from an Action, it is instead identified by its end objects and qualifier values, if any. A LinkEndData instance provides these values for a single Association end.
///
/// Rule:  same_type
/// Description:
///	The type of the value InputPin conforms to the type of the Association end.
/// Body:
///	value<>null implies value.type.conformsTo(end.type)
///
/// Rule:  multiplicity
/// Description:
///	The multiplicity of the value InputPin must be 1..1.
/// Body:
///	value<>null implies value.is(1,1)
///
/// Rule:  end_object_input_pin
/// Description:
///	The value InputPin is not also the qualifier value InputPin.
/// Body:
///	value->excludesAll(qualifier.value)
///
/// Rule:  property_is_association_end
/// Description:
///	The Property must be an Association memberEnd.
/// Body:
///	end.association <> null
///
/// Rule:  qualifiers
/// Description:
///	The qualifiers must be qualifiers of the Association end.
/// Body:
///	end.qualifier->includesAll(qualifier.qualifier)
///

#include <LinkEndData.h>

#include <Property.h>
#include <QualifierValue.h>
#include <InputPin.h>

UML::Actions::LinkEndData::LinkEndData(void)
{
}

std::shared_ptr<UML::Classification::Property> UML::Actions::LinkEndData::getEnd(void) const
{
	return _end;
}

void UML::Actions::LinkEndData::setEnd(std::shared_ptr<UML::Classification::Property> newEnd)
{
	_end	= newEnd;
}

void UML::Actions::LinkEndData::clearEnd(void)
{
	_end.reset();
}

const std::vector<std::shared_ptr<UML::Actions::QualifierValue>> & UML::Actions::LinkEndData::getQualifier(void) const
{
	return _qualifier;
}

void UML::Actions::LinkEndData::addQualifier(std::shared_ptr<UML::Actions::QualifierValue> newQualifier)
{
	for (std::vector<std::shared_ptr<UML::Actions::QualifierValue>>::iterator i = _qualifier.begin();
	  i != _qualifier.end();
	  i++)
		if (*i == newQualifier)
			return;

	_qualifier.push_back(newQualifier);

	addOwnedElement(newQualifier);
}

void UML::Actions::LinkEndData::removeQualifier(std::shared_ptr<UML::Actions::QualifierValue> oldQualifier)
{
	removeOwnedElement(oldQualifier);

	for (std::vector<std::shared_ptr<UML::Actions::QualifierValue>>::iterator i = _qualifier.begin();
	  i != _qualifier.end();
	  i++)
		if (*i == oldQualifier)
		{
			_qualifier.erase(i);
			return;
		}
}

void UML::Actions::LinkEndData::clearQualifier(void)
{
	for (std::vector<std::shared_ptr<UML::Actions::QualifierValue>>::iterator i = _qualifier.begin();
	  i != _qualifier.end();
	  i++)
	{
		removeOwnedElement(*i);
	}

	_qualifier.clear();
}

std::shared_ptr<UML::Actions::InputPin> UML::Actions::LinkEndData::getValue(void) const
{
	return _value;
}

void UML::Actions::LinkEndData::setValue(std::shared_ptr<UML::Actions::InputPin> newValue)
{
	_value	= newValue;
}

void UML::Actions::LinkEndData::clearValue(void)
{
	_value.reset();
}

std::vector<std::shared_ptr<UML::Actions::InputPin>> UML::Actions::LinkEndData::allPins(void)
{
	//
	// Behavior:
	//	result = (value->asBag()->union(qualifier.value))
	//
	return std::vector<std::shared_ptr<UML::Actions::InputPin>>();
}
