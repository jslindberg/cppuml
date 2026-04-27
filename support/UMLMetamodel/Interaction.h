///
/// @header UML::Interactions::Interaction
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
/// @class Interaction
///
/// @description
///
/// An Interaction is a unit of Behavior that focuses on the observable exchange of information between connectable elements.
///
/// Rule:  not_contained
/// Description:
///	An Interaction instance must not be contained within another Interaction instance.
/// Body:
///	enclosingInteraction->isEmpty()
///

#ifndef UML_INTERACTIONS_INTERACTION
#define UML_INTERACTIONS_INTERACTION

#include <InteractionFragment.h>
#include <Behavior.h>
#include <InteractionsEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace Actions
	{
		class Action;
	}
	namespace Interactions
	{
		class Gate;
		class InteractionFragment;
		class Lifeline;
		class Message;
	}
}

namespace UML
{
namespace Interactions
{

class Interaction :
  public virtual InteractionFragment,
  public virtual UML::CommonBehavior::Behavior
{
protected:
	mutable std::vector<std::shared_ptr<UML::Actions::Action>>	_action;
	///
	/// @var action
	/// @description
	/// Attribute action has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// Actions owned by the Interaction.
	///

	mutable std::vector<std::shared_ptr<UML::Interactions::Gate>>	_formalGate;
	///
	/// @var formalGate
	/// @description
	/// Attribute formalGate has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///
	/// Specifies the gates that form the message interface between this Interaction and any InteractionUses which reference it.
	///

	mutable std::vector<std::shared_ptr<UML::Interactions::InteractionFragment>>	_fragment;
	///
	/// @var fragment
	/// @description
	/// Attribute fragment has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///   Ordered
	///
	/// The ordered set of fragments in the Interaction.
	///

	mutable std::vector<std::shared_ptr<UML::Interactions::Lifeline>>	_lifeline;
	///
	/// @var lifeline
	/// @description
	/// Attribute lifeline has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///
	/// Specifies the participants in this Interaction.
	///

	mutable std::vector<std::shared_ptr<UML::Interactions::Message>>	_message;
	///
	/// @var message
	/// @description
	/// Attribute message has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///
	/// The Messages contained in this Interaction.
	///

public:
	Interaction(void);
	///
	/// @var action
	/// @description
	/// Attribute action has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// Actions owned by the Interaction.
	///
	virtual const std::vector<std::shared_ptr<UML::Actions::Action>> & 	getAction(void) const;

	virtual void	addAction(std::shared_ptr<UML::Actions::Action> newAction);
	virtual void	removeAction(std::shared_ptr<UML::Actions::Action> oldAction);
	virtual void	clearAction(void);

	///
	/// @var formalGate
	/// @description
	/// Attribute formalGate has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///
	/// Specifies the gates that form the message interface between this Interaction and any InteractionUses which reference it.
	///
	virtual const std::vector<std::shared_ptr<UML::Interactions::Gate>> & 	getFormalGate(void) const;

	virtual void	addFormalGate(std::shared_ptr<UML::Interactions::Gate> newFormalGate);
	virtual void	removeFormalGate(std::shared_ptr<UML::Interactions::Gate> oldFormalGate);
	virtual void	clearFormalGate(void);

	///
	/// @var fragment
	/// @description
	/// Attribute fragment has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///   Ordered
	///
	/// The ordered set of fragments in the Interaction.
	///
	virtual const std::vector<std::shared_ptr<UML::Interactions::InteractionFragment>> & 	getFragment(void) const;

	virtual void	addFragment(std::shared_ptr<UML::Interactions::InteractionFragment> newFragment);
	virtual void	removeFragment(std::shared_ptr<UML::Interactions::InteractionFragment> oldFragment);
	virtual void	clearFragment(void);

	///
	/// @var lifeline
	/// @description
	/// Attribute lifeline has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///
	/// Specifies the participants in this Interaction.
	///
	virtual const std::vector<std::shared_ptr<UML::Interactions::Lifeline>> & 	getLifeline(void) const;

	virtual void	addLifeline(std::shared_ptr<UML::Interactions::Lifeline> newLifeline);
	virtual void	removeLifeline(std::shared_ptr<UML::Interactions::Lifeline> oldLifeline);
	virtual void	clearLifeline(void);

	///
	/// @var message
	/// @description
	/// Attribute message has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///
	/// The Messages contained in this Interaction.
	///
	virtual const std::vector<std::shared_ptr<UML::Interactions::Message>> & 	getMessage(void) const;

	virtual void	addMessage(std::shared_ptr<UML::Interactions::Message> newMessage);
	virtual void	removeMessage(std::shared_ptr<UML::Interactions::Message> oldMessage);
	virtual void	clearMessage(void);

};

} // Interactions
} // UML

#endif // UML_INTERACTIONS_INTERACTION
