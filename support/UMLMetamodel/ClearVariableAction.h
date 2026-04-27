///
/// @header UML::Actions::ClearVariableAction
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
