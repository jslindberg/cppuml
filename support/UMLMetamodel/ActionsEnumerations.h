//
// ActionsEnumerations.h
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
