///
/// @header UML::Actions::ReadLinkAction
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

#include <ReadLinkAction.h>

#include <OutputPin.h>
#include <Property.h>

UML::Actions::ReadLinkAction::ReadLinkAction(void)
{
}

std::shared_ptr<UML::Actions::OutputPin> UML::Actions::ReadLinkAction::getResult(void) const
{
	return _result;
}

void UML::Actions::ReadLinkAction::setResult(std::shared_ptr<UML::Actions::OutputPin> newResult)
{
	_result	= newResult;

	addOutput(newResult);
}

void UML::Actions::ReadLinkAction::clearResult(void)
{
	removeOutput(_result);

	_result.reset();
}

std::vector<std::shared_ptr<UML::Classification::Property>> UML::Actions::ReadLinkAction::openEnd(void)
{
	//
	// Behavior:
	//	result = (endData->select(value=null).end->asOrderedSet())
	//
	return std::vector<std::shared_ptr<UML::Classification::Property>>();
}
