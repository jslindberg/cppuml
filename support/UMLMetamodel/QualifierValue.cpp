///
/// @header UML::Actions::QualifierValue
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class QualifierValue
///
/// @description
///
/// A QualifierValue is an Element that is used as part of LinkEndData to provide the value for a single qualifier of the end given by the LinkEndData.
///
/// Rule:  multiplicity_of_qualifier
/// Description:
///	The multiplicity of the value InputPin is 1..1.
/// Body:
///	value.is(1,1)
///
/// Rule:  type_of_qualifier
/// Description:
///	The type of the value InputPin conforms to the type of the qualifier Property.
/// Body:
///	value.type.conformsTo(qualifier.type)
///
/// Rule:  qualifier_attribute
/// Description:
///	The qualifier must be a qualifier of the Association end of the linkEndData that owns this QualifierValue.
/// Body:
///	linkEndData.end.qualifier->includes(qualifier)
///

#include <QualifierValue.h>

#include <Property.h>
#include <InputPin.h>

UML::Actions::QualifierValue::QualifierValue(void)
{
}

std::shared_ptr<UML::Classification::Property> UML::Actions::QualifierValue::getQualifier(void) const
{
	return _qualifier;
}

void UML::Actions::QualifierValue::setQualifier(std::shared_ptr<UML::Classification::Property> newQualifier)
{
	_qualifier	= newQualifier;
}

void UML::Actions::QualifierValue::clearQualifier(void)
{
	_qualifier.reset();
}

std::shared_ptr<UML::Actions::InputPin> UML::Actions::QualifierValue::getValue(void) const
{
	return _value;
}

void UML::Actions::QualifierValue::setValue(std::shared_ptr<UML::Actions::InputPin> newValue)
{
	_value	= newValue;
}

void UML::Actions::QualifierValue::clearValue(void)
{
	_value.reset();
}
