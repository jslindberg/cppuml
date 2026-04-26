///
/// @header UML::StateMachines::ProtocolConformance
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class ProtocolConformance
///
/// @description
///
/// A ProtocolStateMachine can be redefined into a more specific ProtocolStateMachine or into behavioral StateMachine. ProtocolConformance declares that the specific ProtocolStateMachine specifies a protocol that conforms to the general ProtocolStateMachine or that the specific behavioral StateMachine abides by the protocol of the general ProtocolStateMachine.
///

#include <ProtocolConformance.h>

#include <ProtocolStateMachine.h>

UML::StateMachines::ProtocolConformance::ProtocolConformance(void)
{
}

std::shared_ptr<UML::StateMachines::ProtocolStateMachine> UML::StateMachines::ProtocolConformance::getGeneralMachine(void) const
{
	return _generalMachine;
}

void UML::StateMachines::ProtocolConformance::setGeneralMachine(std::shared_ptr<UML::StateMachines::ProtocolStateMachine> newGeneralMachine)
{
	_generalMachine	= newGeneralMachine;

	addTarget(newGeneralMachine);
}

void UML::StateMachines::ProtocolConformance::clearGeneralMachine(void)
{
	removeTarget(_generalMachine);

	_generalMachine.reset();
}

std::shared_ptr<UML::StateMachines::ProtocolStateMachine> UML::StateMachines::ProtocolConformance::getSpecificMachine(void) const
{
	return _specificMachine;
}

void UML::StateMachines::ProtocolConformance::setSpecificMachine(std::shared_ptr<UML::StateMachines::ProtocolStateMachine> newSpecificMachine)
{
	_specificMachine	= newSpecificMachine;

	addSource(newSpecificMachine);
	setOwner(newSpecificMachine);
}

void UML::StateMachines::ProtocolConformance::clearSpecificMachine(void)
{
	removeSource(_specificMachine);

	_specificMachine.reset();
}
