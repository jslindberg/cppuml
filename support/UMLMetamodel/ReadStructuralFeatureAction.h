///
/// @header UML::Actions::ReadStructuralFeatureAction
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class ReadStructuralFeatureAction
///
/// @description
///
/// A ReadStructuralFeatureAction is a StructuralFeatureAction that retrieves the values of a StructuralFeature.
///
/// Rule:  multiplicity
/// Description:
///	The multiplicity of the StructuralFeature must be compatible with the multiplicity of the result OutputPin.
/// Body:
///	structuralFeature.compatibleWith(result)
///
/// Rule:  type_and_ordering
/// Description:
///	The type and ordering of the result OutputPin are the same as the type and ordering of the StructuralFeature.
/// Body:
///	result.type =structuralFeature.type and 
///	result.isOrdered = structuralFeature.isOrdered
///

#ifndef UML_ACTIONS_READSTRUCTURALFEATUREACTION
#define UML_ACTIONS_READSTRUCTURALFEATUREACTION

#include <StructuralFeatureAction.h>
#include <ActionsEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace Actions
	{
		class OutputPin;
	}
}

namespace UML
{
namespace Actions
{

class ReadStructuralFeatureAction :
  public virtual StructuralFeatureAction
{
protected:
	mutable std::shared_ptr<UML::Actions::OutputPin>	_result;
	///
	/// @var result
	/// @description
	/// Attribute result has the following properties:
	///   Subsets attribute UML::Actions::Action::output
	///
	/// The OutputPin on which the result values are placed.
	///

public:
	ReadStructuralFeatureAction(void);
	///
	/// @var result
	/// @description
	/// Attribute result has the following properties:
	///   Subsets attribute UML::Actions::Action::output
	///
	/// The OutputPin on which the result values are placed.
	///
	virtual std::shared_ptr<UML::Actions::OutputPin> 	getResult(void) const;

	virtual void	setResult(std::shared_ptr<UML::Actions::OutputPin> newResult);
	virtual void	clearResult(void);

};

} // Actions
} // UML

#endif // UML_ACTIONS_READSTRUCTURALFEATUREACTION