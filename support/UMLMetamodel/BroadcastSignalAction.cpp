///
/// @header UML::Actions::BroadcastSignalAction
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
/// @class BroadcastSignalAction
///
/// @description
///
/// A BroadcastSignalAction is an InvocationAction that transmits a Signal instance to all the potential target objects in the system. Values from the argument InputPins are used to provide values for the attributes of the Signal. The requestor continues execution immediately after the Signal instances are sent out and cannot receive reply values.
///
/// Rule:  number_of_arguments
/// Description:
///	The number of argument InputPins must be the same as the number of attributes in the signal.
/// Body:
///	argument->size() = signal.allAttributes()->size()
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
/// Rule:  no_onport
/// Description:
///	A BroadcaseSignalAction may not specify onPort.
/// Body:
///	onPort=null
///

#include <BroadcastSignalAction.h>

#include <Signal.h>

UML::Actions::BroadcastSignalAction::BroadcastSignalAction(void)
{
}

std::shared_ptr<UML::SimpleClassifiers::Signal> UML::Actions::BroadcastSignalAction::getSignal(void) const
{
	return _signal;
}

void UML::Actions::BroadcastSignalAction::setSignal(std::shared_ptr<UML::SimpleClassifiers::Signal> newSignal)
{
	_signal	= newSignal;
}

void UML::Actions::BroadcastSignalAction::clearSignal(void)
{
	_signal.reset();
}
