// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 
// Program:  PlantUML-Generation Plugin
// File:     Private implementation types for selected UML classes
//           to expose otherwise private modifiers to the parser
//           but leave them hidden to the parser's users.
// Date:     21 August 2025
// Author:   J. S. Lindberg
//
// Copyright (C) 2026 Jon S. Lindberg
//
// This file is part of cppuml.
//
// cppuml is free software: you can redistribute it and/or modify it under the
// terms of the GNU Lesser General Public License as published by the Free
// Software Foundation, either version 3 of the License, or (at your option)
// any later version.
//
// cppuml is distributed in the hope that it will be useful, but WITHOUT ANY
// WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR
// A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more
// details.
//
// You should have received a copy of the GNU Lesser General Public License
// along with cppuml. If not, see <https://www.gnu.org/licenses/>.
//
// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 
#ifndef UMLIMPLEMENTATIONS_H
#define UMLIMPLEMENTATIONS_H

#include "ExpressionNotation.h"
#include <Class.h>
#include <Classifier.h>
#include <Dependency.h>
#include <Generalization.h>
#include <Interaction.h>
#include <InteractionOperand.h>
#include <LiteralInteger.h>
#include <LiteralString.h>
#include <Message.h>
#include <Operation.h>
#include <Package.h>
#include <Parameter.h>
#include <Property.h>
#include <StringExpression.h>
#include <TemplateBinding.h>
#include <TemplateParameter.h>
#include <TemplateParameterSubstitution.h>
#include <TemplateSignature.h>
#include <ValueSpecification.h>

#include <string>
#include <sstream>
#include <limits>

class PackageImpl : public virtual UML::Packages::Package
{
public: 
	using UML::CommonStructure::Element::setOwner;
	using UML::Packages::Package::addNestedPackage;
	using UML::Packages::Package::addOwnedType;
};
class ClassImpl : public virtual UML::StructuredClassifiers::Class
{
private:
	bool	m_isTemplatePlaceholder = false;
public:
	using UML::CommonStructure::Element::setOwner;
	using UML::CommonStructure::NamedElement::setNamespaceKW;
	using UML::CommonStructure::NamedElement::addClientDependency;
	using UML::StructuredClassifiers::Class::addOwnedOperation;

	virtual std::vector<std::shared_ptr<UML::Classification::Operation>> & getOwnedOperationMutable(void) const
	{
		return _ownedOperation;
	}

	void	setIsTemplatePlaceholder(bool isTemplatePlaceholder)	{ m_isTemplatePlaceholder = isTemplatePlaceholder; }
	bool	isTemplatePlaceholder(void) const			{ return m_isTemplatePlaceholder; }
};
class TemplateSignatureImpl : public virtual UML::CommonStructure::TemplateSignature
{
public:
};
class TemplateParameterImpl : public virtual UML::CommonStructure::TemplateParameter
{
public:
	using UML::CommonStructure::TemplateParameter::setDefaultKW;
};
class ClassifierImpl : public virtual UML::Classification::Classifier
{
public:
	using UML::CommonStructure::NamedElement::addClientDependency;
};
class AttributeImpl : public virtual UML::Classification::Property
{
private:
	std::shared_ptr<ExpressionNotation> m_bitWidth;
public:
	void setBitWidth(std::shared_ptr<ExpressionNotation> width) { m_bitWidth = std::move(width); }
	const std::shared_ptr<ExpressionNotation> & getBitWidth() const { return m_bitWidth; }
	virtual bool	isAttribute(void) const	{ return true; }
	virtual long	getLower(void) const
	{
		const std::shared_ptr<UML::Values::ValueSpecification> lowerValue(getLowerValue());
		return lowerValue ? lowerValue->integerValue() : UML::Classification::Property::getLower();
	}

	virtual unsigned long	getUpper(void) const
	{
		const std::shared_ptr<UML::Values::ValueSpecification> upperValue(getUpperValue());

		if (!upperValue)
			return UML::Classification::Property::getUpper();

		if (upperValue->stringValue() == "*")
			return std::numeric_limits<unsigned long>::max();

		return static_cast<unsigned long>(upperValue->integerValue());
	}
};
class DependencyImpl : public virtual UML::CommonStructure::Dependency
{
public:
};

enum class OperationRefQualifier
{
	None,
	LValue,
	RValue
};

class OperationImpl : public virtual UML::Classification::Operation
{
private:
	bool			m_isConstMethod = false;
	bool			m_isVolatileMethod = false;
	bool			m_isVariadic = false;
	OperationRefQualifier	m_refQualifier = OperationRefQualifier::None;
	std::string		m_constraintIdentity;
	std::string		m_templatePatternSignatureKey;
public:
	using UML::CommonStructure::Element::setOwner;
	using UML::Classification::Operation::setType;
	using UML::Classification::Operation::setLower;
	using UML::Classification::Operation::clearLower;
	using UML::Classification::Operation::setUpper;
	using UML::Classification::Operation::clearUpper;
	using UML::CommonStructure::NamedElement::addClientDependency;

	void				setIsConstMethod(bool isConstMethod)		{ m_isConstMethod = isConstMethod; }
	bool				isConstMethod(void) const			{ return m_isConstMethod; }
	void				setIsVolatileMethod(bool isVolatileMethod)	{ m_isVolatileMethod = isVolatileMethod; }
	bool				isVolatileMethod(void) const			{ return m_isVolatileMethod; }
	void				setIsVariadic(bool isVariadic)			{ m_isVariadic = isVariadic; }
	bool				isVariadic(void) const				{ return m_isVariadic; }
	void				setRefQualifier(OperationRefQualifier refQualifier)	{ m_refQualifier = refQualifier; }
	OperationRefQualifier		getRefQualifier(void) const			{ return m_refQualifier; }
	void				setConstraintIdentity(const std::string & constraintIdentity)
						{ m_constraintIdentity = constraintIdentity; }
	const std::string &		getConstraintIdentity(void) const		{ return m_constraintIdentity; }
	void				setTemplatePatternSignatureKey(const std::string & key)
						{ m_templatePatternSignatureKey = key; }
	const std::string &		getTemplatePatternSignatureKey(void) const	{ return m_templatePatternSignatureKey; }
};
class ParameterImpl : public virtual UML::Classification::Parameter
{
private:
	std::string	m_signatureIdentity;
	std::string	m_matchingIdentity;
public:
	void setDefaultKW(const std::string & text) override
	{
		clearDefaultValue();
		UML::Classification::Parameter::setDefaultKW(text);
	}
	const std::string & getDefaultKW() const override
	{
		if (auto expression = std::dynamic_pointer_cast<ExpressionNotation>(getDefaultValue()))
			return expression->selectForm(ExpressionNotation::Unqualified);
		return UML::Classification::Parameter::getDefaultKW();
	}

	void				setSignatureIdentity(const std::string & signatureIdentity)
						{ m_signatureIdentity = signatureIdentity; }
	const std::string &		getSignatureIdentity(void) const	{ return m_signatureIdentity; }
	void				setMatchingIdentity(const std::string & matchingIdentity)
						{ m_matchingIdentity = matchingIdentity; }
	const std::string &		getMatchingIdentity(void) const		{ return m_matchingIdentity; }
};
class TemplateBindingImpl : public virtual UML::CommonStructure::TemplateBinding
{
public:
};
class TemplateParameterSubstitutionImpl : public virtual UML::CommonStructure::TemplateParameterSubstitution
{
public:
};

class InteractionImpl : public virtual UML::Interactions::Interaction
{
public:
	using UML::CommonStructure::Element::setOwner;
	using UML::CommonStructure::NamedElement::setNamespaceKW;
	using UML::CommonStructure::NamedElement::addClientDependency;
	using UML::StructuredClassifiers::Class::addOwnedOperation;
	using UML::CommonBehavior::Behavior::setContext;
};
class InteractionOperandImpl : public virtual UML::Interactions::InteractionOperand
{
public:
	using UML::CommonStructure::Element::setOwner;
};

class MessageImpl : public virtual UML::Interactions::Message
{
public:
	using UML::Interactions::Message::setMessageKind;
};

// Use inherited literal storage while preserving application conversion behavior.
class LiteralStringImpl : public virtual UML::Values::LiteralString
{
public:
	LiteralStringImpl(const std::string & value)	{ setValue(value); }

	virtual bool	booleanValue(void)
	{
		try
		{
			return std::stod(_value) != 0.0;
		}
		catch (...)
		{
			return false;
		}
	}

	virtual long	integerValue(void)
	{
		try
		{
			return std::stol(_value);
		}
		catch (...)
		{
			return 0;
		}
	}

	virtual double	realValue(void)
	{
		try
		{
			return std::stod(_value);
		}
		catch (...)
		{
			return std::numeric_limits<double>::quiet_NaN();
		}
	}

	virtual std::string	stringValue(void)				{ return _value; }
};
class LiteralIntegerImpl : public virtual UML::Values::LiteralInteger
{
public:
	LiteralIntegerImpl(unsigned long value)				{ setValue(value); }

	virtual bool		booleanValue(void)			{ return _value != 0; }
	virtual long		integerValue(void)			{ return static_cast<long>(_value); }
	virtual double		realValue(void)				{ return static_cast<double>(_value); }
	virtual std::string	stringValue(void)			{ return std::to_string(_value); }
};

#endif // UMLIMPLEMENTATIONS_H
