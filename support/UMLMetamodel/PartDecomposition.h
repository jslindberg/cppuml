///
/// @header UML::Interactions::PartDecomposition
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
/// @class PartDecomposition
///
/// @description
///
/// A PartDecomposition is a description of the internal Interactions of one Lifeline relative to an Interaction.
///
/// Rule:  commutativity_of_decomposition
/// Description:
///	Assume that within Interaction X, Lifeline L is of class C and decomposed to D. Assume also that there is within X an InteractionUse (say) U that covers L. According to the constraint above U will have a counterpart CU within D. Within the Interaction referenced by U, L should also be decomposed, and the decomposition should reference CU. (This rule is called commutativity of decomposition.)
/// Body:
///	<empty>
///
/// Rule:  assume
/// Description:
///	Assume that within Interaction X, Lifeline L is of class C and decomposed to D. Within X there is a sequence of constructs along L (such constructs are CombinedFragments, InteractionUse and (plain) OccurrenceSpecifications). Then a corresponding sequence of constructs must appear within D, matched one-to-one in the same order. i) CombinedFragment covering L are matched with an extra-global CombinedFragment in D. ii) An InteractionUse covering L is matched with a global (i.e., covering all Lifelines) InteractionUse in D. iii) A plain OccurrenceSpecification on L is considered an actualGate that must be matched by a formalGate of D.
/// Body:
///	<empty>
///
/// Rule:  parts_of_internal_structures
/// Description:
///	PartDecompositions apply only to Parts that are Parts of Internal Structures not to Parts of Collaborations.
/// Body:
///	<empty>
///

#ifndef UML_INTERACTIONS_PARTDECOMPOSITION
#define UML_INTERACTIONS_PARTDECOMPOSITION

#include <InteractionUse.h>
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

class PartDecomposition :
  public virtual InteractionUse
{
protected:
public:
	PartDecomposition(void);
};

} // Interactions
} // UML

#endif // UML_INTERACTIONS_PARTDECOMPOSITION
