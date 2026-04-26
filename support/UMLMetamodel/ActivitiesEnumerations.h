//
// ActivitiesEnumerations.h
//
// Created by Jon Lindberg on 2023-7-9.
// Copyright 2023 Jon Lindberg.  All rights reserved.
//

#ifndef UML_ACTIVITIES
#define UML_ACTIVITIES

namespace UML
{
namespace Activities
{

///
/// @enum ObjectNodeOrderingKind
///
/// @description
/// ObjectNodeOrderingKind is an enumeration indicating queuing order for offering the tokens held by an ObjectNode.
///
enum ObjectNodeOrderingKind
{
	UNORDERED,
		///
		/// @enum ObjectNodeOrderingKind
		/// @const unordered
		///
		/// @description
		/// Indicates that tokens are unordered.
		///
	ORDERED,
		///
		/// @enum ObjectNodeOrderingKind
		/// @const ordered
		///
		/// @description
		/// Indicates that tokens are ordered.
		///
	LIFO,
		///
		/// @enum ObjectNodeOrderingKind
		/// @const LIFO
		///
		/// @description
		/// Indicates that tokens are queued in a last in, first out manner.
		///
	FIFO
		///
		/// @enum ObjectNodeOrderingKind
		/// @const FIFO
		///
		/// @description
		/// Indicates that tokens are queued in a first in, first out manner.
		///
};

} // Activities
} // UML

#endif // UML_ACTIVITIES
