///
/// @header UML::Classification::Parameter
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
/// @class Parameter
///
/// @description
///
/// A Parameter is a specification of an argument used to pass information into or out of an invocation of a BehavioralFeature.  Parameters can be treated as ConnectableElements within Collaborations.
///
/// Rule:  in_and_out
/// Description:
///	Only in and inout Parameters may have a delete effect. Only out, inout, and return Parameters may have a create effect.
/// Body:
///	(effect = ParameterEffectKind::delete implies (direction = ParameterDirectionKind::_'in' or direction = ParameterDirectionKind::inout))
///	and
///	(effect = ParameterEffectKind::create implies (direction = ParameterDirectionKind::out or direction = ParameterDirectionKind::inout or direction = ParameterDirectionKind::return))
///
/// Rule:  not_exception
/// Description:
///	An input Parameter cannot be an exception.
/// Body:
///	isException implies (direction <> ParameterDirectionKind::_'in' and direction <> ParameterDirectionKind::inout)
///
/// Rule:  connector_end
/// Description:
///	A Parameter may only be associated with a Connector end within the context of a Collaboration.
/// Body:
///	end->notEmpty() implies collaboration->notEmpty()
///
/// Rule:  reentrant_behaviors
/// Description:
///	Reentrant behaviors cannot have stream Parameters.
/// Body:
///	(isStream and behavior <> null) implies not behavior.isReentrant
///
/// Rule:  stream_and_exception
/// Description:
///	A Parameter cannot be a stream and exception at the same time.
/// Body:
///	not (isException and isStream)
///
/// Rule:  object_effect
/// Description:
///	Parameters typed by DataTypes cannot have an effect.
/// Body:
///	(type.oclIsKindOf(DataType)) implies (effect = null)
///

#include <Parameter.h>

#include <ValueSpecification.h>
#include <Operation.h>
#include <ParameterSet.h>

UML::Classification::Parameter::Parameter(void) :
  _direction(IN),
  _isException(false),
  _isStream(false)
{
}

const std::string & UML::Classification::Parameter::getDefaultKW(void) const
{
	return _defaultKW;
}

void UML::Classification::Parameter::setDefaultKW(const std::string & newDefaultKW)
{
	_defaultKW	= newDefaultKW;
}

void UML::Classification::Parameter::clearDefaultKW(void)
{
	_defaultKW.clear();
}

std::shared_ptr<UML::Values::ValueSpecification> UML::Classification::Parameter::getDefaultValue(void) const
{
	return _defaultValue;
}

void UML::Classification::Parameter::setDefaultValue(std::shared_ptr<UML::Values::ValueSpecification> newDefaultValue)
{
	_defaultValue	= newDefaultValue;

	addOwnedElement(newDefaultValue);
}

void UML::Classification::Parameter::clearDefaultValue(void)
{
	removeOwnedElement(_defaultValue);

	_defaultValue.reset();
}

UML::Classification::ParameterDirectionKind UML::Classification::Parameter::getDirection(void) const
{
	return _direction;
}

void UML::Classification::Parameter::setDirection(ParameterDirectionKind newDirection)
{
	_direction	= newDirection;
}

UML::Classification::ParameterEffectKind UML::Classification::Parameter::getEffect(void) const
{
	return _effect;
}

void UML::Classification::Parameter::setEffect(ParameterEffectKind newEffect)
{
	_effect	= newEffect;
}

bool UML::Classification::Parameter::getIsException(void) const
{
	return _isException;
}

void UML::Classification::Parameter::setIsException(bool newIsException)
{
	_isException	= newIsException;
}

void UML::Classification::Parameter::clearIsException(void)
{
	_isException	= false;
}

bool UML::Classification::Parameter::getIsStream(void) const
{
	return _isStream;
}

void UML::Classification::Parameter::setIsStream(bool newIsStream)
{
	_isStream	= newIsStream;
}

void UML::Classification::Parameter::clearIsStream(void)
{
	_isStream	= false;
}

std::shared_ptr<UML::Classification::Operation> UML::Classification::Parameter::getOperation(void) const
{
	return _operation;
}

void UML::Classification::Parameter::setOperation(std::shared_ptr<UML::Classification::Operation> newOperation)
{
	_operation	= newOperation;

	// Attribute Operation subsets the unnavigable association ownerFormalParam
}

void UML::Classification::Parameter::clearOperation(void)
{
	// Attribute Operation subsets the unnavigable association ownerFormalParam

	_operation.reset();
}

const std::vector<std::shared_ptr<UML::Classification::ParameterSet>> & UML::Classification::Parameter::getParameterSet(void) const
{
	return _parameterSet;
}

void UML::Classification::Parameter::addParameterSet(std::shared_ptr<UML::Classification::ParameterSet> newParameterSet)
{
	for (std::vector<std::shared_ptr<UML::Classification::ParameterSet>>::iterator i = _parameterSet.begin();
	  i != _parameterSet.end();
	  i++)
		if (*i == newParameterSet)
			return;

	_parameterSet.push_back(newParameterSet);
}

void UML::Classification::Parameter::removeParameterSet(std::shared_ptr<UML::Classification::ParameterSet> oldParameterSet)
{
	for (std::vector<std::shared_ptr<UML::Classification::ParameterSet>>::iterator i = _parameterSet.begin();
	  i != _parameterSet.end();
	  i++)
		if (*i == oldParameterSet)
		{
			_parameterSet.erase(i);
			return;
		}
}

void UML::Classification::Parameter::clearParameterSet(void)
{
	_parameterSet.clear();
}

std::string UML::Classification::Parameter::defaultKW(void)
{
	//
	// Behavior:
	//	result = (if self.type = String then defaultValue.stringValue() else null endif)
	//
	return std::string();
}
