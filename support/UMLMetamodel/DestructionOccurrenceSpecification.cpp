///
/// @header UML::Interactions::DestructionOccurrenceSpecification
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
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

#include <DestructionOccurrenceSpecification.h>


UML::Interactions::DestructionOccurrenceSpecification::DestructionOccurrenceSpecification(void)
{
}
