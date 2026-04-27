///
/// @header UML::Actions::CreateLinkAction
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
/// @class CreateLinkAction
///
/// @description
///
/// A CreateLinkAction is a WriteLinkAction for creating links.
///
/// Rule:  association_not_abstract
/// Description:
///	The Association cannot be an abstract Classifier.
/// Body:
///	not self.association().isAbstract
///

#include <CreateLinkAction.h>

#include <LinkEndCreationData.h>

UML::Actions::CreateLinkAction::CreateLinkAction(void)
{
}

const std::vector<std::shared_ptr<UML::Actions::LinkEndCreationData>> & UML::Actions::CreateLinkAction::getEndDataRedefined(void) const
{
	std::vector<std::shared_ptr<UML::Actions::LinkEndCreationData>>::size_type maxI(getEndData().size());
	_endDataRedefined.resize(maxI);
	auto & tempAntecedent(getEndData());

	for (std::vector<std::shared_ptr<UML::Actions::LinkEndCreationData>>::size_type i = 0; i < maxI; i++)
		if (auto t = std::dynamic_pointer_cast<UML::Actions::LinkEndCreationData>(tempAntecedent[i]))
			_endDataRedefined[i] = t;

	return _endDataRedefined;
}

void UML::Actions::CreateLinkAction::addEndDataRedefined(std::shared_ptr<UML::Actions::LinkEndCreationData> newEndData)
{
	UML::Actions::LinkAction::addEndData(newEndData);
}

void UML::Actions::CreateLinkAction::removeEndDataRedefined(std::shared_ptr<UML::Actions::LinkEndCreationData> oldEndData)
{
	UML::Actions::LinkAction::removeEndData(oldEndData);
}

void UML::Actions::CreateLinkAction::clearEndDataRedefined(void)
{
	UML::Actions::LinkAction::clearEndData();
}
