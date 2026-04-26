//
// ActionsEnumerations.h
//
// Created by Jon Lindberg on 2023-7-9.
// Copyright 2023 Jon Lindberg.  All rights reserved.
//

#ifndef UML_ACTIONS
#define UML_ACTIONS

namespace UML
{
namespace Actions
{

///
/// @enum ExpansionKind
///
/// @description
/// ExpansionKind is an enumeration type used to specify how an ExpansionRegion executes its contents.
///
enum ExpansionKind
{
	PARALLEL,
		///
		/// @enum ExpansionKind
		/// @const parallel
		///
		/// @description
		/// The content of the ExpansionRegion is executed concurrently for the elements of the input collections.
		///
	ITERATIVE,
		///
		/// @enum ExpansionKind
		/// @const iterative
		///
		/// @description
		/// The content of the ExpansionRegion is executed iteratively for the elements of the input collections, in the order of the input elements, if the collections are ordered.
		///
	STREAM
		///
		/// @enum ExpansionKind
		/// @const stream
		///
		/// @description
		/// A stream of input collection elements flows into a single execution of the content of the ExpansionRegion, in the order of the collection elements if the input collections are ordered.
		///
};

} // Actions
} // UML

#endif // UML_ACTIONS
