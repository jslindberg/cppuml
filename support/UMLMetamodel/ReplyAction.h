///
/// @header UML::Actions::ReplyAction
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
/// @class ReplyAction
///
/// @description
///
/// A ReplyAction is an Action that accepts a set of reply values and a value containing return information produced by a previous AcceptCallAction. The ReplyAction returns the values to the caller of the previous call, completing execution of the call.
///
/// Rule:  pins_match_parameter
/// Description:
///	The replyValue InputPins must match the output (return, out, and inout) parameters of the operation of the event of the replyToCall Trigger in number, type, ordering, and multiplicity.
/// Body:
///	let parameter:OrderedSet(Parameter) = replyToCall.event.oclAsType(CallEvent).operation.outputParameters() in
///	replyValue->size()=parameter->size() and
///	Sequence{1..replyValue->size()}->forAll(i |
///		replyValue->at(i).type.conformsTo(parameter->at(i).type) and
///		replyValue->at(i).isOrdered=parameter->at(i).isOrdered and
///		replyValue->at(i).compatibleWith(parameter->at(i)))
///
/// Rule:  event_on_reply_to_call_trigger
/// Description:
///	The event of the replyToCall Trigger must be a CallEvent.
/// Body:
///	replyToCall.event.oclIsKindOf(CallEvent)
///

#ifndef UML_ACTIONS_REPLYACTION
#define UML_ACTIONS_REPLYACTION

#include <Action.h>
#include <ActionsEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace CommonBehavior
	{
		class Trigger;
	}
	namespace Actions
	{
		class InputPin;
	}
}

namespace UML
{
namespace Actions
{

class ReplyAction :
  public virtual Action
{
protected:
	mutable std::shared_ptr<UML::CommonBehavior::Trigger>	_replyToCall;
	///
	/// @var replyToCall
	/// @description
	/// Attribute replyToCall has no special properties.
	///
	/// The Trigger specifying the Operation whose call is being replied to.
	///

	mutable std::vector<std::shared_ptr<UML::Actions::InputPin>>	_replyValue;
	///
	/// @var replyValue
	/// @description
	/// Attribute replyValue has the following properties:
	///   Subsets attribute UML::Actions::Action::input
	///   Ordered
	///
	/// A list of InputPins providing the values for the output (inout, out, and return) Parameters of the Operation. These values are returned to the caller.
	///

	mutable std::shared_ptr<UML::Actions::InputPin>	_returnInformation;
	///
	/// @var returnInformation
	/// @description
	/// Attribute returnInformation has the following properties:
	///   Subsets attribute UML::Actions::Action::input
	///
	/// An InputPin that holds the return information value produced by an earlier AcceptCallAction.
	///

public:
	ReplyAction(void);
	///
	/// @var replyToCall
	/// @description
	/// Attribute replyToCall has no special properties.
	///
	/// The Trigger specifying the Operation whose call is being replied to.
	///
	virtual std::shared_ptr<UML::CommonBehavior::Trigger> 	getReplyToCall(void) const;

	virtual void	setReplyToCall(std::shared_ptr<UML::CommonBehavior::Trigger> newReplyToCall);
	virtual void	clearReplyToCall(void);

	///
	/// @var replyValue
	/// @description
	/// Attribute replyValue has the following properties:
	///   Subsets attribute UML::Actions::Action::input
	///   Ordered
	///
	/// A list of InputPins providing the values for the output (inout, out, and return) Parameters of the Operation. These values are returned to the caller.
	///
	virtual const std::vector<std::shared_ptr<UML::Actions::InputPin>> & 	getReplyValue(void) const;

	virtual void	addReplyValue(std::shared_ptr<UML::Actions::InputPin> newReplyValue);
	virtual void	removeReplyValue(std::shared_ptr<UML::Actions::InputPin> oldReplyValue);
	virtual void	clearReplyValue(void);

	///
	/// @var returnInformation
	/// @description
	/// Attribute returnInformation has the following properties:
	///   Subsets attribute UML::Actions::Action::input
	///
	/// An InputPin that holds the return information value produced by an earlier AcceptCallAction.
	///
	virtual std::shared_ptr<UML::Actions::InputPin> 	getReturnInformation(void) const;

	virtual void	setReturnInformation(std::shared_ptr<UML::Actions::InputPin> newReturnInformation);
	virtual void	clearReturnInformation(void);

};

} // Actions
} // UML

#endif // UML_ACTIONS_REPLYACTION
