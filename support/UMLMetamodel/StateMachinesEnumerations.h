//
// StateMachinesEnumerations.h
//
// Created by Jon Lindberg on 2023-7-9.
// Copyright 2023 Jon Lindberg.  All rights reserved.
//

#ifndef UML_STATEMACHINES
#define UML_STATEMACHINES

namespace UML
{
namespace StateMachines
{

///
/// @enum PseudostateKind
///
/// @description
/// PseudostateKind is an Enumeration type that is used to differentiate various kinds of Pseudostates.
///
enum PseudostateKind
{
	INITIAL,
		///
		/// @enum PseudostateKind
		/// @const initial
		///
	DEEPHISTORY,
		///
		/// @enum PseudostateKind
		/// @const deepHistory
		///
	SHALLOWHISTORY,
		///
		/// @enum PseudostateKind
		/// @const shallowHistory
		///
	JOIN,
		///
		/// @enum PseudostateKind
		/// @const join
		///
	FORK,
		///
		/// @enum PseudostateKind
		/// @const fork
		///
	JUNCTION,
		///
		/// @enum PseudostateKind
		/// @const junction
		///
	CHOICE,
		///
		/// @enum PseudostateKind
		/// @const choice
		///
	ENTRYPOINT,
		///
		/// @enum PseudostateKind
		/// @const entryPoint
		///
	EXITPOINT,
		///
		/// @enum PseudostateKind
		/// @const exitPoint
		///
	TERMINATE
		///
		/// @enum PseudostateKind
		/// @const terminate
		///
};

///
/// @enum TransitionKind
///
/// @description
/// TransitionKind is an Enumeration type used to differentiate the various kinds of Transitions.
///
enum TransitionKind
{
	INTERNAL,
		///
		/// @enum TransitionKind
		/// @const internal
		///
		/// @description
		/// Implies that the Transition, if triggered, occurs without exiting or entering the source State (i.e., it does not cause a state change). This means that the entry or exit condition of the source State will not be invoked. An internal Transition can be taken even if the SateMachine is in one or more Regions nested within the associated State.
		///
	LOCAL,
		///
		/// @enum TransitionKind
		/// @const local
		///
		/// @description
		/// Implies that the Transition, if triggered, will not exit the composite (source) State, but it will exit and re-enter any state within the composite State that is in the current state configuration.
		///
	EXTERNAL
		///
		/// @enum TransitionKind
		/// @const external
		///
		/// @description
		/// Implies that the Transition, if triggered, will exit the composite (source) State.
		///
};

} // StateMachines
} // UML

#endif // UML_STATEMACHINES
