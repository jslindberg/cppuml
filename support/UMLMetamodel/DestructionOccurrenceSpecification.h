///
/// @header UML::Interactions::DestructionOccurrenceSpecification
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
/// @class DestructionOccurrenceSpecification
///
/// @description
///
/// A DestructionOccurenceSpecification models the destruction of an object.
///
/// Rule:  no_occurrence_specifications_below
/// Description:
///	No other OccurrenceSpecifications on a given Lifeline in an InteractionOperand may appear below a DestructionOccurrenceSpecification.
/// Body:
///	let o : InteractionOperand = enclosingOperand in o->notEmpty() and 
///	let peerEvents : OrderedSet(OccurrenceSpecification) = covered.events->select(enclosingOperand = o)
///	in peerEvents->last() = self
///

#ifndef UML_INTERACTIONS_DESTRUCTIONOCCURRENCESPECIFICATION
#define UML_INTERACTIONS_DESTRUCTIONOCCURRENCESPECIFICATION

#include <MessageOccurrenceSpecification.h>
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

class DestructionOccurrenceSpecification :
  public virtual MessageOccurrenceSpecification
{
protected:
public:
	DestructionOccurrenceSpecification(void);
};

} // Interactions
} // UML

#endif // UML_INTERACTIONS_DESTRUCTIONOCCURRENCESPECIFICATION
