///
/// @header UML::Classification::OperationTemplateParameter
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
/// @class OperationTemplateParameter
///
/// @description
///
/// An OperationTemplateParameter exposes an Operation as a formal parameter for a template.
///
/// Rule:  match_default_signature
/// Body:
///	default->notEmpty() implies (default.oclIsKindOf(Operation) and (let defaultOp : Operation = default.oclAsType(Operation) in 
///	    defaultOp.ownedParameter->size() = parameteredElement.ownedParameter->size() and
///	    Sequence{1.. defaultOp.ownedParameter->size()}->forAll( ix | 
///	        let p1: Parameter = defaultOp.ownedParameter->at(ix), p2 : Parameter = parameteredElement.ownedParameter->at(ix) in
///	          p1.type = p2.type and p1.upper = p2.upper and p1.lower = p2.lower and p1.direction = p2.direction and p1.isOrdered = p2.isOrdered and p1.isUnique = p2.isUnique)))
///

#ifndef UML_CLASSIFICATION_OPERATIONTEMPLATEPARAMETER
#define UML_CLASSIFICATION_OPERATIONTEMPLATEPARAMETER

#include <TemplateParameter.h>
#include <ClassificationEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace Classification
	{
		class Operation;
	}
}

namespace UML
{
namespace Classification
{

class OperationTemplateParameter :
  public virtual UML::CommonStructure::TemplateParameter
{
protected:
	mutable std::shared_ptr<UML::Classification::Operation>	_parameteredElement;
	///
	/// @var parameteredElement
	/// @description
	/// Attribute parameteredElement has the following properties:
	///   Redefines attribute UML::CommonStructure::TemplateParameter::_parameteredElement
	///
	/// The Operation exposed by this OperationTemplateParameter.
	///

public:
	OperationTemplateParameter(void);
	///
	/// @var parameteredElement
	/// @description
	/// Attribute parameteredElement has the following properties:
	///   Redefines attribute UML::CommonStructure::TemplateParameter::_parameteredElement
	///
	/// The Operation exposed by this OperationTemplateParameter.
	///
	virtual std::shared_ptr<UML::Classification::Operation> 	getParameteredElementRedefined(void) const;

	virtual void	setParameteredElementRedefined(std::shared_ptr<UML::Classification::Operation> newParameteredElement);
	virtual void	clearParameteredElementRedefined(void);

};

} // Classification
} // UML

#endif // UML_CLASSIFICATION_OPERATIONTEMPLATEPARAMETER
