///
/// @header UML::Interactions::ExecutionOccurrenceSpecification
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class ExecutionOccurrenceSpecification
///
/// @description
///
/// An ExecutionOccurrenceSpecification represents moments in time at which Actions or Behaviors start or finish.
///

#ifndef UML_INTERACTIONS_EXECUTIONOCCURRENCESPECIFICATION
#define UML_INTERACTIONS_EXECUTIONOCCURRENCESPECIFICATION

#include <OccurrenceSpecification.h>
#include <InteractionsEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace Interactions
	{
		class ExecutionSpecification;
	}
}

namespace UML
{
namespace Interactions
{

class ExecutionOccurrenceSpecification :
  public virtual OccurrenceSpecification
{
protected:
	mutable std::shared_ptr<UML::Interactions::ExecutionSpecification>	_execution;
	///
	/// @var execution
	/// @description
	/// Attribute execution has no special properties.
	///
	/// References the execution specification describing the execution that is started or finished at this execution event.
	///

public:
	ExecutionOccurrenceSpecification(void);
	///
	/// @var execution
	/// @description
	/// Attribute execution has no special properties.
	///
	/// References the execution specification describing the execution that is started or finished at this execution event.
	///
	virtual std::shared_ptr<UML::Interactions::ExecutionSpecification> 	getExecution(void) const;

	virtual void	setExecution(std::shared_ptr<UML::Interactions::ExecutionSpecification> newExecution);
	virtual void	clearExecution(void);

};

} // Interactions
} // UML

#endif // UML_INTERACTIONS_EXECUTIONOCCURRENCESPECIFICATION