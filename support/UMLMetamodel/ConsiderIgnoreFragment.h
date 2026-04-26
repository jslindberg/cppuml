///
/// @header UML::Interactions::ConsiderIgnoreFragment
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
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