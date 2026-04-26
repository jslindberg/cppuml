///
/// @header UML::Actions::ReadLinkAction
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class ReadLinkAction
///
/// @description
///
/// A ReadLinkAction is a LinkAction that navigates across an Association to retrieve the objects on one end.
///
/// Rule:  type_and_ordering
/// Description:
///	The type and ordering of the result OutputPin are same as the type and ordering of the open Association end.
/// Body:
///	self.openEnd()->forAll(type=result.type and isOrdered=result.isOrdered)
///
/// Rule:  compatible_multiplicity
/// Description:
///	The multiplicity of the open Association end must be compatible with the multiplicity of the result OutputPin.
/// Body:
///	self.openEnd()->first().compatibleWith(result)
///
/// Rule:  visibility
/// Description:
///	Visibility of the open end must allow access from the object performing the action.
/// Body:
///	let openEnd : Property = self.openEnd()->first() in
///	  openEnd.visibility = VisibilityKind::public or 
///	  endData->exists(oed | 
///	    oed.end<>openEnd and 
///	    (_'context' = oed.end.type or 
///	      (openEnd.visibility = VisibilityKind::protected and 
///	        _'context'.conformsTo(oed.end.type.oclAsType(Classifier)))))
///
/// Rule:  one_open_end
/// Description:
///	Exactly one linkEndData specification (corresponding to the "open" end) must not have an value InputPin.
/// Body:
///	self.openEnd()->size() = 1
///
/// Rule:  navigable_open_end
/// Description:
///	The open end must be navigable.
/// Body:
///	self.openEnd()->first().isNavigable()
///

#ifndef UML_ACTIONS_READLINKACTION
#define UML_ACTIONS_READLINKACTION

#include <LinkAction.h>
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
	namespace Classification
	{
		class Property;
	}
}

namespace UML
{
namespace Actions
{

class ReadLinkAction :
  public virtual LinkAction
{
protected:
	mutable std::shared_ptr<UML::Actions::OutputPin>	_result;
	///
	/// @var result
	/// @description
	/// Attribute result has the following properties:
	///   Subsets attribute UML::Actions::Action::output
	///
	/// The OutputPin on which the objects retrieved from the "open" end of those links whose values on other ends are given by the endData.
	///

public:
	ReadLinkAction(void);
	///
	/// @var result
	/// @description
	/// Attribute result has the following properties:
	///   Subsets attribute UML::Actions::Action::output
	///
	/// The OutputPin on which the objects retrieved from the "open" end of those links whose values on other ends are given by the endData.
	///
	virtual std::shared_ptr<UML::Actions::OutputPin> 	getResult(void) const;

	virtual void	setResult(std::shared_ptr<UML::Actions::OutputPin> newResult);
	virtual void	clearResult(void);


	///
	/// @method openEnd
	/// @return std::vector<std::shared_ptr<UML::Classification::Property>>
	/// @description
	///
	/// Returns the ends corresponding to endData with no value InputPin. (A well-formed ReadLinkAction is constrained to have only one of these.)
	///
	virtual std::vector<std::shared_ptr<UML::Classification::Property>>	openEnd(void);
};

} // Actions
} // UML

#endif // UML_ACTIONS_READLINKACTION