///
/// @header UML::Actions::StartObjectBehaviorAction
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
/// @class StartObjectBehaviorAction
///
/// @description
///
/// A StartObjectBehaviorAction is an InvocationAction that starts the execution either of a directly instantiated Behavior or of the classifierBehavior of an object. Argument values may be supplied for the input Parameters of the Behavior. If the Behavior is invoked synchronously, then output values may be obtained for output Parameters.
///
/// Rule:  multiplicity_of_object
/// Description:
///	The multiplicity of the object InputPin must be 1..1.
/// Body:
///	object.is(1,1)
///
/// Rule:  type_of_object
/// Description:
///	The type of the object InputPin must be either a Behavior or a BehavioredClassifier with a classifierBehavior.
/// Body:
///	self.behavior()<>null
///
/// Rule:  no_onport
/// Description:
///	A StartObjectBehaviorAction may not specify onPort.
/// Body:
///	onPort->isEmpty()
///

#ifndef UML_ACTIONS_STARTOBJECTBEHAVIORACTION
#define UML_ACTIONS_STARTOBJECTBEHAVIORACTION

#include <CallAction.h>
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
		class InputPin;
	}
	namespace Classification
	{
		class Parameter;
	}
	namespace CommonBehavior
	{
		class Behavior;
	}
}

namespace UML
{
namespace Actions
{

class StartObjectBehaviorAction :
  public virtual CallAction
{
protected:
	mutable std::shared_ptr<UML::Actions::InputPin>	_object;
	///
	/// @var object
	/// @description
	/// Attribute object has the following properties:
	///   Subsets attribute UML::Actions::Action::input
	///
	/// An InputPin that holds the object that is either a Behavior to be started or has a classifierBehavior to be started.
	///

public:
	StartObjectBehaviorAction(void);
	///
	/// @var object
	/// @description
	/// Attribute object has the following properties:
	///   Subsets attribute UML::Actions::Action::input
	///
	/// An InputPin that holds the object that is either a Behavior to be started or has a classifierBehavior to be started.
	///
	virtual std::shared_ptr<UML::Actions::InputPin> 	getObject(void) const;

	virtual void	setObject(std::shared_ptr<UML::Actions::InputPin> newObject);
	virtual void	clearObject(void);


	///
	/// @method outputParameters
	/// @return std::vector<std::shared_ptr<UML::Classification::Parameter>>
	/// @description
	///
	/// Return the inout, out and return ownedParameters of the Behavior being called.
	///
	virtual std::vector<std::shared_ptr<UML::Classification::Parameter>>	outputParameters(void);

	///
	/// @method inputParameters
	/// @return std::vector<std::shared_ptr<UML::Classification::Parameter>>
	/// @description
	///
	/// Return the in and inout ownedParameters of the Behavior being called.
	///
	virtual std::vector<std::shared_ptr<UML::Classification::Parameter>>	inputParameters(void);

	///
	/// @method behavior
	/// @return std::shared_ptr<UML::CommonBehavior::Behavior>
	/// @description
	///
	/// If the type of the object InputPin is a Behavior, then that Behavior. Otherwise, if the type of the object InputPin is a BehavioredClassifier, then the classifierBehavior of that BehavioredClassifier.
	///
	virtual std::shared_ptr<UML::CommonBehavior::Behavior>	behavior(void);
};

} // Actions
} // UML

#endif // UML_ACTIONS_STARTOBJECTBEHAVIORACTION
