///
/// @header UML::Actions::ValuePin
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class ValuePin
///
/// @description
///
/// A ValuePin is an InputPin that provides a value by evaluating a ValueSpecification.
///
/// Rule:  no_incoming_edges
/// Description:
///	A ValuePin may have no incoming ActivityEdges.
/// Body:
///	incoming->isEmpty()
///
/// Rule:  compatible_type
/// Description:
///	The type of the value ValueSpecification must conform to the type of the ValuePin.
/// Body:
///	value.type.conformsTo(type)
///

#include <ValuePin.h>

#include <ValueSpecification.h>

UML::Actions::ValuePin::ValuePin(void)
{
}

std::shared_ptr<UML::Values::ValueSpecification> UML::Actions::ValuePin::getValue(void) const
{
	return _value;
}

void UML::Actions::ValuePin::setValue(std::shared_ptr<UML::Values::ValueSpecification> newValue)
{
	_value	= newValue;

	addOwnedElement(newValue);
}

void UML::Actions::ValuePin::clearValue(void)
{
	removeOwnedElement(_value);

	_value.reset();
}
