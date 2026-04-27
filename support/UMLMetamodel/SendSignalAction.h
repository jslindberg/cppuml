///
/// @header UML::Actions::SendSignalAction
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
/// @class SendSignalAction
///
/// @description
///
/// A SendSignalAction is an InvocationAction that creates a Signal instance and transmits it to the target object. Values from the argument InputPins are used to provide values for the attributes of the Signal. The requestor continues execution immediately after the Signal instance is sent out and cannot receive reply values.
///
/// Rule:  type_ordering_multiplicity
/// Description:
///	The type, ordering, and multiplicity of an argument InputPin must be the same as the corresponding attribute of the signal.
/// Body:
///	let attribute: OrderedSet(Property) = signal.allAttributes() in
///	Sequence{1..argument->size()}->forAll(i | 
///		argument->at(i).type.conformsTo(attribute->at(i).type) and 
///		argument->at(i).isOrdered = attribute->at(i).isOrdered and
///		argument->at(i).compatibleWith(attribute->at(i)))
///
/// Rule:  number_order
/// Description:
///	The number and order of argument InputPins must be the same as the number and order of attributes of the signal.
/// Body:
///	argument->size()=signal.allAttributes()->size()
///
/// Rule:  type_target_pin
/// Description:
///	If onPort is not empty, the Port given by onPort must be an owned or inherited feature of the type of the target InputPin.
/// Body:
///	not onPort->isEmpty() implies target.type.oclAsType(Classifier).allFeatures()->includes(onPort)
///

#ifndef UML_ACTIONS_SENDSIGNALACTION
#define UML_ACTIONS_SENDSIGNALACTION

#include <InvocationAction.h>
#include <ActionsEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace SimpleClassifiers
	{
		class Signal;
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

class SendSignalAction :
  public virtual InvocationAction
{
protected:
	mutable std::shared_ptr<UML::SimpleClassifiers::Signal>	_signal;
	///
	/// @var signal
	/// @description
	/// Attribute signal has no special properties.
	///
	/// The Signal whose instance is transmitted to the target.
	///

	mutable std::shared_ptr<UML::Actions::InputPin>	_target;
	///
	/// @var target
	/// @description
	/// Attribute target has the following properties:
	///   Subsets attribute UML::Actions::Action::input
	///
	/// The InputPin that provides the target object to which the Signal instance is sent.
	///

public:
	SendSignalAction(void);
	///
	/// @var signal
	/// @description
	/// Attribute signal has no special properties.
	///
	/// The Signal whose instance is transmitted to the target.
	///
	virtual std::shared_ptr<UML::SimpleClassifiers::Signal> 	getSignal(void) const;

	virtual void	setSignal(std::shared_ptr<UML::SimpleClassifiers::Signal> newSignal);
	virtual void	clearSignal(void);

	///
	/// @var target
	/// @description
	/// Attribute target has the following properties:
	///   Subsets attribute UML::Actions::Action::input
	///
	/// The InputPin that provides the target object to which the Signal instance is sent.
	///
	virtual std::shared_ptr<UML::Actions::InputPin> 	getTarget(void) const;

	virtual void	setTarget(std::shared_ptr<UML::Actions::InputPin> newTarget);
	virtual void	clearTarget(void);

};

} // Actions
} // UML

#endif // UML_ACTIONS_SENDSIGNALACTION
