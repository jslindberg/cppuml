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

#ifndef UML_CLASSIFICATION_PARAMETER
#define UML_CLASSIFICATION_PARAMETER

#include <MultiplicityElement.h>
#include <ConnectableElement.h>
#include <ClassificationEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace Values
	{
		class ValueSpecification;
	}
	namespace Classification
	{
		class Operation;
		class ParameterSet;
	}
}

namespace UML
{
namespace Classification
{

class Parameter :
  public virtual UML::CommonStructure::MultiplicityElement,
  public virtual UML::StructuredClassifiers::ConnectableElement
{
protected:
	std::string	_defaultKW;
	///
	/// @var default
	/// @description
	/// Attribute default has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///
	/// A String that represents a value to be used when no argument is supplied for the Parameter.
	///

	mutable std::shared_ptr<UML::Values::ValueSpecification>	_defaultValue;
	///
	/// @var defaultValue
	/// @description
	/// Attribute defaultValue has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// Specifies a ValueSpecification that represents a value to be used when no argument is supplied for the Parameter.
	///

	ParameterDirectionKind	_direction;
	///
	/// @var direction
	/// @description
	/// Attribute direction has no special properties.
	///
	/// Indicates whether a parameter is being sent into or out of a behavioral element.
	///

	ParameterEffectKind	_effect;
	///
	/// @var effect
	/// @description
	/// Attribute effect has no special properties.
	///
	/// Specifies the effect that executions of the owner of the Parameter have on objects passed in or out of the parameter.
	///

	bool	_isException;
	///
	/// @var isException
	/// @description
	/// Attribute isException has no special properties.
	///
	/// Tells whether an output parameter may emit a value to the exclusion of the other outputs.
	///

	bool	_isStream;
	///
	/// @var isStream
	/// @description
	/// Attribute isStream has no special properties.
	///
	/// Tells whether an input parameter may accept values while its behavior is executing, or whether an output parameter may post values while the behavior is executing.
	///

	mutable std::shared_ptr<UML::Classification::Operation>	_operation;
	///
	/// @var operation
	/// @description
	/// Attribute operation has the following properties:
	///   Subsets association A_ownedParameter_ownerFormalParam
	///
	/// The Operation owning this parameter.
	///

	mutable std::vector<std::shared_ptr<UML::Classification::ParameterSet>>	_parameterSet;
	///
	/// @var parameterSet
	/// @description
	/// Attribute parameterSet has no special properties.
	///
	/// The ParameterSets containing the parameter. See ParameterSet.
	///

public:
	Parameter(void);
	///
	/// @var default
	/// @description
	/// Attribute default has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///
	/// A String that represents a value to be used when no argument is supplied for the Parameter.
	///
	virtual const std::string & 	getDefaultKW(void) const;

protected:
	virtual void	setDefaultKW(const std::string & newDefaultKW);
	virtual void	clearDefaultKW(void);
public:
	///
	/// @var defaultValue
	/// @description
	/// Attribute defaultValue has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// Specifies a ValueSpecification that represents a value to be used when no argument is supplied for the Parameter.
	///
	virtual std::shared_ptr<UML::Values::ValueSpecification> 	getDefaultValue(void) const;

	virtual void	setDefaultValue(std::shared_ptr<UML::Values::ValueSpecification> newDefaultValue);
	virtual void	clearDefaultValue(void);

	///
	/// @var direction
	/// @description
	/// Attribute direction has no special properties.
	///
	/// Indicates whether a parameter is being sent into or out of a behavioral element.
	///
	virtual ParameterDirectionKind 	getDirection(void) const;

	virtual void	setDirection(ParameterDirectionKind newDirection);

	///
	/// @var effect
	/// @description
	/// Attribute effect has no special properties.
	///
	/// Specifies the effect that executions of the owner of the Parameter have on objects passed in or out of the parameter.
	///
	virtual ParameterEffectKind 	getEffect(void) const;

	virtual void	setEffect(ParameterEffectKind newEffect);

	///
	/// @var isException
	/// @description
	/// Attribute isException has no special properties.
	///
	/// Tells whether an output parameter may emit a value to the exclusion of the other outputs.
	///
	virtual bool 	getIsException(void) const;

	virtual void	setIsException(bool newIsException);
	virtual void	clearIsException(void);

	///
	/// @var isStream
	/// @description
	/// Attribute isStream has no special properties.
	///
	/// Tells whether an input parameter may accept values while its behavior is executing, or whether an output parameter may post values while the behavior is executing.
	///
	virtual bool 	getIsStream(void) const;

	virtual void	setIsStream(bool newIsStream);
	virtual void	clearIsStream(void);

	///
	/// @var operation
	/// @description
	/// Attribute operation has the following properties:
	///   Subsets association A_ownedParameter_ownerFormalParam
	///
	/// The Operation owning this parameter.
	///
	virtual std::shared_ptr<UML::Classification::Operation> 	getOperation(void) const;

	virtual void	setOperation(std::shared_ptr<UML::Classification::Operation> newOperation);
	virtual void	clearOperation(void);

	///
	/// @var parameterSet
	/// @description
	/// Attribute parameterSet has no special properties.
	///
	/// The ParameterSets containing the parameter. See ParameterSet.
	///
	virtual const std::vector<std::shared_ptr<UML::Classification::ParameterSet>> & 	getParameterSet(void) const;

	virtual void	addParameterSet(std::shared_ptr<UML::Classification::ParameterSet> newParameterSet);
	virtual void	removeParameterSet(std::shared_ptr<UML::Classification::ParameterSet> oldParameterSet);
	virtual void	clearParameterSet(void);


	///
	/// @method default
	/// @return std::string
	/// @description
	///
	/// Derivation for Parameter::/default
	///
	virtual std::string	defaultKW(void);
};

} // Classification
} // UML

#endif // UML_CLASSIFICATION_PARAMETER
