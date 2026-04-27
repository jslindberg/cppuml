///
/// @header UML::Classification::Operation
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
/// @class Operation
///
/// @description
///
/// An Operation is a BehavioralFeature of a Classifier that specifies the name, type, parameters, and constraints for invoking an associated Behavior. An Operation may invoke both the execution of method behaviors as well as other behavioral responses. Operation specializes TemplateableElement in order to support specification of template operations and bound operations. Operation specializes ParameterableElement to specify that an operation can be exposed as a formal template parameter, and provided as an actual parameter in a binding of a template.
///
/// Rule:  at_most_one_return
/// Description:
///	An Operation can have at most one return parameter; i.e., an owned parameter with the direction set to 'return.'
/// Body:
///	self.ownedParameter->select(direction = ParameterDirectionKind::return)->size() <= 1
///
/// Rule:  only_body_for_query
/// Description:
///	A bodyCondition can only be specified for a query Operation.
/// Body:
///	bodyCondition <> null implies isQuery
///

#ifndef UML_CLASSIFICATION_OPERATION
#define UML_CLASSIFICATION_OPERATION

#include <TemplateableElement.h>
#include <ParameterableElement.h>
#include <BehavioralFeature.h>
#include <ClassificationEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace CommonStructure
	{
		class Constraint;
		class Type;
	}
	namespace StructuredClassifiers
	{
		class Class;
	}
	namespace SimpleClassifiers
	{
		class DataType;
		class Interface;
	}
	namespace Classification
	{
		class Parameter;
		class Operation;
		class OperationTemplateParameter;
		class RedefinableElement;
	}
}

namespace UML
{
namespace Classification
{

class Operation :
  public virtual UML::CommonStructure::TemplateableElement,
  public virtual UML::CommonStructure::ParameterableElement,
  public virtual BehavioralFeature
{
protected:
	mutable std::shared_ptr<UML::CommonStructure::Constraint>	_bodyCondition;
	///
	/// @var bodyCondition
	/// @description
	/// Attribute bodyCondition has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedRule
	///
	/// An optional Constraint on the result values of an invocation of this Operation.
	///

	mutable std::shared_ptr<UML::StructuredClassifiers::Class>	_classKW;
	///
	/// @var class
	/// @description
	/// Attribute class has the following properties:
	///   Subsets attribute UML::Classification::Feature::featuringClassifier
	///   Subsets attribute UML::CommonStructure::NamedElement::namespace
	///   Subsets attribute UML::Classification::RedefinableElement::redefinitionContext
	///
	/// The Class that owns this operation, if any.
	///

	mutable std::shared_ptr<UML::SimpleClassifiers::DataType>	_datatype;
	///
	/// @var datatype
	/// @description
	/// Attribute datatype has the following properties:
	///   Subsets attribute UML::Classification::Feature::featuringClassifier
	///   Subsets attribute UML::CommonStructure::NamedElement::namespace
	///   Subsets attribute UML::Classification::RedefinableElement::redefinitionContext
	///
	/// The DataType that owns this Operation, if any.
	///

	mutable std::shared_ptr<UML::SimpleClassifiers::Interface>	_interface;
	///
	/// @var interface
	/// @description
	/// Attribute interface has the following properties:
	///   Subsets attribute UML::Classification::Feature::featuringClassifier
	///   Subsets attribute UML::CommonStructure::NamedElement::namespace
	///   Subsets attribute UML::Classification::RedefinableElement::redefinitionContext
	///
	/// The Interface that owns this Operation, if any.
	///

	bool	_isOrdered;
	///
	/// @var isOrdered
	/// @description
	/// Attribute isOrdered has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///
	/// Specifies whether the return parameter is ordered or not, if present.  This information is derived from the return result for this Operation.
	///

	bool	_isQuery;
	///
	/// @var isQuery
	/// @description
	/// Attribute isQuery has no special properties.
	///
	/// Specifies whether an execution of the BehavioralFeature leaves the state of the system unchanged (isQuery=true) or whether side effects may occur (isQuery=false).
	///

	bool	_isUnique;
	///
	/// @var isUnique
	/// @description
	/// Attribute isUnique has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///
	/// Specifies whether the return parameter is unique or not, if present. This information is derived from the return result for this Operation.
	///

	long	_lower;
	///
	/// @var lower
	/// @description
	/// Attribute lower has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///
	/// Specifies the lower multiplicity of the return parameter, if present. This information is derived from the return result for this Operation.
	///

	mutable std::vector<std::shared_ptr<UML::Classification::Parameter>>	_ownedParameterRedefined;
	///
	/// @var ownedParameter
	/// @description
	/// Attribute ownedParameter has the following properties:
	///   Redefines attribute UML::Classification::BehavioralFeature::_ownedParameter
	///   Ordered
	///
	/// The parameters owned by this Operation.
	///

	mutable std::vector<std::shared_ptr<UML::CommonStructure::Constraint>>	_postcondition;
	///
	/// @var postcondition
	/// @description
	/// Attribute postcondition has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedRule
	///
	/// An optional set of Constraints specifying the state of the system when the Operation is completed.
	///

	mutable std::vector<std::shared_ptr<UML::CommonStructure::Constraint>>	_precondition;
	///
	/// @var precondition
	/// @description
	/// Attribute precondition has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedRule
	///
	/// An optional set of Constraints on the state of the system when the Operation is invoked.
	///

	mutable std::vector<std::shared_ptr<UML::CommonStructure::Type>>	_raisedExceptionRedefined;
	///
	/// @var raisedException
	/// @description
	/// Attribute raisedException has the following properties:
	///   Redefines attribute UML::Classification::BehavioralFeature::_raisedException
	///
	/// The Types representing exceptions that may be raised during an invocation of this operation.
	///

	mutable std::vector<std::shared_ptr<UML::Classification::Operation>>	_redefinedOperation;
	///
	/// @var redefinedOperation
	/// @description
	/// Attribute redefinedOperation has the following properties:
	///   Subsets attribute UML::Classification::RedefinableElement::redefinedElement
	///
	/// The Operations that are redefined by this Operation.
	///

	mutable std::shared_ptr<UML::Classification::OperationTemplateParameter>	_templateParameter;
	///
	/// @var templateParameter
	/// @description
	/// Attribute templateParameter has the following properties:
	///   Redefines attribute UML::CommonStructure::ParameterableElement::_templateParameter
	///
	/// The OperationTemplateParameter that exposes this element as a formal parameter.
	///

	mutable std::shared_ptr<UML::CommonStructure::Type>	_type;
	///
	/// @var type
	/// @description
	/// Attribute type has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///
	/// The return type of the operation, if present. This information is derived from the return result for this Operation.
	///

	unsigned long	_upper;
	///
	/// @var upper
	/// @description
	/// Attribute upper has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///
	/// The upper multiplicity of the return parameter, if present. This information is derived from the return result for this Operation.
	///

public:
	Operation(void);
	///
	/// @var bodyCondition
	/// @description
	/// Attribute bodyCondition has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedRule
	///
	/// An optional Constraint on the result values of an invocation of this Operation.
	///
	virtual std::shared_ptr<UML::CommonStructure::Constraint> 	getBodyCondition(void) const;

	virtual void	setBodyCondition(std::shared_ptr<UML::CommonStructure::Constraint> newBodyCondition);
	virtual void	clearBodyCondition(void);

	///
	/// @var class
	/// @description
	/// Attribute class has the following properties:
	///   Subsets attribute UML::Classification::Feature::featuringClassifier
	///   Subsets attribute UML::CommonStructure::NamedElement::namespace
	///   Subsets attribute UML::Classification::RedefinableElement::redefinitionContext
	///
	/// The Class that owns this operation, if any.
	///
	virtual std::shared_ptr<UML::StructuredClassifiers::Class> 	getClassKW(void) const;

	virtual void	setClassKW(std::shared_ptr<UML::StructuredClassifiers::Class> newClassKW);
	virtual void	clearClassKW(void);

	///
	/// @var datatype
	/// @description
	/// Attribute datatype has the following properties:
	///   Subsets attribute UML::Classification::Feature::featuringClassifier
	///   Subsets attribute UML::CommonStructure::NamedElement::namespace
	///   Subsets attribute UML::Classification::RedefinableElement::redefinitionContext
	///
	/// The DataType that owns this Operation, if any.
	///
	virtual std::shared_ptr<UML::SimpleClassifiers::DataType> 	getDatatype(void) const;

	virtual void	setDatatype(std::shared_ptr<UML::SimpleClassifiers::DataType> newDatatype);
	virtual void	clearDatatype(void);

	///
	/// @var interface
	/// @description
	/// Attribute interface has the following properties:
	///   Subsets attribute UML::Classification::Feature::featuringClassifier
	///   Subsets attribute UML::CommonStructure::NamedElement::namespace
	///   Subsets attribute UML::Classification::RedefinableElement::redefinitionContext
	///
	/// The Interface that owns this Operation, if any.
	///
	virtual std::shared_ptr<UML::SimpleClassifiers::Interface> 	getInterface(void) const;

	virtual void	setInterface(std::shared_ptr<UML::SimpleClassifiers::Interface> newInterface);
	virtual void	clearInterface(void);

	///
	/// @var isOrdered
	/// @description
	/// Attribute isOrdered has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///
	/// Specifies whether the return parameter is ordered or not, if present.  This information is derived from the return result for this Operation.
	///
	virtual bool 	getIsOrdered(void) const;

protected:
	virtual void	setIsOrdered(bool newIsOrdered);
	virtual void	clearIsOrdered(void);
public:
	///
	/// @var isQuery
	/// @description
	/// Attribute isQuery has no special properties.
	///
	/// Specifies whether an execution of the BehavioralFeature leaves the state of the system unchanged (isQuery=true) or whether side effects may occur (isQuery=false).
	///
	virtual bool 	getIsQuery(void) const;

	virtual void	setIsQuery(bool newIsQuery);
	virtual void	clearIsQuery(void);

	///
	/// @var isUnique
	/// @description
	/// Attribute isUnique has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///
	/// Specifies whether the return parameter is unique or not, if present. This information is derived from the return result for this Operation.
	///
	virtual bool 	getIsUnique(void) const;

protected:
	virtual void	setIsUnique(bool newIsUnique);
	virtual void	clearIsUnique(void);
public:
	///
	/// @var lower
	/// @description
	/// Attribute lower has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///
	/// Specifies the lower multiplicity of the return parameter, if present. This information is derived from the return result for this Operation.
	///
	virtual long 	getLower(void) const;

protected:
	virtual void	setLower(long newLower);
	virtual void	clearLower(void);
public:
	///
	/// @var ownedParameter
	/// @description
	/// Attribute ownedParameter has the following properties:
	///   Redefines attribute UML::Classification::BehavioralFeature::_ownedParameter
	///   Ordered
	///
	/// The parameters owned by this Operation.
	///
	virtual const std::vector<std::shared_ptr<UML::Classification::Parameter>> & 	getOwnedParameterRedefined(void) const;

	virtual void	addOwnedParameterRedefined(std::shared_ptr<UML::Classification::Parameter> newOwnedParameter);
	virtual void	removeOwnedParameterRedefined(std::shared_ptr<UML::Classification::Parameter> oldOwnedParameter);
	virtual void	clearOwnedParameterRedefined(void);

	///
	/// @var postcondition
	/// @description
	/// Attribute postcondition has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedRule
	///
	/// An optional set of Constraints specifying the state of the system when the Operation is completed.
	///
	virtual const std::vector<std::shared_ptr<UML::CommonStructure::Constraint>> & 	getPostcondition(void) const;

	virtual void	addPostcondition(std::shared_ptr<UML::CommonStructure::Constraint> newPostcondition);
	virtual void	removePostcondition(std::shared_ptr<UML::CommonStructure::Constraint> oldPostcondition);
	virtual void	clearPostcondition(void);

	///
	/// @var precondition
	/// @description
	/// Attribute precondition has the following properties:
	///   Subsets attribute UML::CommonStructure::Namespace::ownedRule
	///
	/// An optional set of Constraints on the state of the system when the Operation is invoked.
	///
	virtual const std::vector<std::shared_ptr<UML::CommonStructure::Constraint>> & 	getPrecondition(void) const;

	virtual void	addPrecondition(std::shared_ptr<UML::CommonStructure::Constraint> newPrecondition);
	virtual void	removePrecondition(std::shared_ptr<UML::CommonStructure::Constraint> oldPrecondition);
	virtual void	clearPrecondition(void);

	///
	/// @var raisedException
	/// @description
	/// Attribute raisedException has the following properties:
	///   Redefines attribute UML::Classification::BehavioralFeature::_raisedException
	///
	/// The Types representing exceptions that may be raised during an invocation of this operation.
	///
	virtual const std::vector<std::shared_ptr<UML::CommonStructure::Type>> & 	getRaisedExceptionRedefined(void) const;

	virtual void	addRaisedExceptionRedefined(std::shared_ptr<UML::CommonStructure::Type> newRaisedException);
	virtual void	removeRaisedExceptionRedefined(std::shared_ptr<UML::CommonStructure::Type> oldRaisedException);
	virtual void	clearRaisedExceptionRedefined(void);

	///
	/// @var redefinedOperation
	/// @description
	/// Attribute redefinedOperation has the following properties:
	///   Subsets attribute UML::Classification::RedefinableElement::redefinedElement
	///
	/// The Operations that are redefined by this Operation.
	///
	virtual const std::vector<std::shared_ptr<UML::Classification::Operation>> & 	getRedefinedOperation(void) const;

	virtual void	addRedefinedOperation(std::shared_ptr<UML::Classification::Operation> newRedefinedOperation);
	virtual void	removeRedefinedOperation(std::shared_ptr<UML::Classification::Operation> oldRedefinedOperation);
	virtual void	clearRedefinedOperation(void);

	///
	/// @var templateParameter
	/// @description
	/// Attribute templateParameter has the following properties:
	///   Redefines attribute UML::CommonStructure::ParameterableElement::_templateParameter
	///
	/// The OperationTemplateParameter that exposes this element as a formal parameter.
	///
	virtual std::shared_ptr<UML::Classification::OperationTemplateParameter> 	getTemplateParameterRedefined(void) const;

	virtual void	setTemplateParameterRedefined(std::shared_ptr<UML::Classification::OperationTemplateParameter> newTemplateParameter);
	virtual void	clearTemplateParameterRedefined(void);

	///
	/// @var type
	/// @description
	/// Attribute type has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///
	/// The return type of the operation, if present. This information is derived from the return result for this Operation.
	///
	virtual std::shared_ptr<UML::CommonStructure::Type> 	getType(void) const;

protected:
	virtual void	setType(std::shared_ptr<UML::CommonStructure::Type> newType);
	virtual void	clearType(void);
public:
	///
	/// @var upper
	/// @description
	/// Attribute upper has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///
	/// The upper multiplicity of the return parameter, if present. This information is derived from the return result for this Operation.
	///
	virtual unsigned long 	getUpper(void) const;

protected:
	virtual void	setUpper(unsigned long newUpper);
	virtual void	clearUpper(void);
public:

	///
	/// @method isConsistentWith
	/// @return bool
	/// @param redefiningElement : const std::shared_ptr<UML::Classification::RedefinableElement> &
	/// @description
	///
	/// The query isConsistentWith() specifies, for any two Operations in a context in which redefinition is possible, whether redefinition would be consistent. A redefining operation is consistent with a redefined operation if
	///  it has the same number of owned parameters, and for each parameter the following holds:
	///  
	///  - Direction, ordering and uniqueness are the same.
	///  - The corresponding types are covariant, contravariant or invariant.
	///  - The multiplicities are compatible, depending on the parameter direction.
	///
	virtual bool	isConsistentWith(const std::shared_ptr<UML::Classification::RedefinableElement> & redefiningElement);

	///
	/// @method isOrdered
	/// @return bool
	/// @description
	///
	/// If this operation has a return parameter, isOrdered equals the value of isOrdered for that parameter. Otherwise isOrdered is false.
	///
	virtual bool	isOrdered(void);

	///
	/// @method isUnique
	/// @return bool
	/// @description
	///
	/// If this operation has a return parameter, isUnique equals the value of isUnique for that parameter. Otherwise isUnique is true.
	///
	virtual bool	isUnique(void);

	///
	/// @method lower
	/// @return long
	/// @description
	///
	/// If this operation has a return parameter, lower equals the value of lower for that parameter. Otherwise lower has no value.
	///
	virtual long	lower(void);

	///
	/// @method returnResult
	/// @return std::vector<std::shared_ptr<UML::Classification::Parameter>>
	/// @description
	///
	/// The query returnResult() returns the set containing the return parameter of the Operation if one exists, otherwise, it returns an empty set
	///
	virtual std::vector<std::shared_ptr<UML::Classification::Parameter>>	returnResult(void);

	///
	/// @method type
	/// @return std::shared_ptr<UML::CommonStructure::Type>
	/// @description
	///
	/// If this operation has a return parameter, type equals the value of type for that parameter. Otherwise type has no value.
	///
	virtual std::shared_ptr<UML::CommonStructure::Type>	type(void);

	///
	/// @method upper
	/// @return unsigned long
	/// @description
	///
	/// If this operation has a return parameter, upper equals the value of upper for that parameter. Otherwise upper has no value.
	///
	virtual unsigned long	upper(void);
};

} // Classification
} // UML

#endif // UML_CLASSIFICATION_OPERATION
