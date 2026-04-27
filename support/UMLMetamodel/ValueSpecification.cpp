///
/// @header UML::Values::ValueSpecification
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
/// @class ValueSpecification
///
/// @description
///
/// A ValueSpecification is the specification of a (possibly empty) set of values. A ValueSpecification is a ParameterableElement that may be exposed as a formal TemplateParameter and provided as the actual parameter in the binding of a template.
///

#include <ValueSpecification.h>

#include <ParameterableElement.h>

UML::Values::ValueSpecification::ValueSpecification(void)
{
}

bool UML::Values::ValueSpecification::booleanValue(void)
{
	//
	// Behavior:
	//	result = (null)
	//
	return 0;
}

long UML::Values::ValueSpecification::integerValue(void)
{
	//
	// Behavior:
	//	result = (null)
	//
	return 0;
}

bool UML::Values::ValueSpecification::isCompatibleWith(const std::shared_ptr<UML::CommonStructure::ParameterableElement> & p)
{
	//
	// Behavior:
	//	result = (self.oclIsKindOf(p.oclType()) and (p.oclIsKindOf(TypedElement) implies 
	//	  self.type.conformsTo(p.oclAsType(TypedElement).type)))
	//
	return 0;
}

bool UML::Values::ValueSpecification::isComputable(void)
{
	//
	// Behavior:
	//	result = (false)
	//
	return 0;
}

bool UML::Values::ValueSpecification::isNull(void)
{
	//
	// Behavior:
	//	result = (false)
	//
	return 0;
}

double UML::Values::ValueSpecification::realValue(void)
{
	//
	// Behavior:
	//	result = (null)
	//
	return 0;
}

std::string UML::Values::ValueSpecification::stringValue(void)
{
	//
	// Behavior:
	//	result = (null)
	//
	return std::string();
}

unsigned long UML::Values::ValueSpecification::unlimitedValue(void)
{
	//
	// Behavior:
	//	result = (null)
	//
	return 0;
}
