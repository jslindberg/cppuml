///
/// @header UML::CommonBehavior::FunctionBehavior
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class FunctionBehavior
///
/// @description
///
/// A FunctionBehavior is an OpaqueBehavior that does not access or modify any objects or other external data.
///
/// Rule:  one_output_parameter
/// Description:
///	A FunctionBehavior has at least one output Parameter.
/// Body:
///	self.ownedParameter->
///	  select(p | p.direction = ParameterDirectionKind::out or p.direction= ParameterDirectionKind::inout or p.direction= ParameterDirectionKind::return)->size() >= 1
///
/// Rule:  types_of_parameters
/// Description:
///	The types of the ownedParameters are all DataTypes, which may not nest anything but other DataTypes.
/// Body:
///	ownedParameter->forAll(p | p.type <> null and
///	  p.type.oclIsTypeOf(DataType) and hasAllDataTypeAttributes(p.type.oclAsType(DataType)))
///

#include <FunctionBehavior.h>

#include <DataType.h>

UML::CommonBehavior::FunctionBehavior::FunctionBehavior(void)
{
}

bool UML::CommonBehavior::FunctionBehavior::hasAllDataTypeAttributes(const std::shared_ptr<UML::SimpleClassifiers::DataType> & d)
{
	//
	// Behavior:
	//	result = (d.ownedAttribute->forAll(a |
	//	      a.type.oclIsKindOf(DataType) and
	//	        hasAllDataTypeAttributes(a.type.oclAsType(DataType))))
	//
	return 0;
}
