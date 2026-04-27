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

#ifndef UML_VALUES_EXPRESSION
#define UML_VALUES_EXPRESSION

#include <ValueSpecification.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace Values
	{
		class ValueSpecification;
	}
}

namespace UML
{
namespace Values
{

class Expression :
  public virtual ValueSpecification
{
protected:
	mutable std::vector<std::shared_ptr<UML::Values::ValueSpecification>>	_operand;
	///
	/// @var operand
	/// @description
	/// Attribute operand has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///   Ordered
	///
	/// Specifies a sequence of operand ValueSpecifications.
	///

	std::string	_symbol;
	///
	/// @var symbol
	/// @description
	/// Attribute symbol has no special properties.
	///
	/// The symbol associated with this node in the expression tree.
	///

public:
	Expression(void);
	///
	/// @var operand
	/// @description
	/// Attribute operand has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///   Ordered
	///
	/// Specifies a sequence of operand ValueSpecifications.
	///
	virtual const std::vector<std::shared_ptr<UML::Values::ValueSpecification>> & 	getOperand(void) const;

	virtual void	addOperand(std::shared_ptr<UML::Values::ValueSpecification> newOperand);
	virtual void	removeOperand(std::shared_ptr<UML::Values::ValueSpecification> oldOperand);
	virtual void	clearOperand(void);

	///
	/// @var symbol
	/// @description
	/// Attribute symbol has no special properties.
	///
	/// The symbol associated with this node in the expression tree.
	///
	virtual const std::string & 	getSymbol(void) const;

	virtual void	setSymbol(const std::string & newSymbol);
	virtual void	clearSymbol(void);

};

} // Values
} // UML

#endif // UML_VALUES_EXPRESSION
