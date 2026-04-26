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

#ifndef UML_ACTIONS_VALUEPIN
#define UML_ACTIONS_VALUEPIN

#include <InputPin.h>
#include <ActionsEnumerations.h>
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
namespace Actions
{

class ValuePin :
  public virtual InputPin
{
protected:
	mutable std::shared_ptr<UML::Values::ValueSpecification>	_value;
	///
	/// @var value
	/// @description
	/// Attribute value has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// The ValueSpecification that is evaluated to obtain the value that the ValuePin will provide.
	///

public:
	ValuePin(void);
	///
	/// @var value
	/// @description
	/// Attribute value has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// The ValueSpecification that is evaluated to obtain the value that the ValuePin will provide.
	///
	virtual std::shared_ptr<UML::Values::ValueSpecification> 	getValue(void) const;

	virtual void	setValue(std::shared_ptr<UML::Values::ValueSpecification> newValue);
	virtual void	clearValue(void);

};

} // Actions
} // UML

#endif // UML_ACTIONS_VALUEPIN