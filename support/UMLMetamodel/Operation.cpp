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

#include <Operation.h>

#include <Constraint.h>
#include <Type.h>
#include <Class.h>
#include <DataType.h>
#include <Interface.h>
#include <Parameter.h>
#include <Operation.h>
#include <OperationTemplateParameter.h>
#include <RedefinableElement.h>

UML::Classification::Operation::Operation(void) :
  _isQuery(false)
{
}

std::shared_ptr<UML::CommonStructure::Constraint> UML::Classification::Operation::getBodyCondition(void) const
{
	return _bodyCondition;
}

void UML::Classification::Operation::setBodyCondition(std::shared_ptr<UML::CommonStructure::Constraint> newBodyCondition)
{
	_bodyCondition	= newBodyCondition;

	addOwnedRule(newBodyCondition);
}

void UML::Classification::Operation::clearBodyCondition(void)
{
	removeOwnedRule(_bodyCondition);

	_bodyCondition.reset();
}

std::shared_ptr<UML::StructuredClassifiers::Class> UML::Classification::Operation::getClassKW(void) const
{
	return _classKW;
}

void UML::Classification::Operation::setClassKW(std::shared_ptr<UML::StructuredClassifiers::Class> newClassKW)
{
	_classKW	= newClassKW;

	setFeaturingClassifier(newClassKW);
	setNamespaceKW(newClassKW);
	addRedefinitionContext(newClassKW);
}

void UML::Classification::Operation::clearClassKW(void)
{
	clearFeaturingClassifier();
	clearNamespaceKW();
	removeRedefinitionContext(_classKW);

	_classKW.reset();
}

std::shared_ptr<UML::SimpleClassifiers::DataType> UML::Classification::Operation::getDatatype(void) const
{
	return _datatype;
}

void UML::Classification::Operation::setDatatype(std::shared_ptr<UML::SimpleClassifiers::DataType> newDatatype)
{
	_datatype	= newDatatype;

	setFeaturingClassifier(newDatatype);
	setNamespaceKW(newDatatype);
	addRedefinitionContext(newDatatype);
}

void UML::Classification::Operation::clearDatatype(void)
{
	clearFeaturingClassifier();
	clearNamespaceKW();
	removeRedefinitionContext(_datatype);

	_datatype.reset();
}

std::shared_ptr<UML::SimpleClassifiers::Interface> UML::Classification::Operation::getInterface(void) const
{
	return _interface;
}

void UML::Classification::Operation::setInterface(std::shared_ptr<UML::SimpleClassifiers::Interface> newInterface)
{
	_interface	= newInterface;

	setFeaturingClassifier(newInterface);
	setNamespaceKW(newInterface);
	addRedefinitionContext(newInterface);
}

void UML::Classification::Operation::clearInterface(void)
{
	clearFeaturingClassifier();
	clearNamespaceKW();
	removeRedefinitionContext(_interface);

	_interface.reset();
}

bool UML::Classification::Operation::getIsOrdered(void) const
{
	return _isOrdered;
}

void UML::Classification::Operation::setIsOrdered(bool newIsOrdered)
{
	_isOrdered	= newIsOrdered;
}

void UML::Classification::Operation::clearIsOrdered(void)
{
	_isOrdered	= false;
}

bool UML::Classification::Operation::getIsQuery(void) const
{
	return _isQuery;
}

void UML::Classification::Operation::setIsQuery(bool newIsQuery)
{
	_isQuery	= newIsQuery;
}

void UML::Classification::Operation::clearIsQuery(void)
{
	_isQuery	= false;
}

bool UML::Classification::Operation::getIsUnique(void) const
{
	return _isUnique;
}

void UML::Classification::Operation::setIsUnique(bool newIsUnique)
{
	_isUnique	= newIsUnique;
}

void UML::Classification::Operation::clearIsUnique(void)
{
	_isUnique	= false;
}

long UML::Classification::Operation::getLower(void) const
{
	return _lower;
}

void UML::Classification::Operation::setLower(long newLower)
{
	_lower	= newLower;
}

void UML::Classification::Operation::clearLower(void)
{
	_lower	= 0;
}

const std::vector<std::shared_ptr<UML::Classification::Parameter>> & UML::Classification::Operation::getOwnedParameterRedefined(void) const
{
	std::vector<std::shared_ptr<UML::Classification::Parameter>>::size_type maxI(getOwnedParameter().size());
	_ownedParameterRedefined.resize(maxI);
	auto & tempAntecedent(getOwnedParameter());

	for (std::vector<std::shared_ptr<UML::Classification::Parameter>>::size_type i = 0; i < maxI; i++)
		if (auto t = std::dynamic_pointer_cast<UML::Classification::Parameter>(tempAntecedent[i]))
			_ownedParameterRedefined[i] = t;

	return _ownedParameterRedefined;
}

void UML::Classification::Operation::addOwnedParameterRedefined(std::shared_ptr<UML::Classification::Parameter> newOwnedParameter)
{
	UML::Classification::BehavioralFeature::addOwnedParameter(newOwnedParameter);
}

void UML::Classification::Operation::removeOwnedParameterRedefined(std::shared_ptr<UML::Classification::Parameter> oldOwnedParameter)
{
	UML::Classification::BehavioralFeature::removeOwnedParameter(oldOwnedParameter);
}

void UML::Classification::Operation::clearOwnedParameterRedefined(void)
{
	UML::Classification::BehavioralFeature::clearOwnedParameter();
}

const std::vector<std::shared_ptr<UML::CommonStructure::Constraint>> & UML::Classification::Operation::getPostcondition(void) const
{
	return _postcondition;
}

void UML::Classification::Operation::addPostcondition(std::shared_ptr<UML::CommonStructure::Constraint> newPostcondition)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::Constraint>>::iterator i = _postcondition.begin();
	  i != _postcondition.end();
	  i++)
		if (*i == newPostcondition)
			return;

	_postcondition.push_back(newPostcondition);

	addOwnedRule(newPostcondition);
}

void UML::Classification::Operation::removePostcondition(std::shared_ptr<UML::CommonStructure::Constraint> oldPostcondition)
{
	removeOwnedRule(oldPostcondition);

	for (std::vector<std::shared_ptr<UML::CommonStructure::Constraint>>::iterator i = _postcondition.begin();
	  i != _postcondition.end();
	  i++)
		if (*i == oldPostcondition)
		{
			_postcondition.erase(i);
			return;
		}
}

void UML::Classification::Operation::clearPostcondition(void)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::Constraint>>::iterator i = _postcondition.begin();
	  i != _postcondition.end();
	  i++)
	{
		removeOwnedRule(*i);
	}

	_postcondition.clear();
}

const std::vector<std::shared_ptr<UML::CommonStructure::Constraint>> & UML::Classification::Operation::getPrecondition(void) const
{
	return _precondition;
}

void UML::Classification::Operation::addPrecondition(std::shared_ptr<UML::CommonStructure::Constraint> newPrecondition)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::Constraint>>::iterator i = _precondition.begin();
	  i != _precondition.end();
	  i++)
		if (*i == newPrecondition)
			return;

	_precondition.push_back(newPrecondition);

	addOwnedRule(newPrecondition);
}

void UML::Classification::Operation::removePrecondition(std::shared_ptr<UML::CommonStructure::Constraint> oldPrecondition)
{
	removeOwnedRule(oldPrecondition);

	for (std::vector<std::shared_ptr<UML::CommonStructure::Constraint>>::iterator i = _precondition.begin();
	  i != _precondition.end();
	  i++)
		if (*i == oldPrecondition)
		{
			_precondition.erase(i);
			return;
		}
}

void UML::Classification::Operation::clearPrecondition(void)
{
	for (std::vector<std::shared_ptr<UML::CommonStructure::Constraint>>::iterator i = _precondition.begin();
	  i != _precondition.end();
	  i++)
	{
		removeOwnedRule(*i);
	}

	_precondition.clear();
}

const std::vector<std::shared_ptr<UML::CommonStructure::Type>> & UML::Classification::Operation::getRaisedExceptionRedefined(void) const
{
	std::vector<std::shared_ptr<UML::CommonStructure::Type>>::size_type maxI(getRaisedException().size());
	_raisedExceptionRedefined.resize(maxI);
	auto & tempAntecedent(getRaisedException());

	for (std::vector<std::shared_ptr<UML::CommonStructure::Type>>::size_type i = 0; i < maxI; i++)
		if (auto t = std::dynamic_pointer_cast<UML::CommonStructure::Type>(tempAntecedent[i]))
			_raisedExceptionRedefined[i] = t;

	return _raisedExceptionRedefined;
}

void UML::Classification::Operation::addRaisedExceptionRedefined(std::shared_ptr<UML::CommonStructure::Type> newRaisedException)
{
	UML::Classification::BehavioralFeature::addRaisedException(newRaisedException);
}

void UML::Classification::Operation::removeRaisedExceptionRedefined(std::shared_ptr<UML::CommonStructure::Type> oldRaisedException)
{
	UML::Classification::BehavioralFeature::removeRaisedException(oldRaisedException);
}

void UML::Classification::Operation::clearRaisedExceptionRedefined(void)
{
	UML::Classification::BehavioralFeature::clearRaisedException();
}

const std::vector<std::shared_ptr<UML::Classification::Operation>> & UML::Classification::Operation::getRedefinedOperation(void) const
{
	return _redefinedOperation;
}

void UML::Classification::Operation::addRedefinedOperation(std::shared_ptr<UML::Classification::Operation> newRedefinedOperation)
{
	for (std::vector<std::shared_ptr<UML::Classification::Operation>>::iterator i = _redefinedOperation.begin();
	  i != _redefinedOperation.end();
	  i++)
		if (*i == newRedefinedOperation)
			return;

	_redefinedOperation.push_back(newRedefinedOperation);

	addRedefinedElement(newRedefinedOperation);
}

void UML::Classification::Operation::removeRedefinedOperation(std::shared_ptr<UML::Classification::Operation> oldRedefinedOperation)
{
	removeRedefinedElement(oldRedefinedOperation);

	for (std::vector<std::shared_ptr<UML::Classification::Operation>>::iterator i = _redefinedOperation.begin();
	  i != _redefinedOperation.end();
	  i++)
		if (*i == oldRedefinedOperation)
		{
			_redefinedOperation.erase(i);
			return;
		}
}

void UML::Classification::Operation::clearRedefinedOperation(void)
{
	for (std::vector<std::shared_ptr<UML::Classification::Operation>>::iterator i = _redefinedOperation.begin();
	  i != _redefinedOperation.end();
	  i++)
	{
		removeRedefinedElement(*i);
	}

	_redefinedOperation.clear();
}

std::shared_ptr<UML::Classification::OperationTemplateParameter> UML::Classification::Operation::getTemplateParameterRedefined(void) const
{
	return std::dynamic_pointer_cast<UML::Classification::OperationTemplateParameter>(getTemplateParameter());
}

void UML::Classification::Operation::setTemplateParameterRedefined(std::shared_ptr<UML::Classification::OperationTemplateParameter> newTemplateParameter)
{
	UML::CommonStructure::ParameterableElement::setTemplateParameter(newTemplateParameter);
}

void UML::Classification::Operation::clearTemplateParameterRedefined(void)
{
	UML::CommonStructure::ParameterableElement::clearTemplateParameter();
}

std::shared_ptr<UML::CommonStructure::Type> UML::Classification::Operation::getType(void) const
{
	return _type;
}

void UML::Classification::Operation::setType(std::shared_ptr<UML::CommonStructure::Type> newType)
{
	_type	= newType;
}

void UML::Classification::Operation::clearType(void)
{
	_type.reset();
}

unsigned long UML::Classification::Operation::getUpper(void) const
{
	return _upper;
}

void UML::Classification::Operation::setUpper(unsigned long newUpper)
{
	_upper	= newUpper;
}

void UML::Classification::Operation::clearUpper(void)
{
	_upper	= 0;
}

bool UML::Classification::Operation::isConsistentWith(const std::shared_ptr<UML::Classification::RedefinableElement> & redefiningElement)
{
	//
	// Precondition:
	//	redefiningElement.isRedefinitionContextValid(self)
	//
	//
	// Behavior:
	//	result = (redefiningElement.oclIsKindOf(Operation) and
	//	  let op : Operation = redefiningElement.oclAsType(Operation) in
	//	  	self.ownedParameter->size() = op.ownedParameter->size() and
	//	  	Sequence{1..self.ownedParameter->size()}->
	//	  		forAll(i |  
	//	  		  let redefiningParam : Parameter = op.ownedParameter->at(i),
	//	                 redefinedParam : Parameter = self.ownedParameter->at(i) in
	//	                   (redefiningParam.isUnique = redefinedParam.isUnique) and
	//	                   (redefiningParam.isOrdered = redefinedParam. isOrdered) and
	//	                   (redefiningParam.direction = redefinedParam.direction) and
	//	                   (redefiningParam.type.conformsTo(redefinedParam.type) or
	//	                       redefinedParam.type.conformsTo(redefiningParam.type)) and
	//	                   (redefiningParam.direction = ParameterDirectionKind::inout implies
	//	                           (redefinedParam.compatibleWith(redefiningParam) and
	//	                           redefiningParam.compatibleWith(redefinedParam))) and
	//	                   (redefiningParam.direction = ParameterDirectionKind::_'in' implies
	//	                           redefinedParam.compatibleWith(redefiningParam)) and
	//	                   ((redefiningParam.direction = ParameterDirectionKind::out or
	//	                        redefiningParam.direction = ParameterDirectionKind::return) implies
	//	                           redefiningParam.compatibleWith(redefinedParam))
	//	  		))
	//
	//
	// Behavior:
	//	redefiningElement.isRedefinitionContextValid(self)
	//
	return 0;
}

bool UML::Classification::Operation::isOrdered(void)
{
	//
	// Behavior:
	//	result = (if returnResult()->notEmpty() then returnResult()-> exists(isOrdered) else false endif)
	//
	return 0;
}

bool UML::Classification::Operation::isUnique(void)
{
	//
	// Behavior:
	//	result = (if returnResult()->notEmpty() then returnResult()->exists(isUnique) else true endif)
	//
	return 0;
}

long UML::Classification::Operation::lower(void)
{
	//
	// Behavior:
	//	result = (if returnResult()->notEmpty() then returnResult()->any(true).lower else null endif)
	//
	return 0;
}

std::vector<std::shared_ptr<UML::Classification::Parameter>> UML::Classification::Operation::returnResult(void)
{
	//
	// Behavior:
	//	result = (ownedParameter->select (direction = ParameterDirectionKind::return))
	//
	return std::vector<std::shared_ptr<UML::Classification::Parameter>>();
}

std::shared_ptr<UML::CommonStructure::Type> UML::Classification::Operation::type(void)
{
	//
	// Behavior:
	//	result = (if returnResult()->notEmpty() then returnResult()->any(true).type else null endif)
	//
	return std::shared_ptr<UML::CommonStructure::Type>();
}

unsigned long UML::Classification::Operation::upper(void)
{
	//
	// Behavior:
	//	result = (if returnResult()->notEmpty() then returnResult()->any(true).upper else null endif)
	//
	return 0;
}
