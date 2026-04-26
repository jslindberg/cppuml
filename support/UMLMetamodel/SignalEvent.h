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

#ifndef UML_COMMONBEHAVIOR_SIGNALEVENT
#define UML_COMMONBEHAVIOR_SIGNALEVENT

#include <MessageEvent.h>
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
}

namespace UML
{
namespace CommonBehavior
{

class SignalEvent :
  public virtual MessageEvent
{
protected:
	mutable std::shared_ptr<UML::SimpleClassifiers::Signal>	_signal;
	///
	/// @var signal
	/// @description
	/// Attribute signal has no special properties.
	///
	/// The specific Signal that is associated with this SignalEvent.
	///

public:
	SignalEvent(void);
	///
	/// @var signal
	/// @description
	/// Attribute signal has no special properties.
	///
	/// The specific Signal that is associated with this SignalEvent.
	///
	virtual std::shared_ptr<UML::SimpleClassifiers::Signal> 	getSignal(void) const;

	virtual void	setSignal(std::shared_ptr<UML::SimpleClassifiers::Signal> newSignal);
	virtual void	clearSignal(void);

};

} // CommonBehavior
} // UML

#endif // UML_COMMONBEHAVIOR_SIGNALEVENT