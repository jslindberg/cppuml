///
/// @header UML::Actions::CreateLinkObjectAction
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
/// @class CreateLinkObjectAction
///
/// @description
///
/// A CreateLinkObjectAction is a CreateLinkAction for creating link objects (AssociationClasse instances).
///
/// Rule:  multiplicity
/// Description:
///	The multiplicity of the OutputPin is 1..1.
/// Body:
///	result.is(1,1)
///
/// Rule:  type_of_result
/// Description:
///	The type of the result OutputPin must be the same as the Association of the CreateLinkObjectAction.
/// Body:
///	result.type = association()
///
/// Rule:  association_class
/// Description:
///	The Association must be an AssociationClass.
/// Body:
///	self.association().oclIsKindOf(AssociationClass)
///

#include <CreateLinkObjectAction.h>

#include <OutputPin.h>

UML::Actions::CreateLinkObjectAction::CreateLinkObjectAction(void)
{
}

std::shared_ptr<UML::Actions::OutputPin> UML::Actions::CreateLinkObjectAction::getResult(void) const
{
	return _result;
}

void UML::Actions::CreateLinkObjectAction::setResult(std::shared_ptr<UML::Actions::OutputPin> newResult)
{
	_result	= newResult;

	addOutput(newResult);
}

void UML::Actions::CreateLinkObjectAction::clearResult(void)
{
	removeOutput(_result);

	_result.reset();
}
