//
// StructuredClassifiersEnumerations.h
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

#ifndef UML_STRUCTUREDCLASSIFIERS
#define UML_STRUCTUREDCLASSIFIERS

namespace UML
{
namespace StructuredClassifiers
{

///
/// @enum ConnectorKind
///
/// @description
/// ConnectorKind is an enumeration that defines whether a Connector is an assembly or a delegation.
///
enum ConnectorKind
{
	ASSEMBLY,
		///
		/// @enum ConnectorKind
		/// @const assembly
		///
		/// @description
		/// Indicates that the Connector is an assembly Connector.
		///
	DELEGATION
		///
		/// @enum ConnectorKind
		/// @const delegation
		///
		/// @description
		/// Indicates that the Connector is a delegation Connector.
		///
};

} // StructuredClassifiers
} // UML

#endif // UML_STRUCTUREDCLASSIFIERS
