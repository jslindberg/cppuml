///
/// @header UML::StateMachines::ProtocolStateMachine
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
/// @class ProtocolStateMachine
///
/// @description
///
/// A ProtocolStateMachine is always defined in the context of a Classifier. It specifies which BehavioralFeatures of the Classifier can be called in which State and under which conditions, thus specifying the allowed invocation sequences on the Classifier's BehavioralFeatures. A ProtocolStateMachine specifies the possible and permitted Transitions on the instances of its context Classifier, together with the BehavioralFeatures that carry the Transitions. In this manner, an instance lifecycle can be specified for a Classifier, by defining the order in which the BehavioralFeatures can be activated and the States through which an instance progresses during its existence.
///
/// Rule:  classifier_context
/// Description:
///	A ProtocolStateMachine must only have a Classifier context, not a BehavioralFeature context.
/// Body:
///	_'context' <> null and specification = null
///
/// Rule:  deep_or_shallow_history
/// Description:
///	ProtocolStateMachines cannot have deep or shallow history Pseudostates.
/// Body:
///	region->forAll (r | r.subvertex->forAll (v | v.oclIsKindOf(Pseudostate) implies
///	((v.oclAsType(Pseudostate).kind <>  PseudostateKind::deepHistory) and (v.oclAsType(Pseudostate).kind <> PseudostateKind::shallowHistory))))
///
/// Rule:  entry_exit_do
/// Description:
///	The states of a ProtocolStateMachine cannot have entry, exit, or do activity Behaviors.
/// Body:
///	region->forAll(r | r.subvertex->forAll(v | v.oclIsKindOf(State) implies
///	(v.oclAsType(State).entry->isEmpty() and v.oclAsType(State).exit->isEmpty() and v.oclAsType(State).doActivity->isEmpty())))
///
/// Rule:  protocol_transitions
/// Description:
///	All Transitions of a ProtocolStateMachine must be ProtocolTransitions.
/// Body:
///	region->forAll(r | r.transition->forAll(t | t.oclIsTypeOf(ProtocolTransition)))
///

#include <ProtocolStateMachine.h>

#include <ProtocolConformance.h>

UML::StateMachines::ProtocolStateMachine::ProtocolStateMachine(void)
{
}

const std::vector<std::shared_ptr<UML::StateMachines::ProtocolConformance>> & UML::StateMachines::ProtocolStateMachine::getConformance(void) const
{
	return _conformance;
}

void UML::StateMachines::ProtocolStateMachine::addConformance(std::shared_ptr<UML::StateMachines::ProtocolConformance> newConformance)
{
	for (std::vector<std::shared_ptr<UML::StateMachines::ProtocolConformance>>::iterator i = _conformance.begin();
	  i != _conformance.end();
	  i++)
		if (*i == newConformance)
			return;

	_conformance.push_back(newConformance);

	addOwnedElement(newConformance);
	// Attribute Conformance subsets the unnavigable association directedRelationship
}

void UML::StateMachines::ProtocolStateMachine::removeConformance(std::shared_ptr<UML::StateMachines::ProtocolConformance> oldConformance)
{
	removeOwnedElement(oldConformance);
	// Attribute Conformance subsets the unnavigable association directedRelationship

	for (std::vector<std::shared_ptr<UML::StateMachines::ProtocolConformance>>::iterator i = _conformance.begin();
	  i != _conformance.end();
	  i++)
		if (*i == oldConformance)
		{
			_conformance.erase(i);
			return;
		}
}

void UML::StateMachines::ProtocolStateMachine::clearConformance(void)
{
	for (std::vector<std::shared_ptr<UML::StateMachines::ProtocolConformance>>::iterator i = _conformance.begin();
	  i != _conformance.end();
	  i++)
	{
		removeOwnedElement(*i);
		// Attribute Conformance subsets the unnavigable association directedRelationship
	}

	_conformance.clear();
}
