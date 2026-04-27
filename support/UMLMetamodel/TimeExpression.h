///
/// @header UML::Values::TimeExpression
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
/// @class TimeExpression
///
/// @description
///
/// A TimeExpression is a ValueSpecification that represents a time value.
///
/// Rule:  no_expr_requires_observation
/// Description:
///	If a TimeExpression has no expr, then it must have a single observation that is a TimeObservation.
/// Body:
///	expr = null implies (observation->size() = 1 and observation->forAll(oclIsKindOf(TimeObservation)))
///

#ifndef UML_VALUES_TIMEEXPRESSION
#define UML_VALUES_TIMEEXPRESSION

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
		class Observation;
	}
}

namespace UML
{
namespace Values
{

class TimeExpression :
  public virtual ValueSpecification
{
protected:
	mutable std::shared_ptr<UML::Values::ValueSpecification>	_expr;
	///
	/// @var expr
	/// @description
	/// Attribute expr has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// A ValueSpecification that evaluates to the value of the TimeExpression.
	///

	mutable std::vector<std::shared_ptr<UML::Values::Observation>>	_observation;
	///
	/// @var observation
	/// @description
	/// Attribute observation has no special properties.
	///
	/// Refers to the Observations that are involved in the computation of the TimeExpression value.
	///

public:
	TimeExpression(void);
	///
	/// @var expr
	/// @description
	/// Attribute expr has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// A ValueSpecification that evaluates to the value of the TimeExpression.
	///
	virtual std::shared_ptr<UML::Values::ValueSpecification> 	getExpr(void) const;

	virtual void	setExpr(std::shared_ptr<UML::Values::ValueSpecification> newExpr);
	virtual void	clearExpr(void);

	///
	/// @var observation
	/// @description
	/// Attribute observation has no special properties.
	///
	/// Refers to the Observations that are involved in the computation of the TimeExpression value.
	///
	virtual const std::vector<std::shared_ptr<UML::Values::Observation>> & 	getObservation(void) const;

	virtual void	addObservation(std::shared_ptr<UML::Values::Observation> newObservation);
	virtual void	removeObservation(std::shared_ptr<UML::Values::Observation> oldObservation);
	virtual void	clearObservation(void);

};

} // Values
} // UML

#endif // UML_VALUES_TIMEEXPRESSION
