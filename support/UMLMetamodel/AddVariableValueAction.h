///
/// @header UML::Actions::AddVariableValueAction
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class AddVariableValueAction
///
/// @description
///
/// An AddVariableValueAction is a WriteVariableAction for adding values to a Variable.
///
/// Rule:  required_value
/// Description:
///	A value InputPin is required.
/// Body:
///	value <> null
///
/// Rule:  insertAt_pin
/// Description:
///	AddVariableValueActions for ordered Variables must have a single InputPin for the insertion point with type UnlimtedNatural and multiplicity of 1..1 if isReplaceAll=false, otherwise the Action has no InputPin for the insertion point.
/// Body:
///	if not variable.isOrdered then insertAt = null
///	else 
///	  not isReplaceAll implies
///	  	insertAt<>null and 
///	  	insertAt->forAll(type=UnlimitedNatural and is(1,1.oclAsType(UnlimitedNatural)))
///	endif
///

#ifndef UML_ACTIONS_ADDVARIABLEVALUEACTION
#define UML_ACTIONS_ADDVARIABLEVALUEACTION

#include <WriteVariableAction.h>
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

class AddVariableValueAction :
  public virtual WriteVariableAction
{
protected:
	mutable std::shared_ptr<UML::Actions::InputPin>	_insertAt;
	///
	/// @var insertAt
	/// @description
	/// Attribute insertAt has the following properties:
	///   Subsets attribute UML::Actions::Action::input
	///
	/// The InputPin that gives the position at which to insert a new value or move an existing value in ordered Variables. The type of the insertAt InputPin is UnlimitedNatural, but the value cannot be zero. It is omitted for unordered Variables.
	///

	bool	_isReplaceAll;
	///
	/// @var isReplaceAll
	/// @description
	/// Attribute isReplaceAll has no special properties.
	///
	/// Specifies whether existing values of the Variable should be removed before adding the new value.
	///

public:
	AddVariableValueAction(void);
	///
	/// @var insertAt
	/// @description
	/// Attribute insertAt has the following properties:
	///   Subsets attribute UML::Actions::Action::input
	///
	/// The InputPin that gives the position at which to insert a new value or move an existing value in ordered Variables. The type of the insertAt InputPin is UnlimitedNatural, but the value cannot be zero. It is omitted for unordered Variables.
	///
	virtual std::shared_ptr<UML::Actions::InputPin> 	getInsertAt(void) const;

	virtual void	setInsertAt(std::shared_ptr<UML::Actions::InputPin> newInsertAt);
	virtual void	clearInsertAt(void);

	///
	/// @var isReplaceAll
	/// @description
	/// Attribute isReplaceAll has no special properties.
	///
	/// Specifies whether existing values of the Variable should be removed before adding the new value.
	///
	virtual bool 	getIsReplaceAll(void) const;

	virtual void	setIsReplaceAll(bool newIsReplaceAll);
	virtual void	clearIsReplaceAll(void);

};

} // Actions
} // UML

#endif // UML_ACTIONS_ADDVARIABLEVALUEACTION