///
/// @header UML::Values::Expression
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
/// @class Expression
///
/// @description
///
/// An Expression represents a node in an expression tree, which may be non-terminal or terminal. It defines a symbol, and has a possibly empty sequence of operands that are ValueSpecifications. It denotes a (possibly empty) set of values when evaluated in a context.
///

#include <Expression.h>

#include <ValueSpecification.h>

UML::Values::Expression::Expression(void)
{
}

const std::vector<std::shared_ptr<UML::Values::ValueSpecification>> & UML::Values::Expression::getOperand(void) const
{
	return _operand;
}

void UML::Values::Expression::addOperand(std::shared_ptr<UML::Values::ValueSpecification> newOperand)
{
	for (std::vector<std::shared_ptr<UML::Values::ValueSpecification>>::iterator i = _operand.begin();
	  i != _operand.end();
	  i++)
		if (*i == newOperand)
			return;

	_operand.push_back(newOperand);

	addOwnedElement(newOperand);
}

void UML::Values::Expression::removeOperand(std::shared_ptr<UML::Values::ValueSpecification> oldOperand)
{
	removeOwnedElement(oldOperand);

	for (std::vector<std::shared_ptr<UML::Values::ValueSpecification>>::iterator i = _operand.begin();
	  i != _operand.end();
	  i++)
		if (*i == oldOperand)
		{
			_operand.erase(i);
			return;
		}
}

void UML::Values::Expression::clearOperand(void)
{
	for (std::vector<std::shared_ptr<UML::Values::ValueSpecification>>::iterator i = _operand.begin();
	  i != _operand.end();
	  i++)
	{
		removeOwnedElement(*i);
	}

	_operand.clear();
}

const std::string & UML::Values::Expression::getSymbol(void) const
{
	return _symbol;
}

void UML::Values::Expression::setSymbol(const std::string & newSymbol)
{
	_symbol	= newSymbol;
}

void UML::Values::Expression::clearSymbol(void)
{
	_symbol.clear();
}
