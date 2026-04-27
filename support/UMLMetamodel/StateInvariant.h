///
/// @header UML::Interactions::StateInvariant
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
/// @class StateInvariant
///
/// @description
///
/// A StateInvariant is a runtime constraint on the participants of the Interaction. It may be used to specify a variety of different kinds of Constraints, such as values of Attributes or Variables, internal or external States, and so on. A StateInvariant is an InteractionFragment and it is placed on a Lifeline.
///

#ifndef UML_INTERACTIONS_STATEINVARIANT
#define UML_INTERACTIONS_STATEINVARIANT

#include <InteractionFragment.h>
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
		class Lifeline;
	}
	namespace CommonStructure
	{
		class Constraint;
	}
}

namespace UML
{
namespace Interactions
{

class StateInvariant :
  public virtual InteractionFragment
{
protected:
	mutable std::shared_ptr<UML::Interactions::Lifeline>	_covered;
	///
	/// @var covered
	/// @description
	/// Attribute covered has the following properties:
	///   Redefines attribute UML::Interactions::InteractionFragment::_covered
	///
	/// References the Lifeline on which the StateInvariant appears.
	///

	mutable std::shared_ptr<UML::CommonStructure::Constraint>	_invariant;
	///
	/// @var invariant
	/// @description
	/// Attribute invariant has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// A Constraint that should hold at runtime for this StateInvariant.
	///

public:
	StateInvariant(void);
	///
	/// @var covered
	/// @description
	/// Attribute covered has the following properties:
	///   Redefines attribute UML::Interactions::InteractionFragment::_covered
	///
	/// References the Lifeline on which the StateInvariant appears.
	///
	virtual std::shared_ptr<UML::Interactions::Lifeline> 	getCoveredRedefined(void) const;

	virtual void	setCoveredRedefined(std::shared_ptr<UML::Interactions::Lifeline> newCovered);
	virtual void	clearCoveredRedefined(void);

	///
	/// @var invariant
	/// @description
	/// Attribute invariant has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// A Constraint that should hold at runtime for this StateInvariant.
	///
	virtual std::shared_ptr<UML::CommonStructure::Constraint> 	getInvariant(void) const;

	virtual void	setInvariant(std::shared_ptr<UML::CommonStructure::Constraint> newInvariant);
	virtual void	clearInvariant(void);

};

} // Interactions
} // UML

#endif // UML_INTERACTIONS_STATEINVARIANT
