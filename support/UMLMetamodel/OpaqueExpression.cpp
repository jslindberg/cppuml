///
/// @header UML::Values::OpaqueExpression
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
/// @class OpaqueExpression
///
/// @description
///
/// An OpaqueExpression is a ValueSpecification that specifies the computation of a collection of values either in terms of a UML Behavior or based on a textual statement in a language other than UML
///
/// Rule:  language_body_size
/// Description:
///	If the language attribute is not empty, then the size of the body and language arrays must be the same.
/// Body:
///	language->notEmpty() implies (_'body'->size() = language->size())
///
/// Rule:  one_return_result_parameter
/// Description:
///	The behavior must have exactly one return result parameter.
/// Body:
///	behavior <> null implies
///	   behavior.ownedParameter->select(direction=ParameterDirectionKind::return)->size() = 1
///
/// Rule:  only_in_or_return_parameters
/// Description:
///	The behavior may only have non-stream in or return parameters.
/// Body:
///	behavior <> null implies behavior.ownedParameter->forAll(not isStream and
///	(direction=ParameterDirectionKind::in or direction=ParameterDirectionKind::return))
///

#include <OpaqueExpression.h>

#include <Behavior.h>
#include <Parameter.h>

UML::Values::OpaqueExpression::OpaqueExpression(void)
{
}

std::shared_ptr<UML::CommonBehavior::Behavior> UML::Values::OpaqueExpression::getBehavior(void) const
{
	return _behavior;
}

void UML::Values::OpaqueExpression::setBehavior(std::shared_ptr<UML::CommonBehavior::Behavior> newBehavior)
{
	_behavior	= newBehavior;
}

void UML::Values::OpaqueExpression::clearBehavior(void)
{
	_behavior.reset();
}

const std::vector<std::string> & UML::Values::OpaqueExpression::getBody(void) const
{
	return _body;
}

void UML::Values::OpaqueExpression::addBody(const std::string & newBody)
{
	for (std::vector<std::string>::iterator i = _body.begin();
	  i != _body.end();
	  i++)
		if (*i == newBody)
			return;

	_body.push_back(newBody);
}

void UML::Values::OpaqueExpression::removeBody(const std::string & oldBody)
{
	for (std::vector<std::string>::iterator i = _body.begin();
	  i != _body.end();
	  i++)
		if (*i == oldBody)
		{
			_body.erase(i);
			return;
		}
}

void UML::Values::OpaqueExpression::clearBody(void)
{
	_body.clear();
}

const std::vector<std::string> & UML::Values::OpaqueExpression::getLanguage(void) const
{
	return _language;
}

void UML::Values::OpaqueExpression::addLanguage(const std::string & newLanguage)
{
	for (std::vector<std::string>::iterator i = _language.begin();
	  i != _language.end();
	  i++)
		if (*i == newLanguage)
			return;

	_language.push_back(newLanguage);
}

void UML::Values::OpaqueExpression::removeLanguage(const std::string & oldLanguage)
{
	for (std::vector<std::string>::iterator i = _language.begin();
	  i != _language.end();
	  i++)
		if (*i == oldLanguage)
		{
			_language.erase(i);
			return;
		}
}

void UML::Values::OpaqueExpression::clearLanguage(void)
{
	_language.clear();
}

std::shared_ptr<UML::Classification::Parameter> UML::Values::OpaqueExpression::getResult(void) const
{
	return _result;
}

void UML::Values::OpaqueExpression::setResult(std::shared_ptr<UML::Classification::Parameter> newResult)
{
	_result	= newResult;
}

void UML::Values::OpaqueExpression::clearResult(void)
{
	_result.reset();
}

bool UML::Values::OpaqueExpression::isIntegral(void)
{
	//
	// Behavior:
	//	result = (false)
	//
	return 0;
}

bool UML::Values::OpaqueExpression::isNonNegative(void)
{
	//
	// Precondition:
	//	self.isIntegral()
	//
	//
	// Behavior:
	//	self.isIntegral()
	//
	//
	// Behavior:
	//	result = (false)
	//
	return 0;
}

bool UML::Values::OpaqueExpression::isPositive(void)
{
	//
	// Precondition:
	//	self.isIntegral()
	//
	//
	// Behavior:
	//	result = (false)
	//
	//
	// Behavior:
	//	self.isIntegral()
	//
	return 0;
}

std::shared_ptr<UML::Classification::Parameter> UML::Values::OpaqueExpression::result(void)
{
	//
	// Behavior:
	//	result = (if behavior = null then
	//	  	null
	//	  else
	//	  	behavior.ownedParameter->first()
	//	  endif)
	//
	return std::shared_ptr<UML::Classification::Parameter>();
}

long UML::Values::OpaqueExpression::value(void)
{
	//
	// Precondition:
	//	self.isIntegral()
	//
	//
	// Behavior:
	//	self.isIntegral()
	//
	//
	// Behavior:
	//	result = (0)
	//
	return 0;
}
