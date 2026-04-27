///
/// @header UML::CommonBehavior::SignalEvent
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
/// @class SignalEvent
///
/// @description
///
/// A SignalEvent represents the receipt of an asynchronous Signal instance.
///

#include <SignalEvent.h>

#include <Signal.h>

UML::CommonBehavior::SignalEvent::SignalEvent(void)
{
}

std::shared_ptr<UML::SimpleClassifiers::Signal> UML::CommonBehavior::SignalEvent::getSignal(void) const
{
	return _signal;
}

void UML::CommonBehavior::SignalEvent::setSignal(std::shared_ptr<UML::SimpleClassifiers::Signal> newSignal)
{
	_signal	= newSignal;
}

void UML::CommonBehavior::SignalEvent::clearSignal(void)
{
	_signal.reset();
}
