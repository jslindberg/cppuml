// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 
// Program:  PlantUML-Generation Plugin
// File:     Shared PlantUML rendering helper definitions
// Date:     19 April 2026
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

#include "PlantUMLHelpers.h"
#include "ExpressionNotation.h"
#include "CPPStereotypes.h"
#include "NameIdentity.h"
#include "OperationIdentity.h"
#include "UMLImplementations.h"
#include "UMLConfig.h"
#include "UtilityFunctions.h"

#include <Class.h>
#include <Comment.h>
#include <CommonStructureEnumerations.h>
#include <DataType.h>
#include <Dependency.h>
#include <Operation.h>
#include <Package.h>
#include <Parameter.h>
#include <Property.h>
#include <Stereotype.h>
#include <StringExpression.h>
#include <Substitution.h>
#include <TemplateBinding.h>
#include <TemplateParameter.h>
#include <TemplateParameterSubstitution.h>
#include <TemplateSignature.h>
#include <Type.h>
#include <ValueSpecification.h>

#include <sstream>
#include <llvm/Support/raw_ostream.h>		// for raw_ostream, errs

namespace
{
struct ClassDeclarationContext
{
	std::string	displayName;
	std::string	alias;
	std::string	packageOpen;
	std::string	indent;
	std::string	packageClose;
};

static bool hasFriendStereotype(const UML::CommonStructure::Element & element)
{
	for (const std::shared_ptr<UML::Packages::Stereotype> & stereotype : element.getStereotype())
		if (dynamic_cast<StereotypeFriend *>(stereotype.get()))
			return true;

	return false;
}

static const std::string	basicTypes[] =
{
	"bool", "unsigned char", "unsigned wchar_t", "signed char", "signed wchar_t", "char", "wchar_t", "char8_t",
	"char16_t", "char32_t", "unsigned short", "unsigned short int", "unsigned int", "unsigned long",
	"unsigned long int", "unsigned long long", "unsigned long long int", "short", "short int", "int", "long",
	"long int", "long long", "long long int", "signed short", "signed short int", "signed int", "signed long",
	"signed long int", "signed long long", "signed long long int", "float", "double", "long double",
	"std::nullptr_t", "void"
};

static const std::string	interfaceString("interface");
static const std::string	abstractString("abstract");
static const std::string	classString("class");

static bool isBuiltInType(const std::string & t)
{
	for (const std::string & bt : basicTypes)
		if (bt == t)
			return true;

	return false;
}

static bool isSimpleDrawableType(const std::shared_ptr<const UML::CommonStructure::NamedElement> & type)
{
	if (!type || isBuiltInType(type->getName()) ||
	  std::dynamic_pointer_cast<const UML::SimpleClassifiers::DataType>(type))
		return true;

	return type->getName().contains(")(");
}

static ClassDeclarationContext buildClassDeclarationContext(const UMLConfig & config,
  const std::set<ConfigFlags> & localFlags,
  const std::shared_ptr<const UML::StructuredClassifiers::Class> & c)
{
	ClassDeclarationContext	context;

	context.alias = PlantUMLHelpers::exportAlias(config, c);

	if (config.isDrawPackages(c, localFlags))
	{
		context.displayName = c->getName();
		std::tie(context.packageOpen, context.indent) = buildEnclosingPackages(c);
		context.packageClose = buildPackageClose(c);
	}
	else
		context.displayName = buildQualifiedName(c);

	return context;
}

static std::shared_ptr<const UML::StructuredClassifiers::Class>
  resolveKnownClass(const std::shared_ptr<const UML::StructuredClassifiers::Class> & candidate,
  const std::vector<std::shared_ptr<UML::StructuredClassifiers::Class>> & knownClasses)
{
	if (!candidate)
		return candidate;

	const std::string candidateName(buildQualifiedName(candidate));

	for (const std::shared_ptr<UML::StructuredClassifiers::Class> & knownClass : knownClasses)
		if (knownClass == candidate || buildQualifiedName(knownClass) == candidateName)
			return knownClass;

	return candidate;
}

static void getTemplateParameterStrings(const std::shared_ptr<const UML::CommonStructure::TemplateableElement> templatedElement,
  std::vector<std::string> & parameterStrings)
{
	parameterStrings.clear();

	if (!templatedElement->getOwnedTemplateSignature())
		return;

	for (const std::shared_ptr<const UML::CommonStructure::TemplateParameter> p :
	  templatedElement->getOwnedTemplateSignature()->getOwnedParameter())
	{
		std::stringstream parameter;

		if (const std::shared_ptr<const UML::Classification::Property> property =
		  std::dynamic_pointer_cast<UML::Classification::Property>(p->getParameteredElement()))
		{
			parameter << (property->getName().empty() ? "_" : property->getName());

			if (property->getType())
				parameter << " : " << property->getType()->getName();
		}

		if (const std::shared_ptr<const UML::CommonStructure::Type> def =
		  std::dynamic_pointer_cast<UML::CommonStructure::Type>(p->getDefaultKW()))
			parameter << " = " << def->getName();

		if (!parameter.str().empty())
			parameterStrings.emplace_back(parameter.str());
	}
}

static void getTemplateParameterBindingStrings(const UMLConfig & config,
  const std::shared_ptr<const UML::CommonStructure::TemplateableElement> templatedElement,
  std::vector<std::string> & parameterStrings)
{
	parameterStrings.clear();

	if (templatedElement->getTemplateBinding().empty())
		return;

	for (const std::shared_ptr<UML::CommonStructure::TemplateBinding> tb : templatedElement->getTemplateBinding())
		for (const std::shared_ptr<UML::CommonStructure::TemplateParameterSubstitution> tps :
		  tb->getParameterSubstitution())
		{
			if (const std::shared_ptr<UML::CommonStructure::Type> ownedActualType =
			  std::dynamic_pointer_cast<UML::CommonStructure::Type>(tps->getOwnedActual()))
			{
				auto [subTypeString, subTypes] =
				  PlantUMLHelpers::rebuildTypeString(config, ownedActualType, true, true, true);
				parameterStrings.emplace_back(subTypeString);
			}
			else
			{
				const std::shared_ptr<UML::CommonStructure::NamedElement> ownedActual
				  (std::dynamic_pointer_cast<UML::CommonStructure::NamedElement>(tps->getOwnedActual()));
				parameterStrings.emplace_back(ownedActual ? buildQualifiedName(ownedActual) : "anonymous");
			}
		}
}
}

std::string PlantUMLHelpers::openDiagram(const UMLConfig & config)
{
	const std::string	beginning
	  ("@startuml\n" + (config.getScale() < 1.0 ? ("\nscale " + std::to_string(config.getScale()) + "\n\n") : ""));

	return beginning;
}

const std::string & PlantUMLHelpers::closeDiagram(void)
{
	static const std::string	end("@enduml\n");

	return end;
}

std::string PlantUMLHelpers::makeAssociationStereotypeString
  (const std::shared_ptr<const UML::CommonStructure::Element> assoc, GenVisFlags genVisFlag)
{
	std::stringstream	stereotypes;
	std::string		stseparator;

	for (const std::shared_ptr<UML::Packages::Stereotype> st : assoc->getStereotype())
	{
		std::string	stName(getStereotypeString(st, genVisFlag));

		if (!stName.empty())
		{
			stereotypes << stseparator << "<<" << stName << ">>";
			stseparator = "\\n";
		}
	}

	return stereotypes.str();
}

std::string PlantUMLHelpers::getStereotypeString
  (const std::shared_ptr<UML::Packages::Stereotype> st, GenVisFlags genVisFlag)
{
	if (dynamic_cast<StereotypeFriend *>(st.get()))
		return "friend";
	else if (dynamic_cast<StereotypeVirtual *>(st.get()))
		return "virtual";
	else if (dynamic_cast<StereotypeUnion *>(st.get()))
		return "union";
	else if (dynamic_cast<StereotypeImplicit *>(st.get()))
		return "implicit";
	else if (dynamic_cast<StereotypeMutable *>(st.get()))
		return "mutable";
	else if (dynamic_cast<StereotypeConst *>(st.get()))
		return "const";
	else if (dynamic_cast<StereotypeVolatile *>(st.get()))
		return "volatile";
	else if (dynamic_cast<StereotypeLValueRefQualified *>(st.get()))
		return "&";
	else if (dynamic_cast<StereotypeRValueRefQualified *>(st.get()))
		return "&&";
	else if (dynamic_cast<StereotypeVariadic *>(st.get()))
		return "variadic";
	else if (StereotypeVisibility * visibility = dynamic_cast<StereotypeVisibility *>(st.get()))
	{
		switch (visibility->getVisibility())
		{
		case UML::CommonStructure::PUBLIC:
			return genVisFlag == GenVisFlags::ALL ? "public" : "";
		case UML::CommonStructure::PRIVATE:
			return (genVisFlag == GenVisFlags::ALL || genVisFlag == GenVisFlags::NONPUBLIC) ? "private" : "";
		case UML::CommonStructure::PROTECTED:
			return (genVisFlag == GenVisFlags::ALL || genVisFlag == GenVisFlags::NONPUBLIC) ? "protected" : "";
		case UML::CommonStructure::PACKAGE:
			return (genVisFlag == GenVisFlags::ALL || genVisFlag == GenVisFlags::NONPUBLIC) ? "package" : "";
		}
	}

	return "unknown";
}

namespace
{
std::string_view expressionLanguage(const UMLConfig & config)
{
	return config.isQualifyExprCallees() ? ExpressionNotation::ReceiverQualified : ExpressionNotation::Unqualified;
}
}

std::string PlantUMLHelpers::expressionText(const UMLConfig & config,
  const std::shared_ptr<UML::Values::ValueSpecification> & value)
{
	if (!value) return {};
	if (auto expression = std::dynamic_pointer_cast<const ExpressionNotation>(value))
		return expression->selectForm(expressionLanguage(config));
	return value->stringValue();
}

std::string PlantUMLHelpers::commentText(const UMLConfig & config,
  const std::shared_ptr<const UML::CommonStructure::Comment> & comment)
{
	if (auto generated = std::dynamic_pointer_cast<const ExpressionComment>(comment))
		return generated->getExpression()->selectForm(expressionLanguage(config));
	return comment->getBody();
}

std::string PlantUMLHelpers::exportAlias(const UMLConfig & config,
  const std::shared_ptr<const UML::CommonStructure::NamedElement> & element)
{
	if (!element)
		return {};

	//
	// A read-only view lets the existing alias sanitizer handle the base name
	// without its bindings. Recurse through actual associations explicitly so
	// their selected notation affects display aliases, never semantic identities.
	//

	class AliasName : public UML::CommonStructure::NamedElement
	{
		std::shared_ptr<const UML::CommonStructure::NamedElement> m_element;
		std::string m_name;
	public:
		AliasName(std::shared_ptr<const UML::CommonStructure::NamedElement> element, std::string name) :
		  m_element(std::move(element)), m_name(std::move(name)) {}
		const std::string & getName() const override { return m_name; }
		std::shared_ptr<UML::CommonStructure::Element> getOwner() const override { return m_element->getOwner(); }
	};

	const auto expression = std::dynamic_pointer_cast<const ExpressionType>(element);
	std::string alias(::buildAlias(std::make_shared<AliasName>(element,
	  expression ? expressionText(config, expression->getExpression()) : element->getName())));

	if (auto templated = std::dynamic_pointer_cast<const UML::CommonStructure::TemplateableElement>(element))
		for (const auto & binding : templated->getTemplateBinding())
			for (const auto & substitution : binding->getParameterSubstitution())
				if (auto actual =
				  std::dynamic_pointer_cast<const UML::CommonStructure::NamedElement>(substitution->getOwnedActual()))
					alias += "_" + exportAlias(config, actual);

	return alias;
}

const std::tuple<const std::string, const std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>>>
  PlantUMLHelpers::rebuildAttributeTypeString(const UMLConfig & config,
  const std::shared_ptr<const UML::Classification::Property> & attribute)
{
	auto type = attribute->getType();

	if (!type)
		return {{}, {}};

	if (auto application = std::dynamic_pointer_cast<const AttributeImpl>(attribute); application && application->getBitWidth())
	{
		//
		// Preserve the legacy type-name sanitization and relationship spelling at
		// export time. The actual retained type is never renamed or mutated.
		//

		std::shared_ptr<UML::CommonStructure::Type> display;

		if (std::dynamic_pointer_cast<UML::SimpleClassifiers::DataType>(type))
			display = std::make_shared<UML::SimpleClassifiers::DataType>();
		else
			display = std::make_shared<ClassifierImpl>();

		display->setName(type->getName() + " : " + expressionText(config, application->getBitWidth()));

		return rebuildTypeString(config, display, true, true, true);
	}

	return rebuildTypeString(config, type, true, true, true);
}

std::string PlantUMLHelpers::buildOperationSignature(const UMLConfig & config,
  const std::shared_ptr<const UML::Classification::Operation> op,
  std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>> & allTypeNames,
  bool includeClass,
  bool fullyQualifyClass,
  bool includeTemplates,
  bool includeParameters,
  bool includeParameterNames,
  bool fullyQualifyParameterTypes,
  bool includeDefaults)
{
	std::stringstream	signature;
	std::stringstream	qualifierStereotypes;

	if (includeClass)
	{
		std::string								typeString;
		std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>>	typeNames;

		std::tie(typeString, typeNames) = rebuildTypeString(config, op->getClassKW(), fullyQualifyClass, true, true);

		allTypeNames.merge(typeNames);
		signature << typeString << "::";
	}

	signature << op->getName();

	if (includeTemplates)
		signature << getTemplateBindingString(config, op);

	if (includeParameters)
	{
		signature << "(";

		bool			firstParameter(true);
		std::stringstream	returnAsParameter;

		for (const std::shared_ptr<UML::Classification::Parameter> & p : op->getOwnedParameterRedefined())
		{
			if (p->getDirection() == UML::Classification::RETURN)
			{
				std::string								typeString;
				std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>>	typeNames;

				std::tie(typeString, typeNames) =
					rebuildTypeString(config, p->getType(), fullyQualifyParameterTypes, true, true);

				returnAsParameter << typeString;
				allTypeNames.merge(typeNames);
				continue;
			}

			if (firstParameter)
				firstParameter = false;
			else
				signature << ", ";

			if (includeParameterNames)
				signature << p->getName() << " : ";

			switch (p->getDirection())
			{
			case UML::Classification::IN:
				signature << "in ";
				break;
			case UML::Classification::INOUT:
				signature << "inout ";
				break;
			case UML::Classification::OUT:
				signature << "out ";
				break;
			case UML::Classification::RETURN:
				break;
			}

			std::string								typeString;
			std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>>	typeNames;

			std::tie(typeString, typeNames) =
				rebuildTypeString(config, p->getType(), fullyQualifyParameterTypes, true, true);

			signature << typeString;
			allTypeNames.merge(typeNames);

			if (includeDefaults)
			{
				const std::string value(p->getDefaultValue() ?
				  expressionText(config, p->getDefaultValue()) : p->getDefaultKW());

				if (!value.empty()) signature << " = " << flattenPlantUMLLineText(value);
			}
		}

		if (firstParameter)
			signature << "void";

		signature << ")";

		if (op->getType())
		{
			std::string								typeString;
			std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>>	typeNames;

			std::tie(typeString, typeNames) =
				rebuildTypeString(config, op->getType(), fullyQualifyParameterTypes, true, true);

			signature << " : " << (typeString.empty() ? "void" : typeString);
			allTypeNames.merge(typeNames);
		}
		else if (!returnAsParameter.str().empty())
			signature << " : " << returnAsParameter.str();
		else
			signature << " : void";
	}

	std::string qualifierSeparator(" ");

	for (const std::shared_ptr<UML::Packages::Stereotype> & stereotype : op->getStereotype())
		if (dynamic_cast<StereotypeConst *>(stereotype.get()) ||
		  dynamic_cast<StereotypeVolatile *>(stereotype.get()) ||
		  dynamic_cast<StereotypeLValueRefQualified *>(stereotype.get()) ||
		  dynamic_cast<StereotypeRValueRefQualified *>(stereotype.get()) ||
		  dynamic_cast<StereotypeVariadic *>(stereotype.get()))
		{
			std::string	stereotypeString(getStereotypeString(stereotype));

			if (!stereotypeString.empty())
				qualifierStereotypes << qualifierSeparator << "<<" << stereotypeString << ">>";
		}

	signature << qualifierStereotypes.str();
	return signature.str();
}

const std::string PlantUMLHelpers::getVisibilityString(UML::CommonStructure::VisibilityKind vk)
{
	static const std::string plus("+");
	static const std::string minus("-");
	static const std::string sharp("#");

	switch (vk)
	{
	case UML::CommonStructure::PUBLIC:
		return plus;
	case UML::CommonStructure::PROTECTED:
		return sharp;
	case UML::CommonStructure::PRIVATE:
	default:
		return minus;
	}
}

const std::tuple<const std::string, const std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>>>
  PlantUMLHelpers::rebuildTypeString(const UMLConfig & config,
  const std::shared_ptr<const UML::CommonStructure::Type> type,
  bool qualifyType,
  bool includeTemplates,
  bool useTemplateBinding)
{
	if (auto actual = std::dynamic_pointer_cast<const ExpressionType>(type))
	{
		//
		// The old actual was a DataType name: preserve its sanitization.
		//
		auto display = std::make_shared<UML::SimpleClassifiers::DataType>();

		display->setName(expressionText(config, actual->getExpression()));

		return {qualifyType ? buildQualifiedName(display) : display->getName(), {type}};
	}
	std::stringstream							typeStream;
	std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>>	typeNames;
	std::shared_ptr<const UML::Classification::Classifier>
	  c(std::dynamic_pointer_cast<const UML::Classification::Classifier>(type));

	if (c)
	{
		if (!isBuiltInType(type->getName()))
			typeNames.insert(type);

		if (includeTemplates && useTemplateBinding && !c->getTemplateBinding().empty())
		{
			std::string	nextSeparator;

			typeStream << (qualifyType ? buildQualifiedName(type) : type->getName()) << "<";

			for (const std::shared_ptr<UML::CommonStructure::TemplateBinding> tb : c->getTemplateBinding())
			{
				std::shared_ptr<const UML::CommonStructure::NamedElement>
				  tbbe(std::dynamic_pointer_cast<const UML::CommonStructure::NamedElement>(tb->getBoundElement()));

				if (tbbe && !isBuiltInType(tbbe->getName()))
					typeNames.insert(tbbe);

				for (const std::shared_ptr<UML::CommonStructure::TemplateParameterSubstitution> tps :
				  tb->getParameterSubstitution())
				{
					std::string	peName;

					if (tps->getFormal())
						if (const std::shared_ptr<const UML::Classification::Property> pe =
						  std::dynamic_pointer_cast<const UML::Classification::Property>
						  (tps->getFormal()->getOwnedParameteredElement()))
							peName = pe->getName() + " : ";

					const std::shared_ptr<UML::CommonStructure::Type> ownedActualType
					  (std::dynamic_pointer_cast<UML::CommonStructure::Type>(tps->getOwnedActual()));

					typeStream << nextSeparator << peName;

					if (ownedActualType)
					{
						auto [subTypeString, subTypes] = rebuildTypeString(config, ownedActualType, qualifyType, includeTemplates, useTemplateBinding);
						typeStream << subTypeString;

						if (!isBuiltInType(ownedActualType->getName()))
							typeNames.insert(ownedActualType);
						typeNames.insert(subTypes.begin(), subTypes.end());
					}
					else
					{
						const std::shared_ptr<UML::CommonStructure::NamedElement> ownedActual
						  (std::dynamic_pointer_cast<UML::CommonStructure::NamedElement>(tps->getOwnedActual()));
						std::string paramName(ownedActual ? buildQualifiedName(ownedActual) : "anonymous");

						typeStream << paramName;

						if (ownedActual && !isBuiltInType(ownedActual->getName()))
							typeNames.insert(ownedActual);
					}

					nextSeparator = ", ";
				}
			}

			typeStream << ">";
		}
		else if (includeTemplates && c->getOwnedTemplateSignature() &&
		  !c->getOwnedTemplateSignature()->getParameter().empty())
		{
			std::string	nextSeparator;

			typeStream << (qualifyType ? buildQualifiedName(type) : type->getName()) << "<";

			for (const std::shared_ptr<const UML::CommonStructure::TemplateParameter> tp :
			  c->getOwnedTemplateSignature()->getParameter())
			{
				if (const std::shared_ptr<const UML::Classification::Property> pe =
				  std::dynamic_pointer_cast<const UML::Classification::Property>(tp->getOwnedParameteredElement()))
					typeStream << nextSeparator << pe->getName();
				else
					typeStream << nextSeparator << "anonymous";

				nextSeparator = ", ";
			}

			typeStream << ">";
		}
		else
			typeStream << (qualifyType ? buildQualifiedName(type) : type->getName());
	}
	else if (!isBuiltInType(type->getName()))
	{
		typeStream << (qualifyType ? buildQualifiedName(type) : type->getName());
		typeNames.insert(type);
	}
	else
		typeStream << type->getName();

	return std::make_tuple(typeStream.str(), typeNames);
}

std::string PlantUMLHelpers::getTemplateString
  (const std::shared_ptr<const UML::CommonStructure::TemplateableElement> templatedElement)
{
	std::string			parameterSeparator("<");
	std::stringstream		templateStream;
	std::vector<std::string>	tps;

	getTemplateParameterStrings(templatedElement, tps);

	for (const std::string & p : tps)
	{
		templateStream << parameterSeparator << p;
		parameterSeparator = ", ";
	}

	if (!tps.empty())
		templateStream << ">";

	return templateStream.str();
}

std::string PlantUMLHelpers::getTemplateBindingString(const UMLConfig & config,
  const std::shared_ptr<const UML::CommonStructure::TemplateableElement> templateElement)
{
	std::string			parameterSeparator("<");
	std::stringstream		templateStream;
	std::vector<std::string>	tps;

	getTemplateParameterBindingStrings(config, templateElement, tps);

	for (const std::string & p : tps)
	{
		templateStream << parameterSeparator << p;
		parameterSeparator = ", ";
	}

	if (!tps.empty())
		templateStream << ">";

	return templateStream.str();
}

void PlantUMLHelpers::addClassComments
  (const std::vector<std::shared_ptr<UML::CommonStructure::Comment>> & comments,
  bool drawLocationComments,
  const std::string & commentOwner,
  std::stringstream & outComments)
{
	for (const std::shared_ptr<const UML::CommonStructure::Comment> comment : comments)
	{
		if (comment->getBody().starts_with(TYPEDEF_COMMENT_START) ||
		  (!drawLocationComments && comment->getBody().starts_with(COMMENT_START)))
			continue;

		outComments << "note left of " << commentOwner << "\n" <<
		  sanitizePlantUMLNoteBody(comment->getBody()) <<
		  (comment->getBody().ends_with("\n") ? "" : "\n") << "end note\n";
	}
}

void PlantUMLHelpers::addTypedefComments(const std::shared_ptr<const UML::StructuredClassifiers::Class> & c,
  bool drawTypedefComments,
  const std::string & commentOwner,
  std::stringstream & outComments)
{
	if (!drawTypedefComments)
		return;

	for (const std::shared_ptr<const UML::CommonStructure::Comment> comment : c->getOwnedComment())
		if (comment->getBody().starts_with(TYPEDEF_COMMENT_START))
		{
			outComments << "note left of " << commentOwner << "\n" <<
			  sanitizePlantUMLNoteBody(comment->getBody()) <<
			  (comment->getBody().ends_with("\n") ? "" : "\n") << "end note\n";
			break;
		}
}

void PlantUMLHelpers::addStereotypeComments(const std::shared_ptr<const UML::StructuredClassifiers::Class> & c,
  const std::string & commentOwner,
  std::stringstream & outComments)
{
	for (const std::shared_ptr<const UML::Classification::Operation> o : c->getOwnedOperation())
		if (!o->getStereotype().empty())
		{
			std::string		separator;
			bool			wroteStereotype(false);
			std::stringstream	stereotypeNote;

			for (const std::shared_ptr<UML::Packages::Stereotype> & stereotype : o->getStereotype())
			{
				if (dynamic_cast<StereotypeConst *>(stereotype.get()) ||
				  dynamic_cast<StereotypeVolatile *>(stereotype.get()) ||
				  dynamic_cast<StereotypeLValueRefQualified *>(stereotype.get()) ||
				  dynamic_cast<StereotypeRValueRefQualified *>(stereotype.get()) ||
				  dynamic_cast<StereotypeVariadic *>(stereotype.get()))
					continue;

				std::string stereotypeString(getStereotypeString(stereotype));

				if (!stereotypeString.empty())
				{
					stereotypeNote << separator << "<<" << stereotypeString << ">>";
					separator = " ";
					wroteStereotype = true;
				}
			}

			if (wroteStereotype)
				outComments << "note left of " << commentOwner << "::" << o->getName() << "\n" <<
				  stereotypeNote.str() << "\nendnote\n";
		}
}

std::tuple<std::string, std::string> PlantUMLHelpers::generateClass(const UMLConfig & config,
  const std::set<ConfigFlags> & localFlags,
  const std::shared_ptr<const UML::StructuredClassifiers::Class> c,
  const std::string & typeString,
  std::stringstream & outClasses)
{
	ClassDeclarationContext	declaration(buildClassDeclarationContext(config, localFlags, c));
	std::string templateString(getTemplateBindingString(config, c));

	if (templateString.empty())
		templateString = getTemplateString(c);

	outClasses << declaration.packageOpen << declaration.indent << typeString << " " << declaration.alias <<
	  " as \"" << declaration.displayName << "\"\n";

	if (!templateString.empty())
		outClasses << declaration.indent << typeString << " " << declaration.alias << templateString << "\n";

	outClasses << declaration.indent << typeString << " " << declaration.alias << " {\n";
	return std::make_tuple(declaration.indent, declaration.packageClose);
}

void PlantUMLHelpers::addAssociation(const UMLConfig & config,
  std::shared_ptr<const UML::CommonStructure::NamedElement> fromClass,
  std::shared_ptr<const UML::CommonStructure::NamedElement> toClass,
  const std::vector<std::shared_ptr<UML::StructuredClassifiers::Class>> & knownClasses,
  std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>> & drawnClasses,
  std::stringstream & outClasses,
  std::stringstream & outAssociations,
  const std::string & arrowType,
  std::set<std::string> & writtenAssociations,
  const std::string & stereotypes,
  std::shared_ptr<const UML::CommonStructure::Element> association)
{
	static const std::string dependencyString(" ..> ");

	if (!toClass || isSimpleDrawableType(toClass))
		return;

	std::string	fromAlias(PlantUMLHelpers::exportAlias(config, fromClass));
	std::string	alias(PlantUMLHelpers::exportAlias(config, toClass));
	std::string	writtenTest(fromAlias + " " + alias + " " + stereotypes);
	bool		isFriendAssociation(association && hasFriendStereotype(*association));
	bool		alreadyPresent(isFriendAssociation ? false : writtenAssociations.insert(writtenTest).second);

	if ((fromAlias == alias && arrowType == dependencyString) ||
	  (arrowType == dependencyString && config.isSkipSTDObjects() && buildQualifiedName(toClass).starts_with("std::")) ||
	  (!isFriendAssociation && !alreadyPresent))
		return;

	if (drawnClasses.insert(toClass).second)
		if (const std::shared_ptr<const UML::StructuredClassifiers::Class> actualClass =
		  std::dynamic_pointer_cast<const UML::StructuredClassifiers::Class>(toClass))
		{
			const std::shared_ptr<const UML::StructuredClassifiers::Class> resolvedClass(
			  resolveKnownClass(actualClass, knownClasses));
			std::string typeString;
			const std::shared_ptr<const ClassImpl> actualClassImpl =
			  std::dynamic_pointer_cast<const ClassImpl>(resolvedClass);
			const std::set<ConfigFlags> & localFlags(config.getLocalFlags(resolvedClass));
			const bool publicOnlyAbstractness(
			  config.isPublicOnlyAbstractness(resolvedClass, localFlags));

			if (actualClassImpl && actualClassImpl->isTemplatePlaceholder())
				typeString = interfaceString;
			else if (isPureVirtual(resolvedClass, publicOnlyAbstractness))
				typeString = interfaceString;
			else if (isAbstract(resolvedClass, publicOnlyAbstractness))
				typeString = abstractString;
			else
				typeString = classString;

			std::string templateString(getTemplateBindingString(config, resolvedClass));

			if (templateString.empty())
				templateString = getTemplateString(resolvedClass);

			if (outClasses.str().find(typeString + " " + alias + " as ") == std::string::npos)
			{
				ClassDeclarationContext declaration(buildClassDeclarationContext(config, localFlags, resolvedClass));

				outClasses << declaration.packageOpen <<
				  declaration.indent << typeString << " " << alias << " as \"" << declaration.displayName << "\"\n" <<
				  declaration.indent << typeString << " " << alias << templateString << "\n" <<
				  declaration.packageClose;
			}
		}

	outAssociations << fromAlias << arrowType << alias <<
	  (stereotypes.empty() ? "" : " : ") << stereotypes << "\n";

	if (isFriendAssociation)
		for (const std::shared_ptr<const UML::CommonStructure::Comment> & comment : association->getOwnedComment())
			outAssociations << "note on link\n" <<
			  sanitizePlantUMLNoteBody(comment->getBody()) <<
			  (comment->getBody().ends_with("\n") ? "" : "\n") <<
			  "end note\n";
}
