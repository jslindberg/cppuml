///
/// @header UML::Interactions::BehaviorExecutionSpecification
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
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