///
/// @header UML::Actions::LinkEndDestructionData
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
/// @class LinkEndDestructionData
///
/// @description
///
/// LinkEndDestructionData is LinkEndData used to provide values for one end of a link to be destroyed by a DestroyLinkAction.
///
/// Rule:  destroyAt_pin
/// Description:
///	LinkEndDestructionData for ordered, nonunique Association ends must have a single destroyAt InputPin if isDestroyDuplicates is false, which must be of type UnlimitedNatural and have a multiplicity of 1..1. Otherwise, the action has no destroyAt input pin.
/// Body:
///	if  not end.isOrdered or end.isUnique or isDestroyDuplicates
///	then destroyAt = null
///	else
///		destroyAt <> null and 
///		destroyAt->forAll(type=UnlimitedNatural and is(1,1))
///	endif
///

#include <LinkEndDestructionData.h>

#include <InputPin.h>

UML::Actions::LinkEndDestructionData::LinkEndDestructionData(void) :
  _isDestroyDuplicates(false)
{
}

std::shared_ptr<UML::Actions::InputPin> UML::Actions::LinkEndDestructionData::getDestroyAt(void) const
{
	return _destroyAt;
}

void UML::Actions::LinkEndDestructionData::setDestroyAt(std::shared_ptr<UML::Actions::InputPin> newDestroyAt)
{
	_destroyAt	= newDestroyAt;
}

void UML::Actions::LinkEndDestructionData::clearDestroyAt(void)
{
	_destroyAt.reset();
}

bool UML::Actions::LinkEndDestructionData::getIsDestroyDuplicates(void) const
{
	return _isDestroyDuplicates;
}

void UML::Actions::LinkEndDestructionData::setIsDestroyDuplicates(bool newIsDestroyDuplicates)
{
	_isDestroyDuplicates	= newIsDestroyDuplicates;
}

void UML::Actions::LinkEndDestructionData::clearIsDestroyDuplicates(void)
{
	_isDestroyDuplicates	= false;
}

std::vector<std::shared_ptr<UML::Actions::InputPin>> UML::Actions::LinkEndDestructionData::allPins(void)
{
	//
	// Behavior:
	//	result = (self.LinkEndData::allPins()->including(destroyAt))
	//
	return std::vector<std::shared_ptr<UML::Actions::InputPin>>();
}
