//
// ActivitiesEnumerations.h
//
// Created by Jon Lindberg on 2023-7-9.
// Copyright 2023 Jon Lindberg.  All rights reserved.
//
// cppuml is free software: you can redistribute it and/or modify it under the
// terms of the GNU Lesser General Public License as published by the Free
// Software Foundation, either version 3 of the License, or (at your option)
// any later version.
//
// cppuml is distributed in the hope that it will be useful, but WITHOUT ANY
// WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR
// A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more
// details.
//
// You should have received a copy of the GNU Lesser General Public License
// along with cppuml. If not, see <https://www.gnu.org/licenses/>.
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
