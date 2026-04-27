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

#ifndef UML_VALUES_VALUESPECIFICATION
#define UML_VALUES_VALUESPECIFICATION

#include <TypedElement.h>
#include <PackageableElement.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace CommonStructure
	{
		class ParameterableElement;
	}
}

namespace UML
{
namespace Values
{

class ValueSpecification :
  public virtual UML::CommonStructure::TypedElement,
  public virtual UML::CommonStructure::PackageableElement
{
protected:
public:
	ValueSpecification(void);

	///
	/// @method booleanValue
	/// @return bool
	/// @description
	///
	/// The query booleanValue() gives a single Boolean value when one can be computed.
	///
	virtual bool	booleanValue(void);

	///
	/// @method integerValue
	/// @return long
	/// @description
	///
	/// The query integerValue() gives a single Integer value when one can be computed.
	///
	virtual long	integerValue(void);

	///
	/// @method isCompatibleWith
	/// @return bool
	/// @param p : const std::shared_ptr<UML::CommonStructure::ParameterableElement> &
	/// @description
	///
	/// The query isCompatibleWith() determines if this ValueSpecification is compatible with the specified ParameterableElement. This ValueSpecification is compatible with ParameterableElement p if the kind of this ValueSpecification is the same as or a subtype of the kind of p. Further, if p is a TypedElement, then the type of this ValueSpecification must be conformant with the type of p.
	///
	virtual bool	isCompatibleWith(const std::shared_ptr<UML::CommonStructure::ParameterableElement> & p);

	///
	/// @method isComputable
	/// @return bool
	/// @description
	///
	/// The query isComputable() determines whether a value specification can be computed in a model. This operation cannot be fully defined in OCL. A conforming implementation is expected to deliver true for this operation for all ValueSpecifications that it can compute, and to compute all of those for which the operation is true. A conforming implementation is expected to be able to compute at least the value of all LiteralSpecifications.
	///
	virtual bool	isComputable(void);

	///
	/// @method isNull
	/// @return bool
	/// @description
	///
	/// The query isNull() returns true when it can be computed that the value is null.
	///
	virtual bool	isNull(void);

	///
	/// @method realValue
	/// @return double
	/// @description
	///
	/// The query realValue() gives a single Real value when one can be computed.
	///
	virtual double	realValue(void);

	///
	/// @method stringValue
	/// @return std::string
	/// @description
	///
	/// The query stringValue() gives a single String value when one can be computed.
	///
	virtual std::string	stringValue(void);

	///
	/// @method unlimitedValue
	/// @return unsigned long
	/// @description
	///
	/// The query unlimitedValue() gives a single UnlimitedNatural value when one can be computed.
	///
	virtual unsigned long	unlimitedValue(void);
};

} // Values
} // UML

#endif // UML_VALUES_VALUESPECIFICATION
