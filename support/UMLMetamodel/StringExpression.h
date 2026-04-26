///
/// @header UML::Values::StringExpression
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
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

#ifndef UML_VALUES_STRINGEXPRESSION
#define UML_VALUES_STRINGEXPRESSION

#include <TemplateableElement.h>
#include <Expression.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace Values
	{
		class StringExpression;
	}
}

namespace UML
{
namespace Values
{

class StringExpression :
  public virtual UML::CommonStructure::TemplateableElement,
  public virtual Expression
{
protected:
	mutable std::shared_ptr<UML::Values::StringExpression>	_owningExpression;
	///
	/// @var owningExpression
	/// @description
	/// Attribute owningExpression has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::owner
	///
	/// The StringExpression of which this StringExpression is a subExpression.
	///

	mutable std::vector<std::shared_ptr<UML::Values::StringExpression>>	_subExpression;
	///
	/// @var subExpression
	/// @description
	/// Attribute subExpression has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///   Ordered
	///
	/// The StringExpressions that constitute this StringExpression.
	///

public:
	StringExpression(void);
	///
	/// @var owningExpression
	/// @description
	/// Attribute owningExpression has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::owner
	///
	/// The StringExpression of which this StringExpression is a subExpression.
	///
	virtual std::shared_ptr<UML::Values::StringExpression> 	getOwningExpression(void) const;

	virtual void	setOwningExpression(std::shared_ptr<UML::Values::StringExpression> newOwningExpression);
	virtual void	clearOwningExpression(void);

	///
	/// @var subExpression
	/// @description
	/// Attribute subExpression has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///   Ordered
	///
	/// The StringExpressions that constitute this StringExpression.
	///
	virtual const std::vector<std::shared_ptr<UML::Values::StringExpression>> & 	getSubExpression(void) const;

	virtual void	addSubExpression(std::shared_ptr<UML::Values::StringExpression> newSubExpression);
	virtual void	removeSubExpression(std::shared_ptr<UML::Values::StringExpression> oldSubExpression);
	virtual void	clearSubExpression(void);


	///
	/// @method stringValue
	/// @return std::string
	/// @description
	///
	/// The query stringValue() returns the String resulting from concatenating, in order, all the component String values of all the operands or subExpressions that are part of the StringExpression.
	///
	virtual std::string	stringValue(void);
};

} // Values
} // UML

#endif // UML_VALUES_STRINGEXPRESSION