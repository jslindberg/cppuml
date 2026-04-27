///
/// @header UML::CommonBehavior::FunctionBehavior
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// cppuml is free software: you can redistribute it and/or modify it under the
/// terms of the GNU Lesser General Public License as published by the Free
/// Software Foundation, either version 3 of the License, or (at your option)
/// any later version.
///
/// cppuml is distributed in the hope that it will be useful, but WITHOUT ANY
/// WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR
/// A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more
/// details.
///
/// You should have received a copy of the GNU Lesser General Public License
/// along with cppuml. If not, see <https://www.gnu.org/licenses/>.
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
