///
/// @header UML::Actions::StartClassifierBehaviorAction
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
/// @class StartClassifierBehaviorAction
///
/// @description
///
/// A StartClassifierBehaviorAction is an Action that starts the classifierBehavior of the input object.
///
/// Rule:  multiplicity
/// Description:
///	The multiplicity of the object InputPin is 1..1
/// Body:
///	object.is(1,1)
///
/// Rule:  type_has_classifier
/// Description:
///	If the InputPin has a type, then the type or one of its ancestors must have a classifierBehavior.
/// Body:
///	object.type->notEmpty() implies 
///	   (object.type.oclIsKindOf(BehavioredClassifier) and object.type.oclAsType(BehavioredClassifier).classifierBehavior<>null)
///

#ifndef UML_ACTIONS_STARTCLASSIFIERBEHAVIORACTION
#define UML_ACTIONS_STARTCLASSIFIERBEHAVIORACTION

#include <Action.h>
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
}

namespace UML
{
namespace Actions
{

class StartClassifierBehaviorAction :
  public virtual Action
{
protected:
	mutable std::shared_ptr<UML::Actions::InputPin>	_object;
	///
	/// @var object
	/// @description
	/// Attribute object has the following properties:
	///   Subsets attribute UML::Actions::Action::input
	///
	/// The InputPin that holds the object whose classifierBehavior is to be started.
	///

public:
	StartClassifierBehaviorAction(void);
	///
	/// @var object
	/// @description
	/// Attribute object has the following properties:
	///   Subsets attribute UML::Actions::Action::input
	///
	/// The InputPin that holds the object whose classifierBehavior is to be started.
	///
	virtual std::shared_ptr<UML::Actions::InputPin> 	getObject(void) const;

	virtual void	setObject(std::shared_ptr<UML::Actions::InputPin> newObject);
	virtual void	clearObject(void);

};

} // Actions
} // UML

#endif // UML_ACTIONS_STARTCLASSIFIERBEHAVIORACTION
