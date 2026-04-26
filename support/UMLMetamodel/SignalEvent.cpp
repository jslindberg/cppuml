///
/// @header UML::CommonBehavior::SignalEvent
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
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
