//
// StructuredClassifiersEnumerations.h
//
// Created by Jon Lindberg on 2023-7-9.
// Copyright 2023 Jon Lindberg.  All rights reserved.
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
