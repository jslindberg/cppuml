///
/// @header UML::Actions::LinkEndCreationData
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
/// @class LinkEndCreationData
///
/// @description
///
/// LinkEndCreationData is LinkEndData used to provide values for one end of a link to be created by a CreateLinkAction.
///
/// Rule:  insertAt_pin
/// Description:
///	LinkEndCreationData for ordered Association ends must have a single insertAt InputPin for the insertion point with type UnlimitedNatural and multiplicity of 1..1, if isReplaceAll=false, and must have no InputPin for the insertion point when the association ends are unordered.
/// Body:
///	if  not end.isOrdered
///	then insertAt = null
///	else
///		not isReplaceAll=false implies
///		insertAt <> null and insertAt->forAll(type=UnlimitedNatural and is(1,1))
///	endif
///

#include <LinkEndCreationData.h>

#include <InputPin.h>

UML::Actions::LinkEndCreationData::LinkEndCreationData(void) :
  _isReplaceAll(false)
{
}

std::shared_ptr<UML::Actions::InputPin> UML::Actions::LinkEndCreationData::getInsertAt(void) const
{
	return _insertAt;
}

void UML::Actions::LinkEndCreationData::setInsertAt(std::shared_ptr<UML::Actions::InputPin> newInsertAt)
{
	_insertAt	= newInsertAt;
}

void UML::Actions::LinkEndCreationData::clearInsertAt(void)
{
	_insertAt.reset();
}

bool UML::Actions::LinkEndCreationData::getIsReplaceAll(void) const
{
	return _isReplaceAll;
}

void UML::Actions::LinkEndCreationData::setIsReplaceAll(bool newIsReplaceAll)
{
	_isReplaceAll	= newIsReplaceAll;
}

void UML::Actions::LinkEndCreationData::clearIsReplaceAll(void)
{
	_isReplaceAll	= false;
}

std::vector<std::shared_ptr<UML::Actions::InputPin>> UML::Actions::LinkEndCreationData::allPins(void)
{
	//
	// Behavior:
	//	result = (self.LinkEndData::allPins()->including(insertAt))
	//
	return std::vector<std::shared_ptr<UML::Actions::InputPin>>();
}
