///
/// @header UML::Interactions::MessageEnd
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
/// @class MessageEnd
///
/// @description
///
/// MessageEnd is an abstract specialization of NamedElement that represents what can occur at the end of a Message.
///

#ifndef UML_INTERACTIONS_MESSAGEEND
#define UML_INTERACTIONS_MESSAGEEND

#include <NamedElement.h>
#include <InteractionsEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace Interactions
	{
		class Message;
		class MessageEnd;
		class InteractionFragment;
	}
}

namespace UML
{
namespace Interactions
{

class MessageEnd :
  public virtual UML::CommonStructure::NamedElement
{
protected:
	mutable std::shared_ptr<UML::Interactions::Message>	_message;
	///
	/// @var message
	/// @description
	/// Attribute message has no special properties.
	///
	/// References a Message.
	///

public:
	MessageEnd(void);
	///
	/// @var message
	/// @description
	/// Attribute message has no special properties.
	///
	/// References a Message.
	///
	virtual std::shared_ptr<UML::Interactions::Message> 	getMessage(void) const;

	virtual void	setMessage(std::shared_ptr<UML::Interactions::Message> newMessage);
	virtual void	clearMessage(void);


	///
	/// @method oppositeEnd
	/// @return std::vector<std::shared_ptr<UML::Interactions::MessageEnd>>
	/// @description
	///
	/// This query returns a set including the MessageEnd (if exists) at the opposite end of the Message for this MessageEnd.
	///
	virtual std::vector<std::shared_ptr<UML::Interactions::MessageEnd>>	oppositeEnd(void);

	///
	/// @method isSend
	/// @return bool
	/// @description
	///
	/// This query returns value true if this MessageEnd is a sendEvent.
	///
	virtual bool	isSend(void);

	///
	/// @method isReceive
	/// @return bool
	/// @description
	///
	/// This query returns value true if this MessageEnd is a receiveEvent.
	///
	virtual bool	isReceive(void);

	///
	/// @method enclosingFragment
	/// @return std::vector<std::shared_ptr<UML::Interactions::InteractionFragment>>
	/// @description
	///
	/// This query returns a set including the enclosing InteractionFragment this MessageEnd is enclosed within.
	///
	virtual std::vector<std::shared_ptr<UML::Interactions::InteractionFragment>>	enclosingFragment(void);
};

} // Interactions
} // UML

#endif // UML_INTERACTIONS_MESSAGEEND
