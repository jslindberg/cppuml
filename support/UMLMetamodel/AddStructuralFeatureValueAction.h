///
/// @header UML::Actions::AddStructuralFeatureValueAction
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class AddStructuralFeatureValueAction
///
/// @description
///
/// An AddStructuralFeatureValueAction is a WriteStructuralFeatureAction for adding values to a StructuralFeature.
///
/// Rule:  required_value
/// Description:
///	A value InputPin is required.
/// Body:
///	value<>null
///
/// Rule:  insertAt_pin
/// Description:
///	AddStructuralFeatureActions adding a value to ordered StructuralFeatures must have a single InputPin for the insertion point with type UnlimitedNatural and multiplicity of 1..1 if isReplaceAll=false, and must have no Input Pin for the insertion point when the StructuralFeature is unordered.
/// Body:
///	if not structuralFeature.isOrdered then insertAt = null
///	else 
///	  not isReplaceAll implies
///	  	insertAt<>null and 
///	  	insertAt->forAll(type=UnlimitedNatural and is(1,1.oclAsType(UnlimitedNatural)))
///	endif
///

#ifndef UML_ACTIONS_ADDSTRUCTURALFEATUREVALUEACTION
#define UML_ACTIONS_ADDSTRUCTURALFEATUREVALUEACTION

#include <WriteStructuralFeatureAction.h>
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
		class InputPin;
	}
}

namespace UML
{
namespace Actions
{

class AddStructuralFeatureValueAction :
  public virtual WriteStructuralFeatureAction
{
protected:
	mutable std::shared_ptr<UML::Actions::InputPin>	_insertAt;
	///
	/// @var insertAt
	/// @description
	/// Attribute insertAt has the following properties:
	///   Subsets attribute UML::Actions::Action::input
	///
	/// The InputPin that gives the position at which to insert the value in an ordered StructuralFeature. The type of the insertAt InputPin is UnlimitedNatural, but the value cannot be zero. It is omitted for unordered StructuralFeatures.
	///

	bool	_isReplaceAll;
	///
	/// @var isReplaceAll
	/// @description
	/// Attribute isReplaceAll has no special properties.
	///
	/// Specifies whether existing values of the StructuralFeature should be removed before adding the new value.
	///

public:
	AddStructuralFeatureValueAction(void);
	///
	/// @var insertAt
	/// @description
	/// Attribute insertAt has the following properties:
	///   Subsets attribute UML::Actions::Action::input
	///
	/// The InputPin that gives the position at which to insert the value in an ordered StructuralFeature. The type of the insertAt InputPin is UnlimitedNatural, but the value cannot be zero. It is omitted for unordered StructuralFeatures.
	///
	virtual std::shared_ptr<UML::Actions::InputPin> 	getInsertAt(void) const;

	virtual void	setInsertAt(std::shared_ptr<UML::Actions::InputPin> newInsertAt);
	virtual void	clearInsertAt(void);

	///
	/// @var isReplaceAll
	/// @description
	/// Attribute isReplaceAll has no special properties.
	///
	/// Specifies whether existing values of the StructuralFeature should be removed before adding the new value.
	///
	virtual bool 	getIsReplaceAll(void) const;

	virtual void	setIsReplaceAll(bool newIsReplaceAll);
	virtual void	clearIsReplaceAll(void);

};

} // Actions
} // UML

#endif // UML_ACTIONS_ADDSTRUCTURALFEATUREVALUEACTION