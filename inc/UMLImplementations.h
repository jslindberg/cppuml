// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 
// Program:  PlantUML-Generation Plugin
// File:     Private implementation types for selected UML classes
//           to expose otherwise private modifiers to the parser
//           but leave them hidden to the parser's users.
// Date:     21 August 2025
// Author:   J. S. Lindberg
// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 
#ifndef UMLIMPLEMENTATIONS_H
#define UMLIMPLEMENTATIONS_H

#include <Class.h>
#include <Classifier.h>
#include <DataType.h>
#include <Dependency.h>
#include <Generalization.h>
#include <Interaction.h>
#include <Message.h>
#include <Operation.h>
#include <Package.h>
#include <Parameter.h>
#include <Property.h>
#include <StringExpression.h>
#include <StringExpression.h>
#include <TemplateBinding.h>
#include <TemplateParameter.h>
#include <TemplateParameterSubstitution.h>
#include <TemplateSignature.h>
#include <ValueSpecification.h>

#include <string>
#include <sstream>

class PackageImpl : public virtual UML::Packages::Package
{
public: 
	using UML::CommonStructure::Element::setOwner;
	using UML::Packages::Package::addNestedPackage;
	using UML::Packages::Package::addOwnedType;
};
class ClassImpl : public virtual UML::StructuredClassifiers::Class
{
public:
	using UML::CommonStructure::Element::setOwner;
	using UML::CommonStructure::NamedElement::setNamespaceKW;
	using UML::CommonStructure::NamedElement::addClientDependency;
	using UML::StructuredClassifiers::Class::addOwnedOperation;

	virtual std::vector<std::shared_ptr<UML::Classification::Operation>> & getOwnedOperationMutable(void) const
	{
		return _ownedOperation;
	}
};
class GeneralizationImpl : public virtual UML::Classification::Generalization
{
public:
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
class PropertyImpl : public virtual UML::Classification::Property
{
public:
};
class AttributeImpl : public virtual UML::Classification::Property
{
public:
	virtual bool	isAttribute(void) const	{ return true; }
	using UML::CommonStructure::MultiplicityElement::setLower;
	using UML::CommonStructure::MultiplicityElement::clearLower;
	using UML::CommonStructure::MultiplicityElement::setUpper;
	using UML::CommonStructure::MultiplicityElement::clearUpper;
};
class DependencyImpl : public virtual UML::CommonStructure::Dependency
{
public:
};
class OperationImpl : public virtual UML::Classification::Operation
{
public:
	using UML::CommonStructure::Element::setOwner;
	using UML::Classification::Operation::setType;
	using UML::Classification::Operation::setLower;
	using UML::Classification::Operation::clearLower;
	using UML::Classification::Operation::setUpper;
	using UML::Classification::Operation::clearUpper;
	using UML::CommonStructure::NamedElement::addClientDependency;
};
class ParameterImpl : public virtual UML::Classification::Parameter
{
public:
	using UML::Classification::Parameter::setDefaultKW;
};
class TemplateBindingImpl : public virtual UML::CommonStructure::TemplateBinding
{
public:
};
class TemplateParameterSubstitutionImpl : public virtual UML::CommonStructure::TemplateParameterSubstitution
{
public:
};
class DataTypeImpl : public virtual UML::SimpleClassifiers::DataType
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
class MessageImpl : public virtual UML::Interactions::Message
{
public:
	using UML::Interactions::Message::setMessageKind;
};

class MasterTypedefStringExpression : public virtual UML::Values::StringExpression
{
public:
	virtual std::string	stringValue(void)
	{
		std::stringstream	ss;
		std::string		separator;

		for (std::shared_ptr<UML::Values::StringExpression> subE : _subExpression)
		{
			ss << separator << subE->stringValue();
			separator = "\n";
		}

		return ss.str();
	}
};
class TypedefStringExpression : public virtual UML::Values::StringExpression
{
private:
	std::string	m_typedef;
public:
	TypedefStringExpression(const std::string & alias) : m_typedef(alias)	{}

	virtual std::string	stringValue(void)				{ return m_typedef; }
};
class StringValueSpecification : public virtual UML::Values::ValueSpecification
{
private:
	std::string	m_value;
public:
	StringValueSpecification(const std::string & value) : m_value(value)	{}

	virtual std::string	stringValue(void)				{ return m_value; }
};

#endif // UMLIMPLEMENTATIONS_H
