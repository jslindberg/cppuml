///
/// @header UML::Actions::WriteLinkAction
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class WriteLinkAction
///
/// @description
///
/// WriteLinkAction is an abstract class for LinkActions that create and destroy links.
///
/// Rule:  allow_access
/// Description:
///	The visibility of at least one end must allow access from the context Classifier of the WriteLinkAction.
/// Body:
///	endData.end->exists(end |
///	  end.type=_'context' or
///	  end.visibility=VisibilityKind::public or 
///	  end.visibility=VisibilityKind::protected and
///	  endData.end->exists(other | 
///	    other<>end and _'context'.conformsTo(other.type.oclAsType(Classifier))))
///

#ifndef UML_ACTIONS_WRITELINKACTION
#define UML_ACTIONS_WRITELINKACTION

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

class WriteLinkAction :
  public virtual LinkAction
{
protected:
public:
	WriteLinkAction(void);
};

} // Actions
} // UML

#endif // UML_ACTIONS_WRITELINKACTION