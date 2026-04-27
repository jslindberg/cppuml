///
/// @header UML::Interactions::InteractionOperand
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
/// @class InteractionOperand
///
/// @description
///
/// An InteractionOperand is contained in a CombinedFragment. An InteractionOperand represents one operand of the expression given by the enclosing CombinedFragment.
///
/// Rule:  guard_contain_references
/// Description:
///	The guard must contain only references to values local to the Lifeline on which it resides, or values global to the whole Interaction.
/// Body:
///	<empty>
///
/// Rule:  guard_directly_prior
/// Description:
///	The guard must be placed directly prior to (above) the OccurrenceSpecification that will become the first OccurrenceSpecification within this InteractionOperand.
/// Body:
///	<empty>
///

#ifndef UML_INTERACTIONS_INTERACTIONOPERAND
#define UML_INTERACTIONS_INTERACTIONOPERAND

#include <InteractionFragment.h>
#include <Namespace.h>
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
		class InteractionFragment;
		class InteractionConstraint;
	}
}

namespace UML
{
namespace Interactions
{

class InteractionOperand :
  public virtual InteractionFragment,
  public virtual UML::CommonStructure::Namespace
{
protected:
	mutable std::vector<std::shared_ptr<UML::Interactions::InteractionFragment>>	_fragment;
	///
	/// @var fragment
	/// @description
	/// Attribute fragment has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///   Ordered
	///
	/// The fragments of the operand.
	///

	mutable std::shared_ptr<UML::Interactions::InteractionConstraint>	_guard;
	///
	/// @var guard
	/// @description
	/// Attribute guard has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// Constraint of the operand.
	///

public:
	InteractionOperand(void);
	///
	/// @var fragment
	/// @description
	/// Attribute fragment has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedMember
	///   Ordered
	///
	/// The fragments of the operand.
	///
	virtual const std::vector<std::shared_ptr<UML::Interactions::InteractionFragment>> & 	getFragment(void) const;

	virtual void	addFragment(std::shared_ptr<UML::Interactions::InteractionFragment> newFragment);
	virtual void	removeFragment(std::shared_ptr<UML::Interactions::InteractionFragment> oldFragment);
	virtual void	clearFragment(void);

	///
	/// @var guard
	/// @description
	/// Attribute guard has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// Constraint of the operand.
	///
	virtual std::shared_ptr<UML::Interactions::InteractionConstraint> 	getGuard(void) const;

	virtual void	setGuard(std::shared_ptr<UML::Interactions::InteractionConstraint> newGuard);
	virtual void	clearGuard(void);

};

} // Interactions
} // UML

#endif // UML_INTERACTIONS_INTERACTIONOPERAND
