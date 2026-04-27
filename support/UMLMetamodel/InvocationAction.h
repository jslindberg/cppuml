///
/// @header UML::Actions::InvocationAction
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
/// @class InvocationAction
///
/// @description
///
/// InvocationAction is an abstract class for the various actions that request Behavior invocation.
/// 
///

#ifndef UML_ACTIONS_INVOCATIONACTION
#define UML_ACTIONS_INVOCATIONACTION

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
	namespace StructuredClassifiers
	{
		class Port;
	}
}

namespace UML
{
namespace Actions
{

class InvocationAction :
  public virtual Action
{
protected:
	mutable std::vector<std::shared_ptr<UML::Actions::InputPin>>	_argument;
	///
	/// @var argument
	/// @description
	/// Attribute argument has the following properties:
	///   Subsets attribute UML::Actions::Action::input
	///   Ordered
	///
	/// The InputPins that provide the argument values passed in the invocation request.
	///

	mutable std::shared_ptr<UML::StructuredClassifiers::Port>	_onPort;
	///
	/// @var onPort
	/// @description
	/// Attribute onPort has no special properties.
	///
	/// For CallOperationActions, SendSignalActions, and SendObjectActions, an optional Port of the target object through which the invocation request is sent.
	///

public:
	InvocationAction(void);
	///
	/// @var argument
	/// @description
	/// Attribute argument has the following properties:
	///   Subsets attribute UML::Actions::Action::input
	///   Ordered
	///
	/// The InputPins that provide the argument values passed in the invocation request.
	///
	virtual const std::vector<std::shared_ptr<UML::Actions::InputPin>> & 	getArgument(void) const;

	virtual void	addArgument(std::shared_ptr<UML::Actions::InputPin> newArgument);
	virtual void	removeArgument(std::shared_ptr<UML::Actions::InputPin> oldArgument);
	virtual void	clearArgument(void);

	///
	/// @var onPort
	/// @description
	/// Attribute onPort has no special properties.
	///
	/// For CallOperationActions, SendSignalActions, and SendObjectActions, an optional Port of the target object through which the invocation request is sent.
	///
	virtual std::shared_ptr<UML::StructuredClassifiers::Port> 	getOnPort(void) const;

	virtual void	setOnPort(std::shared_ptr<UML::StructuredClassifiers::Port> newOnPort);
	virtual void	clearOnPort(void);

};

} // Actions
} // UML

#endif // UML_ACTIONS_INVOCATIONACTION
