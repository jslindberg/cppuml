///
/// @header UML::Actions::ClearVariableAction
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class ClearVariableAction
///
/// @description
///
/// A ClearVariableAction is a VariableAction that removes all values of a Variable.
///

#ifndef UML_ACTIONS_CLEARVARIABLEACTION
#define UML_ACTIONS_CLEARVARIABLEACTION

#include <VariableAction.h>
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

class ClearVariableAction :
  public virtual VariableAction
{
protected:
public:
	ClearVariableAction(void);
};

} // Actions
} // UML

#endif // UML_ACTIONS_CLEARVARIABLEACTION