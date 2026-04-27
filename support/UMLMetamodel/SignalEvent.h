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
