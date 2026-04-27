///
/// @header UML::Values::StringExpression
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
/// @class StringExpression
///
/// @description
///
/// A StringExpression is an Expression that specifies a String value that is derived by concatenating a sequence of operands with String values or a sequence of subExpressions, some of which might be template parameters.
///
/// Rule:  operands
/// Description:
///	All the operands of a StringExpression must be LiteralStrings
/// Body:
///	operand->forAll (oclIsKindOf (LiteralString))
///
/// Rule:  subexpressions
/// Description:
///	If a StringExpression has sub-expressions, it cannot have operands and vice versa (this avoids the problem of having to define a collating sequence between operands and subexpressions).
/// Body:
///	if subExpression->notEmpty() then operand->isEmpty() else operand->notEmpty() endif
///

#include <StringExpression.h>

#include <StringExpression.h>

UML::Values::StringExpression::StringExpression(void)
{
}

std::shared_ptr<UML::Values::StringExpression> UML::Values::StringExpression::getOwningExpression(void) const
{
	return _owningExpression;
}

void UML::Values::StringExpression::setOwningExpression(std::shared_ptr<UML::Values::StringExpression> newOwningExpression)
{
	_owningExpression	= newOwningExpression;

	setOwner(newOwningExpression);
}

void UML::Values::StringExpression::clearOwningExpression(void)
{

	_owningExpression.reset();
}

const std::vector<std::shared_ptr<UML::Values::StringExpression>> & UML::Values::StringExpression::getSubExpression(void) const
{
	return _subExpression;
}

void UML::Values::StringExpression::addSubExpression(std::shared_ptr<UML::Values::StringExpression> newSubExpression)
{
	for (std::vector<std::shared_ptr<UML::Values::StringExpression>>::iterator i = _subExpression.begin();
	  i != _subExpression.end();
	  i++)
		if (*i == newSubExpression)
			return;

	_subExpression.push_back(newSubExpression);

	addOwnedElement(newSubExpression);
}

void UML::Values::StringExpression::removeSubExpression(std::shared_ptr<UML::Values::StringExpression> oldSubExpression)
{
	removeOwnedElement(oldSubExpression);

	for (std::vector<std::shared_ptr<UML::Values::StringExpression>>::iterator i = _subExpression.begin();
	  i != _subExpression.end();
	  i++)
		if (*i == oldSubExpression)
		{
			_subExpression.erase(i);
			return;
		}
}

void UML::Values::StringExpression::clearSubExpression(void)
{
	for (std::vector<std::shared_ptr<UML::Values::StringExpression>>::iterator i = _subExpression.begin();
	  i != _subExpression.end();
	  i++)
	{
		removeOwnedElement(*i);
	}

	_subExpression.clear();
}

std::string UML::Values::StringExpression::stringValue(void)
{
	//
	// Behavior:
	//	result = (if subExpression->notEmpty()
	//	  then subExpression->iterate(se; stringValue: String = '' | stringValue.concat(se.stringValue()))
	//	  else operand->iterate(op; stringValue: String = '' | stringValue.concat(op.stringValue()))
	//	  endif)
	//
	return std::string();
}
