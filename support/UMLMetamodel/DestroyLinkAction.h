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

#ifndef UML_ACTIONS_DESTROYLINKACTION
#define UML_ACTIONS_DESTROYLINKACTION

#include <WriteLinkAction.h>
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
		class LinkEndDestructionData;
	}
}

namespace UML
{
namespace Actions
{

class DestroyLinkAction :
  public virtual WriteLinkAction
{
protected:
	mutable std::vector<std::shared_ptr<UML::Actions::LinkEndDestructionData>>	_endDataRedefined;
	///
	/// @var endData
	/// @description
	/// Attribute endData has the following properties:
	///   Redefines attribute UML::Actions::LinkAction::_endData
	///
	/// The LinkEndData that the values of the Association ends for the links to be destroyed.
	///

public:
	DestroyLinkAction(void);
	///
	/// @var endData
	/// @description
	/// Attribute endData has the following properties:
	///   Redefines attribute UML::Actions::LinkAction::_endData
	///
	/// The LinkEndData that the values of the Association ends for the links to be destroyed.
	///
	virtual const std::vector<std::shared_ptr<UML::Actions::LinkEndDestructionData>> & 	getEndDataRedefined(void) const;

	virtual void	addEndDataRedefined(std::shared_ptr<UML::Actions::LinkEndDestructionData> newEndData);
	virtual void	removeEndDataRedefined(std::shared_ptr<UML::Actions::LinkEndDestructionData> oldEndData);
	virtual void	clearEndDataRedefined(void);

};

} // Actions
} // UML

#endif // UML_ACTIONS_DESTROYLINKACTION