///
/// @header UML::Values::Duration
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class Duration
///
/// @description
///
/// A Duration is a ValueSpecification that specifies the temporal distance between two time instants.
///
/// Rule:  no_expr_requires_observation
/// Description:
///	If a Duration has no expr, then it must have a single observation that is a DurationObservation.
/// Body:
///	expr = null implies (observation->size() = 1 and observation->forAll(oclIsKindOf(DurationObservation)))
///

#ifndef UML_VALUES_DURATION
#define UML_VALUES_DURATION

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

class Duration :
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
	/// A ValueSpecification that evaluates to the value of the Duration.
	///

	mutable std::vector<std::shared_ptr<UML::Values::Observation>>	_observation;
	///
	/// @var observation
	/// @description
	/// Attribute observation has no special properties.
	///
	/// Refers to the Observations that are involved in the computation of the Duration value
	///

public:
	Duration(void);
	///
	/// @var expr
	/// @description
	/// Attribute expr has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// A ValueSpecification that evaluates to the value of the Duration.
	///
	virtual std::shared_ptr<UML::Values::ValueSpecification> 	getExpr(void) const;

	virtual void	setExpr(std::shared_ptr<UML::Values::ValueSpecification> newExpr);
	virtual void	clearExpr(void);

	///
	/// @var observation
	/// @description
	/// Attribute observation has no special properties.
	///
	/// Refers to the Observations that are involved in the computation of the Duration value
	///
	virtual const std::vector<std::shared_ptr<UML::Values::Observation>> & 	getObservation(void) const;

	virtual void	addObservation(std::shared_ptr<UML::Values::Observation> newObservation);
	virtual void	removeObservation(std::shared_ptr<UML::Values::Observation> oldObservation);
	virtual void	clearObservation(void);

};

} // Values
} // UML

#endif // UML_VALUES_DURATION