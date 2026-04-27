///
/// @header UML::Values::OpaqueExpression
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
/// @class OpaqueExpression
///
/// @description
///
/// An OpaqueExpression is a ValueSpecification that specifies the computation of a collection of values either in terms of a UML Behavior or based on a textual statement in a language other than UML
///
/// Rule:  language_body_size
/// Description:
///	If the language attribute is not empty, then the size of the body and language arrays must be the same.
/// Body:
///	language->notEmpty() implies (_'body'->size() = language->size())
///
/// Rule:  one_return_result_parameter
/// Description:
///	The behavior must have exactly one return result parameter.
/// Body:
///	behavior <> null implies
///	   behavior.ownedParameter->select(direction=ParameterDirectionKind::return)->size() = 1
///
/// Rule:  only_in_or_return_parameters
/// Description:
///	The behavior may only have non-stream in or return parameters.
/// Body:
///	behavior <> null implies behavior.ownedParameter->forAll(not isStream and
///	(direction=ParameterDirectionKind::in or direction=ParameterDirectionKind::return))
///

#ifndef UML_VALUES_OPAQUEEXPRESSION
#define UML_VALUES_OPAQUEEXPRESSION

#include <ValueSpecification.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace CommonBehavior
	{
		class Behavior;
	}
	namespace Classification
	{
		class Parameter;
	}
}

namespace UML
{
namespace Values
{

//
// @var OpaqueExpression
// A Comment
//
// @description
// A Description
//
class OpaqueExpression :
  public virtual ValueSpecification
{
protected:
	mutable std::shared_ptr<UML::CommonBehavior::Behavior>	_behavior;
	///
	/// @var behavior
	/// @description
	/// Attribute behavior has no special properties.
	///
	/// Specifies the behavior of the OpaqueExpression as a UML Behavior.
	///

	std::vector<std::string>	_body;
	///
	/// @var body
	/// @description
	/// Attribute body has the following properties:
	///   Ordered
	///
	/// A textual definition of the behavior of the OpaqueExpression, possibly in multiple languages.
	///

	std::vector<std::string>	_language;
	///
	/// @var language
	/// @description
	/// Attribute language has the following properties:
	///   Ordered
	///
	/// Specifies the languages used to express the textual bodies of the OpaqueExpression.  Languages are matched to body Strings by order. The interpretation of the body depends on the languages. If the languages are unspecified, they may be implicit from the expression body or the context.
	///

	mutable std::shared_ptr<UML::Classification::Parameter>	_result;
	///
	/// @var result
	/// @description
	/// Attribute result has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///
	/// If an OpaqueExpression is specified using a UML Behavior, then this refers to the single required return Parameter of that Behavior. When the Behavior completes execution, the values on this Parameter give the result of evaluating the OpaqueExpression.
	///

public:
	OpaqueExpression(void);
	///
	/// @var behavior
	/// @description
	/// Attribute behavior has no special properties.
	///
	/// Specifies the behavior of the OpaqueExpression as a UML Behavior.
	///
	virtual std::shared_ptr<UML::CommonBehavior::Behavior> 	getBehavior(void) const;

	virtual void	setBehavior(std::shared_ptr<UML::CommonBehavior::Behavior> newBehavior);
	virtual void	clearBehavior(void);

	///
	/// @var body
	/// @description
	/// Attribute body has the following properties:
	///   Ordered
	///
	/// A textual definition of the behavior of the OpaqueExpression, possibly in multiple languages.
	///
	virtual const std::vector<std::string> & 	getBody(void) const;

	virtual void	addBody(const std::string & newBody);
	virtual void	removeBody(const std::string & oldBody);
	virtual void	clearBody(void);

	///
	/// @var language
	/// @description
	/// Attribute language has the following properties:
	///   Ordered
	///
	/// Specifies the languages used to express the textual bodies of the OpaqueExpression.  Languages are matched to body Strings by order. The interpretation of the body depends on the languages. If the languages are unspecified, they may be implicit from the expression body or the context.
	///
	virtual const std::vector<std::string> & 	getLanguage(void) const;

	virtual void	addLanguage(const std::string & newLanguage);
	virtual void	removeLanguage(const std::string & oldLanguage);
	virtual void	clearLanguage(void);

	///
	/// @var result
	/// @description
	/// Attribute result has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///
	/// If an OpaqueExpression is specified using a UML Behavior, then this refers to the single required return Parameter of that Behavior. When the Behavior completes execution, the values on this Parameter give the result of evaluating the OpaqueExpression.
	///
	virtual std::shared_ptr<UML::Classification::Parameter> 	getResult(void) const;

protected:
	virtual void	setResult(std::shared_ptr<UML::Classification::Parameter> newResult);
	virtual void	clearResult(void);
public:

	///
	/// @method isIntegral
	/// @return bool
	/// @description
	///
	/// The query isIntegral() tells whether an expression is intended to produce an Integer.
	///
	virtual bool	isIntegral(void);

	///
	/// @method isNonNegative
	/// @return bool
	/// @description
	///
	/// The query isNonNegative() tells whether an integer expression has a non-negative value.
	///
	virtual bool	isNonNegative(void);

	///
	/// @method isPositive
	/// @return bool
	/// @description
	///
	/// The query isPositive() tells whether an integer expression has a positive value.
	///
	virtual bool	isPositive(void);

	///
	/// @method result
	/// @return std::shared_ptr<UML::Classification::Parameter>
	/// @description
	///
	/// Derivation for OpaqueExpression::/result 
	///
	virtual std::shared_ptr<UML::Classification::Parameter>	result(void);

	///
	/// @method value
	/// @return long
	/// @description
	///
	/// The query value() gives an integer value for an expression intended to produce one.
	///
	virtual long	value(void);
};

} // Values
} // UML

#endif // UML_VALUES_OPAQUEEXPRESSION
