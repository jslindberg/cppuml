///
/// @header UML::Actions::DestroyLinkAction
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class DestroyLinkAction
///
/// @description
///
/// A DestroyLinkAction is a WriteLinkAction that destroys links (including link objects).
///

#include <DestroyLinkAction.h>

#include <LinkEndDestructionData.h>

UML::Actions::DestroyLinkAction::DestroyLinkAction(void)
{
}

const std::vector<std::shared_ptr<UML::Actions::LinkEndDestructionData>> & UML::Actions::DestroyLinkAction::getEndDataRedefined(void) const
{
	std::vector<std::shared_ptr<UML::Actions::LinkEndDestructionData>>::size_type maxI(getEndData().size());
	_endDataRedefined.resize(maxI);
	auto & tempAntecedent(getEndData());

	for (std::vector<std::shared_ptr<UML::Actions::LinkEndDestructionData>>::size_type i = 0; i < maxI; i++)
		if (auto t = std::dynamic_pointer_cast<UML::Actions::LinkEndDestructionData>(tempAntecedent[i]))
			_endDataRedefined[i] = t;

	return _endDataRedefined;
}

void UML::Actions::DestroyLinkAction::addEndDataRedefined(std::shared_ptr<UML::Actions::LinkEndDestructionData> newEndData)
{
	UML::Actions::LinkAction::addEndData(newEndData);
}

void UML::Actions::DestroyLinkAction::removeEndDataRedefined(std::shared_ptr<UML::Actions::LinkEndDestructionData> oldEndData)
{
	UML::Actions::LinkAction::removeEndData(oldEndData);
}

void UML::Actions::DestroyLinkAction::clearEndDataRedefined(void)
{
	UML::Actions::LinkAction::clearEndData();
}
