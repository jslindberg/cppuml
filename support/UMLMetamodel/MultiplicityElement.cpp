///
/// @header UML::CommonStructure::MultiplicityElement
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
/// @class MultiplicityElement
///
/// @description
///
/// A multiplicity is a definition of an inclusive interval of non-negative integers beginning with a lower bound and ending with a (possibly infinite) upper bound. A MultiplicityElement embeds this information to specify the allowable cardinalities for an instantiation of the Element.
///
/// Rule:  upper_ge_lower
/// Description:
///	The upper bound must be greater than or equal to the lower bound.
/// Body:
///	upperBound() >= lowerBound()
///
/// Rule:  lower_ge_0
/// Description:
///	The lower bound must be a non-negative integer literal.
/// Body:
///	lowerBound() >= 0
///
/// Rule:  value_specification_no_side_effects
/// Description:
///	If a non-literal ValueSpecification is used for lowerValue or upperValue, then evaluating that specification must not have side effects.
/// Body:
///	<empty>
///
/// Rule:  value_specification_constant
/// Description:
///	If a non-literal ValueSpecification is used for lowerValue or upperValue, then that specification must be a constant expression.
/// Body:
///	<empty>
///
/// Rule:  lower_is_integer
/// Description:
///	If it is not empty, then lowerValue must have an Integer value.
/// Body:
///	lowerValue <> null implies lowerValue.integerValue() <> null
///
/// Rule:  upper_is_unlimitedNatural
/// Description:
///	If it is not empty, then upperValue must have an UnlimitedNatural value.
/// Body:
///	upperValue <> null implies upperValue.unlimitedValue() <> null
///

#include <MultiplicityElement.h>

#include <ValueSpecification.h>
#include <MultiplicityElement.h>

UML::CommonStructure::MultiplicityElement::MultiplicityElement(void) :
  _isOrdered(false),
  _isUnique(false)
{
}

bool UML::CommonStructure::MultiplicityElement::getIsOrdered(void) const
{
	return _isOrdered;
}

void UML::CommonStructure::MultiplicityElement::setIsOrdered(bool newIsOrdered)
{
	_isOrdered	= newIsOrdered;
}

void UML::CommonStructure::MultiplicityElement::clearIsOrdered(void)
{
	_isOrdered	= false;
}

bool UML::CommonStructure::MultiplicityElement::getIsUnique(void) const
{
	return _isUnique;
}

void UML::CommonStructure::MultiplicityElement::setIsUnique(bool newIsUnique)
{
	_isUnique	= newIsUnique;
}

void UML::CommonStructure::MultiplicityElement::clearIsUnique(void)
{
	_isUnique	= false;
}

long UML::CommonStructure::MultiplicityElement::getLower(void) const
{
	return _lower;
}

void UML::CommonStructure::MultiplicityElement::setLower(long newLower)
{
	_lower	= newLower;
}

void UML::CommonStructure::MultiplicityElement::clearLower(void)
{
	_lower	= 0;
}

std::shared_ptr<UML::Values::ValueSpecification> UML::CommonStructure::MultiplicityElement::getLowerValue(void) const
{
	return _lowerValue;
}

void UML::CommonStructure::MultiplicityElement::setLowerValue(std::shared_ptr<UML::Values::ValueSpecification> newLowerValue)
{
	_lowerValue	= newLowerValue;

	addOwnedElement(newLowerValue);
}

void UML::CommonStructure::MultiplicityElement::clearLowerValue(void)
{
	removeOwnedElement(_lowerValue);

	_lowerValue.reset();
}

unsigned long UML::CommonStructure::MultiplicityElement::getUpper(void) const
{
	return _upper;
}

void UML::CommonStructure::MultiplicityElement::setUpper(unsigned long newUpper)
{
	_upper	= newUpper;
}

void UML::CommonStructure::MultiplicityElement::clearUpper(void)
{
	_upper	= 0;
}

std::shared_ptr<UML::Values::ValueSpecification> UML::CommonStructure::MultiplicityElement::getUpperValue(void) const
{
	return _upperValue;
}

void UML::CommonStructure::MultiplicityElement::setUpperValue(std::shared_ptr<UML::Values::ValueSpecification> newUpperValue)
{
	_upperValue	= newUpperValue;

	addOwnedElement(newUpperValue);
}

void UML::CommonStructure::MultiplicityElement::clearUpperValue(void)
{
	removeOwnedElement(_upperValue);

	_upperValue.reset();
}

bool UML::CommonStructure::MultiplicityElement::compatibleWith(const std::shared_ptr<UML::CommonStructure::MultiplicityElement> & other)
{
	//
	// Behavior:
	//	result = ((other.lowerBound() <= self.lowerBound()) and ((other.upperBound() = *) or (self.upperBound() <= other.upperBound())))
	//
	return 0;
}

bool UML::CommonStructure::MultiplicityElement::includesMultiplicity(const std::shared_ptr<UML::CommonStructure::MultiplicityElement> & M)
{
	//
	// Precondition:
	//	self.upperBound()->notEmpty() and self.lowerBound()->notEmpty() and M.upperBound()->notEmpty() and M.lowerBound()->notEmpty()
	//
	//
	// Behavior:
	//	self.upperBound()->notEmpty() and self.lowerBound()->notEmpty() and M.upperBound()->notEmpty() and M.lowerBound()->notEmpty()
	//
	//
	// Behavior:
	//	result = ((self.lowerBound() <= M.lowerBound()) and (self.upperBound() >= M.upperBound()))
	//
	return 0;
}

bool UML::CommonStructure::MultiplicityElement::is(const long & lowerbound,
	  const unsigned long & upperbound)
{
	//
	// Behavior:
	//	result = (lowerbound = self.lowerBound() and upperbound = self.upperBound())
	//
	return 0;
}

bool UML::CommonStructure::MultiplicityElement::isMultivalued(void)
{
	//
	// Precondition:
	//	upperBound()->notEmpty()
	//
	//
	// Behavior:
	//	upperBound()->notEmpty()
	//
	//
	// Behavior:
	//	result = (upperBound() > 1)
	//
	return 0;
}

long UML::CommonStructure::MultiplicityElement::lower(void)
{
	//
	// Behavior:
	//	result = (lowerBound())
	//
	return 0;
}

long UML::CommonStructure::MultiplicityElement::lowerBound(void)
{
	//
	// Behavior:
	//	result = (if (lowerValue=null or lowerValue.integerValue()=null) then 1 else lowerValue.integerValue() endif)
	//
	return 0;
}

unsigned long UML::CommonStructure::MultiplicityElement::upper(void)
{
	//
	// Behavior:
	//	result = (upperBound())
	//
	return 0;
}

unsigned long UML::CommonStructure::MultiplicityElement::upperBound(void)
{
	//
	// Behavior:
	//	result = (if (upperValue=null or upperValue.unlimitedValue()=null) then 1 else upperValue.unlimitedValue() endif)
	//
	return 0;
}
