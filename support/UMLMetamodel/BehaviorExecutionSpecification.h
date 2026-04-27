///
/// @header UML::Interactions::BehaviorExecutionSpecification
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
/// @class BehaviorExecutionSpecification
///
/// @description
///
/// A BehaviorExecutionSpecification is a kind of ExecutionSpecification representing the execution of a Behavior.
///

#ifndef UML_INTERACTIONS_BEHAVIOREXECUTIONSPECIFICATION
#define UML_INTERACTIONS_BEHAVIOREXECUTIONSPECIFICATION

#include <ExecutionSpecification.h>
#include <InteractionsEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace CommonBehavior
	{
		class Behavior;
	}
}

namespace UML
{
namespace Interactions
{

class BehaviorExecutionSpecification :
  public virtual ExecutionSpecification
{
protected:
	mutable std::shared_ptr<UML::CommonBehavior::Behavior>	_behavior;
	///
	/// @var behavior
	/// @description
	/// Attribute behavior has no special properties.
	///
	/// Behavior whose execution is occurring.
	///

public:
	BehaviorExecutionSpecification(void);
	///
	/// @var behavior
	/// @description
	/// Attribute behavior has no special properties.
	///
	/// Behavior whose execution is occurring.
	///
	virtual std::shared_ptr<UML::CommonBehavior::Behavior> 	getBehavior(void) const;

	virtual void	setBehavior(std::shared_ptr<UML::CommonBehavior::Behavior> newBehavior);
	virtual void	clearBehavior(void);

};

} // Interactions
} // UML

#endif // UML_INTERACTIONS_BEHAVIOREXECUTIONSPECIFICATION
