///
/// @header UML::Interactions::ConsiderIgnoreFragment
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
/// @class ConsiderIgnoreFragment
///
/// @description
///
/// A ConsiderIgnoreFragment is a kind of CombinedFragment that is used for the consider and ignore cases, which require lists of pertinent Messages to be specified.
///
/// Rule:  consider_or_ignore
/// Description:
///	The interaction operator of a ConsiderIgnoreFragment must be either 'consider' or 'ignore'.
/// Body:
///	(interactionOperator =  InteractionOperatorKind::consider) or (interactionOperator =  InteractionOperatorKind::ignore)
///
/// Rule:  type
/// Description:
///	The NamedElements must be of a type of element that can be a signature for a message (i.e.., an Operation, or a Signal).
/// Body:
///	message->forAll(m | m.oclIsKindOf(Operation) or m.oclIsKindOf(Signal))
///

#ifndef UML_INTERACTIONS_CONSIDERIGNOREFRAGMENT
#define UML_INTERACTIONS_CONSIDERIGNOREFRAGMENT

#include <CombinedFragment.h>
#include <InteractionsEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace CommonStructure
	{
		class NamedElement;
	}
}

namespace UML
{
namespace Interactions
{

class ConsiderIgnoreFragment :
  public virtual CombinedFragment
{
protected:
	mutable std::vector<std::shared_ptr<UML::CommonStructure::NamedElement>>	_message;
	///
	/// @var message
	/// @description
	/// Attribute message has no special properties.
	///
	/// The set of messages that apply to this fragment.
	///

public:
	ConsiderIgnoreFragment(void);
	///
	/// @var message
	/// @description
	/// Attribute message has no special properties.
	///
	/// The set of messages that apply to this fragment.
	///
	virtual const std::vector<std::shared_ptr<UML::CommonStructure::NamedElement>> & 	getMessage(void) const;

	virtual void	addMessage(std::shared_ptr<UML::CommonStructure::NamedElement> newMessage);
	virtual void	removeMessage(std::shared_ptr<UML::CommonStructure::NamedElement> oldMessage);
	virtual void	clearMessage(void);

};

} // Interactions
} // UML

#endif // UML_INTERACTIONS_CONSIDERIGNOREFRAGMENT
