///
/// @header UML::Actions::CreateLinkAction
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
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

#ifndef UML_ACTIONS_CREATELINKACTION
#define UML_ACTIONS_CREATELINKACTION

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
		class LinkEndCreationData;
	}
}

namespace UML
{
namespace Actions
{

class CreateLinkAction :
  public virtual WriteLinkAction
{
protected:
	mutable std::vector<std::shared_ptr<UML::Actions::LinkEndCreationData>>	_endDataRedefined;
	///
	/// @var endData
	/// @description
	/// Attribute endData has the following properties:
	///   Redefines attribute UML::Actions::LinkAction::_endData
	///
	/// The LinkEndData that specifies the values to be placed on the Association ends for the new link.
	///

public:
	CreateLinkAction(void);
	///
	/// @var endData
	/// @description
	/// Attribute endData has the following properties:
	///   Redefines attribute UML::Actions::LinkAction::_endData
	///
	/// The LinkEndData that specifies the values to be placed on the Association ends for the new link.
	///
	virtual const std::vector<std::shared_ptr<UML::Actions::LinkEndCreationData>> & 	getEndDataRedefined(void) const;

	virtual void	addEndDataRedefined(std::shared_ptr<UML::Actions::LinkEndCreationData> newEndData);
	virtual void	removeEndDataRedefined(std::shared_ptr<UML::Actions::LinkEndCreationData> oldEndData);
	virtual void	clearEndDataRedefined(void);

};

} // Actions
} // UML

#endif // UML_ACTIONS_CREATELINKACTION