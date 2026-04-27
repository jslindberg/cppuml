///
/// @header UML::Interactions::ExecutionSpecification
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
/// @class ExecutionSpecification
///
/// @description
///
/// An ExecutionSpecification is a specification of the execution of a unit of Behavior or Action within the Lifeline. The duration of an ExecutionSpecification is represented by two OccurrenceSpecifications, the start OccurrenceSpecification and the finish OccurrenceSpecification.
///
/// Rule:  same_lifeline
/// Description:
///	The startEvent and the finishEvent must be on the same Lifeline.
/// Body:
///	start.covered = finish.covered
///

#ifndef UML_INTERACTIONS_EXECUTIONSPECIFICATION
#define UML_INTERACTIONS_EXECUTIONSPECIFICATION

#include <InteractionFragment.h>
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
		class OccurrenceSpecification;
	}
}

namespace UML
{
namespace Interactions
{

class ExecutionSpecification :
  public virtual InteractionFragment
{
protected:
	mutable std::shared_ptr<UML::Interactions::OccurrenceSpecification>	_finish;
	///
	/// @var finish
	/// @description
	/// Attribute finish has no special properties.
	///
	/// References the OccurrenceSpecification that designates the finish of the Action or Behavior.
	///

	mutable std::shared_ptr<UML::Interactions::OccurrenceSpecification>	_start;
	///
	/// @var start
	/// @description
	/// Attribute start has no special properties.
	///
	/// References the OccurrenceSpecification that designates the start of the Action or Behavior.
	///

public:
	ExecutionSpecification(void);
	///
	/// @var finish
	/// @description
	/// Attribute finish has no special properties.
	///
	/// References the OccurrenceSpecification that designates the finish of the Action or Behavior.
	///
	virtual std::shared_ptr<UML::Interactions::OccurrenceSpecification> 	getFinish(void) const;

	virtual void	setFinish(std::shared_ptr<UML::Interactions::OccurrenceSpecification> newFinish);
	virtual void	clearFinish(void);

	///
	/// @var start
	/// @description
	/// Attribute start has no special properties.
	///
	/// References the OccurrenceSpecification that designates the start of the Action or Behavior.
	///
	virtual std::shared_ptr<UML::Interactions::OccurrenceSpecification> 	getStart(void) const;

	virtual void	setStart(std::shared_ptr<UML::Interactions::OccurrenceSpecification> newStart);
	virtual void	clearStart(void);

};

} // Interactions
} // UML

#endif // UML_INTERACTIONS_EXECUTIONSPECIFICATION
