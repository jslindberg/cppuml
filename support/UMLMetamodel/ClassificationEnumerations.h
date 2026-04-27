//
// ClassificationEnumerations.h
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

#ifndef UML_CLASSIFICATION
#define UML_CLASSIFICATION

namespace UML
{
namespace Classification
{

///
/// @enum ParameterDirectionKind
///
/// @description
/// ParameterDirectionKind is an Enumeration that defines literals used to specify direction of parameters.
///
enum ParameterDirectionKind
{
	IN,
		///
		/// @enum ParameterDirectionKind
		/// @const in
		///
		/// @description
		/// Indicates that Parameter values are passed in by the caller. 
		///
	INOUT,
		///
		/// @enum ParameterDirectionKind
		/// @const inout
		///
		/// @description
		/// Indicates that Parameter values are passed in by the caller and (possibly different) values passed out to the caller.
		///
	OUT,
		///
		/// @enum ParameterDirectionKind
		/// @const out
		///
		/// @description
		/// Indicates that Parameter values are passed out to the caller.
		///
	RETURN
		///
		/// @enum ParameterDirectionKind
		/// @const return
		///
		/// @description
		/// Indicates that Parameter values are passed as return values back to the caller.
		///
};

///
/// @enum CallConcurrencyKind
///
/// @description
/// CallConcurrencyKind is an Enumeration used to specify the semantics of concurrent calls to a BehavioralFeature.
///
enum CallConcurrencyKind
{
	SEQUENTIAL,
		///
		/// @enum CallConcurrencyKind
		/// @const sequential
		///
		/// @description
		/// No concurrency management mechanism is associated with the BehavioralFeature and, therefore, concurrency conflicts may occur. Instances that invoke a BehavioralFeature need to coordinate so that only one invocation to a target on any BehavioralFeature occurs at once.
		///
	GUARDED,
		///
		/// @enum CallConcurrencyKind
		/// @const guarded
		///
		/// @description
		/// Multiple invocations of a BehavioralFeature that overlap in time may occur to one instance, but only one is allowed to commence. The others are blocked until the performance of the currently executing BehavioralFeature is complete. It is the responsibility of the system designer to ensure that deadlocks do not occur due to simultaneous blocking.
		///
	CONCURRENT
		///
		/// @enum CallConcurrencyKind
		/// @const concurrent
		///
		/// @description
		/// Multiple invocations of a BehavioralFeature that overlap in time may occur to one instance and all of them may proceed concurrently.
		///
};

///
/// @enum AggregationKind
///
/// @description
/// AggregationKind is an Enumeration for specifying the kind of aggregation of a Property.
///
enum AggregationKind
{
	NONE,
		///
		/// @enum AggregationKind
		/// @const none
		///
		/// @description
		/// Indicates that the Property has no aggregation.
		///
	SHARED,
		///
		/// @enum AggregationKind
		/// @const shared
		///
		/// @description
		/// Indicates that the Property has shared aggregation.
		///
	COMPOSITE
		///
		/// @enum AggregationKind
		/// @const composite
		///
		/// @description
		/// Indicates that the Property is aggregated compositely, i.e., the composite object has responsibility for the existence and storage of the composed objects (parts).
		///
};

///
/// @enum ParameterEffectKind
///
/// @description
/// ParameterEffectKind is an Enumeration that indicates the effect of a Behavior on values passed in or out of its parameters.
///
enum ParameterEffectKind
{
	CREATE,
		///
		/// @enum ParameterEffectKind
		/// @const create
		///
		/// @description
		/// Indicates that the behavior creates values.
		///
	READ,
		///
		/// @enum ParameterEffectKind
		/// @const read
		///
		/// @description
		/// Indicates objects that are values of the parameter have values of their properties, or links in which they participate, or their classifiers retrieved during executions of the behavior.
		///
	UPDATE,
		///
		/// @enum ParameterEffectKind
		/// @const update
		///
		/// @description
		/// Indicates objects that are values of the parameter have values of their properties, or links in which they participate, or their classification changed during executions of the behavior.
		///
	DELETE
		///
		/// @enum ParameterEffectKind
		/// @const delete
		///
		/// @description
		/// Indicates objects that are values of the parameter do not exist after executions of the behavior are finished.
		///
};

} // Classification
} // UML

#endif // UML_CLASSIFICATION
