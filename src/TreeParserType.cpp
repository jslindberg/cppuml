// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 
// Program:  PlantUML-Generation Plugin
// File:     Functions for identifying types
// Date:     25 August 2025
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

#include "TreeParser.h"
#include "TreeParserClass.h"
#include "TreeParserComments.h"
#include "TreeParserStatement.h"
#include "TreeParserType.h"
#include "NameIdentity.h"
#include "UMLImplementations.h"

#include <Class.h>
#include <Comment.h>
#include <CommonStructureEnumerations.h>
#include <DataType.h>
#include <Interaction.h>
#include <Stereotype.h>
#include <Substitution.h>
#include <TemplateBinding.h>
#include <TemplateParameterSubstitution.h>
#include <TemplateSignature.h>
#include <TemplateableElement.h>
#include <Type.h>

#include <llvm/Support/Debug.h>			// for LLVM_DEBUG
#include <llvm/Support/raw_ostream.h>		// for raw_ostream, dbgs

#include <clang/AST/Decl.h>			// for TypedefNameDecl, ValueDecl
#include <clang/AST/DeclCXX.h>			// for CXXRecordDecl, ClassTemplateDecl, etc.

#define DEBUG_TYPE "TreeParserType"

using namespace TreeParserClass;
using namespace TreeParserComments;
using namespace TreeParserStatement;
using namespace TreeParserType;

namespace
{
const std::string & buildQualifierString(const clang::QualType & qType)
{
	static const std::string	unqualifiedString;
	static const std::string	constString(" const ");
	static const std::string	volatileString(" volatile ");
	static const std::string	cvString(" const volatile ");

	if (qType.isConstQualified())
		if (qType.isVolatileQualified())
			return cvString;
		else
			return constString;
	else
		if (qType.isVolatileQualified())
			return volatileString;
		else
			return unqualifiedString;
}

std::tuple<std::string /* display size */, std::string /* cardinality size */, bool /* isNumeric */> getArraySize(const clang::ArrayType * arrayType,
  TreeParserVisitor * treeParser)
{
	if (arrayType->isConstantArrayType())
	{
		const clang::ConstantArrayType *	constantArrayType(static_cast<const clang::ConstantArrayType *>(arrayType));
		const clang::Expr *			expr(constantArrayType->getSizeExpr());
		llvm::SmallVector<char>			llvmString;

		llvmString.reserve(1 + constantArrayType->getSize().getBitWidth() *3 / 10);

		constantArrayType->getSize().toStringUnsigned(llvmString);

		const std::string cardinality(llvmString.begin(), llvmString.end());

		if (expr)
		{
			clang::CharSourceRange	range(clang::Lexer::getAsCharRange(expr->getSourceRange(),
			  treeParser->getContext()->getSourceManager(),
			  clang::LangOptions()));
			const std::string	text(clang::Lexer::getSourceText(range,
			  treeParser->getContext()->getSourceManager(),
			  clang::LangOptions()).str());

			return std::make_tuple(text, cardinality, true);
		}
		else
			return std::make_tuple(cardinality, cardinality, true);
	}
	else if (arrayType->isVariableArrayType())
	{
		const clang::Expr *	expr(static_cast<const clang::VariableArrayType *>(arrayType)->getSizeExpr());

		if (expr)
		{
			clang::CharSourceRange	range(clang::Lexer::getAsCharRange(expr->getSourceRange(),
			  treeParser->getContext()->getSourceManager(),
			  clang::LangOptions()));
			const std::string	text(clang::Lexer::getSourceText(range,
			  treeParser->getContext()->getSourceManager(),
			  clang::LangOptions()).str());

			return std::make_tuple(text, text, false);
		}
		else
			return std::make_tuple("", "", false);
	}
	else if (arrayType->isDependentSizedArrayType())
	{
		const clang::Expr *	expr(static_cast<const clang::DependentSizedArrayType *>(arrayType)->getSizeExpr());

		if (expr)
		{
			clang::CharSourceRange	range(clang::Lexer::getAsCharRange(expr->getSourceRange(),
			  treeParser->getContext()->getSourceManager(),
			  clang::LangOptions()));
			const std::string	text(clang::Lexer::getSourceText(range,
			  treeParser->getContext()->getSourceManager(),
			  clang::LangOptions()).str());

			return std::make_tuple(text, text, false);
		}
		else
			return std::make_tuple("", "", false);
	}
	else // isIncompleteArrayType
	{
		return std::make_tuple("", "", false);
	}
}

std::tuple<std::shared_ptr<UML::CommonStructure::Type>, std::string> mergeAliasIntoType(std::string alias,
  std::shared_ptr<UML::CommonStructure::Type> type,
  clang::TypedefNameDecl * declaration,
  TreeParserVisitor * treeParser)
{
	clang::QualType	canonicalUnderlyingType(declaration->getUnderlyingType().getCanonicalType());

	if (canonicalUnderlyingType->isBuiltinType() || canonicalUnderlyingType->isEnumeralType())
	{
		std::shared_ptr<UML::SimpleClassifiers::DataType>	aliasType(std::make_shared<UML::SimpleClassifiers::DataType>());

		aliasType->setName(alias);

		return std::make_tuple(aliasType, alias);
	}

	std::shared_ptr<ClassRecord>	aliasRecord(treeParser->findClass(alias));

	if (!aliasRecord->node)
	{
		std::shared_ptr<ClassImpl>	newClass(std::make_shared<ClassImpl>());

		assert(!aliasRecord->node || aliasRecord->node == newClass);
		aliasRecord->node		= newClass;
		newClass->setName(aliasRecord->nameParts.back());

		std::shared_ptr<UML::Classification::Substitution>
		  substitution(std::make_shared<UML::Classification::Substitution>());

		substitution->setContract(std::dynamic_pointer_cast<UML::Classification::Classifier>(type));
		substitution->setSubstitutingClassifier(newClass);
		newClass->addSubstitution(substitution);
		treeParser->ensureDeclarationContext(declaration->getDeclContext());
		initializeClassOwnership(newClass, aliasRecord->nameParts, treeParser);
		appendLocationCommentOnce(treeParser->config(), newClass, treeParser->getContext()->getFullLoc(declaration->getBeginLoc()), "");
	}

	mergeTypedefComment(aliasRecord, declaration, treeParser);

	return std::make_tuple(aliasRecord->node, aliasRecord->fullyQualifiedName);
}

std::shared_ptr<ClassImpl> materializeClassRecord(std::shared_ptr<ClassRecord> classRecord,
  const clang::CXXRecordDecl * declaration, TreeParserVisitor * treeParser)
{
	if (!classRecord)
		return std::shared_ptr<ClassImpl>();

	if (classRecord->node)
		return classRecord->node;

	std::shared_ptr<ClassImpl>	newClass(std::make_shared<ClassImpl>());
	std::string			className;

	if (!classRecord->nameParts.empty())
		className = classRecord->nameParts.back();
	else
	{
		className = classRecord->fullyQualifiedName;

		if (const std::string::size_type qualifier(className.rfind("::")); qualifier != std::string::npos)
			className = className.substr(qualifier + 2);
	}

	newClass->setName(className);
	assert(!classRecord->node || classRecord->node == newClass);
	classRecord->node = newClass;
	treeParser->ensureDeclarationContext(declaration->getDeclContext());
	initializeClassOwnership(newClass, classRecord->nameParts, treeParser);

	return newClass;
}

std::string computeBuiltinTypeName(const clang::BuiltinType * builtinType)
{
	//
	// Need to do this switch because simply using getNameAsCString returns names like "_Bool" instead of "bool" for
	// some types..
	//
	switch(builtinType->getKind())	// Types from /usr/lib/llvm*/include/clang/AST/BuiltinTypes.def
	{
	case clang::BuiltinType::Bool:
		return "bool";
	case clang::BuiltinType::Char_U:
	case clang::BuiltinType::UChar:
		return "unsigned char";
	case clang::BuiltinType::WChar_U:
		return "unsigned wchar_t";
	case clang::BuiltinType::WChar_S:
		return "signed wchar_t";
	case clang::BuiltinType::Char8:
		return "char8_t";
	case clang::BuiltinType::Char16:
		return "char16_t";
	case clang::BuiltinType::Char32:
		return "char32_t";
	case clang::BuiltinType::UShort:
		return "unsigned short";
	case clang::BuiltinType::UInt:
		return "unsigned int";
	case clang::BuiltinType::ULong:
		return "unsigned long";
	case clang::BuiltinType::UInt128:
		return "unsigned long long int";
	case clang::BuiltinType::ULongLong:
		return "unsigned long long";
	case clang::BuiltinType::Char_S:
		return "signed char";
	case clang::BuiltinType::SChar:
		return "char";
	case clang::BuiltinType::Short:
		return "short";
	case clang::BuiltinType::Int:
		return "int";
	case clang::BuiltinType::Long:
		return "long";
	case clang::BuiltinType::LongLong:
		return "long long";
	case clang::BuiltinType::Int128:
		return "long long int";
	case clang::BuiltinType::Float:
		return "float";
	case clang::BuiltinType::Double:
		return "double";
	case clang::BuiltinType::LongDouble:
		return "long double";
	case clang::BuiltinType::NullPtr:
		return "std::nullptr_t";
	case clang::BuiltinType::ShortAccum:
	case clang::BuiltinType::Accum:
	case clang::BuiltinType::LongAccum:
	case clang::BuiltinType::UShortAccum:
	case clang::BuiltinType::UAccum:
	case clang::BuiltinType::ULongAccum:
	case clang::BuiltinType::ShortFract:
	case clang::BuiltinType::Fract:
	case clang::BuiltinType::LongFract:
	case clang::BuiltinType::UShortFract:
	case clang::BuiltinType::UFract:
	case clang::BuiltinType::ULongFract:
	case clang::BuiltinType::SatShortAccum:
	case clang::BuiltinType::SatAccum:
	case clang::BuiltinType::SatLongAccum:
	case clang::BuiltinType::SatUShortAccum:
	case clang::BuiltinType::SatUAccum:
	case clang::BuiltinType::SatULongAccum:
	case clang::BuiltinType::SatShortFract:
	case clang::BuiltinType::SatFract:
	case clang::BuiltinType::SatLongFract:
	case clang::BuiltinType::SatUShortFract:
	case clang::BuiltinType::SatUFract:
	case clang::BuiltinType::SatULongFract:
	case clang::BuiltinType::Half:
	case clang::BuiltinType::Float16:
	case clang::BuiltinType::BFloat16:
	case clang::BuiltinType::Float128:
	case clang::BuiltinType::Ibm128:
	default:	// 186 other candidates...
	{
		clang::LangOptions		langOptions;

		langOptions.CPlusPlus	= 1;

		clang::PrintingPolicy		printingPolicy(langOptions);

		return builtinType->getNameAsCString(printingPolicy);
	}
	}
}

std::shared_ptr<UML::CommonStructure::Type>
  makeTemplateInstantiation(std::shared_ptr<UML::CommonStructure::Type> baseTemplate,
  const clang::TemplateSpecializationType * tsType,
  TreeParserVisitor * treeParser)
{
	auto	baseTemplateClassifier(std::dynamic_pointer_cast<UML::Classification::Classifier>(baseTemplate));
	assert(baseTemplateClassifier &&
	  baseTemplateClassifier->getOwnedTemplateSignature() &&
	  "Attempted to instantiate template with no TemplateSignature.");

	std::shared_ptr<ClassImpl>		instantiation;
	auto	binding(std::make_shared<UML::CommonStructure::TemplateBinding>());
	std::shared_ptr<ClassRecord>		instantiationRecord;

	if (treeParser && tsType && tsType->getAsCXXRecordDecl())
	{
		instantiationRecord = treeParser->findClass(getRecordIdentity(treeParser->recordOrdinals(), tsType->getAsCXXRecordDecl()));
		instantiationRecord->suppressExport = true;

		if (instantiationRecord->node)
			instantiation = instantiationRecord->node;
	}

	if (!instantiation)
	{
		instantiation = std::make_shared<ClassImpl>();

		if (instantiationRecord)
		{
			assert(!instantiationRecord->node || instantiationRecord->node == instantiation);
			instantiationRecord->node = instantiation;
		}
	}

	if (!instantiation->getTemplateBinding().empty())
		return instantiation;

	instantiation->setIsTemplatePlaceholder(true);
	instantiation->setName(baseTemplateClassifier->getName());
	instantiation->setOwner(baseTemplateClassifier->getOwner());	// Add the instantiation to the template's class/package.
	instantiation->setNamespaceKW(baseTemplateClassifier->getNamespaceKW());
	instantiation->addTemplateBinding(binding);
	binding->setBoundElement(baseTemplateClassifier);
	binding->setSignature(baseTemplateClassifier->getOwnedTemplateSignature());

	if (tsType->getAsCXXRecordDecl())
		(void )appendLocationCommentOnce(treeParser->config(), instantiation,
		  treeParser->getContext()->getFullLoc(tsType->getAsCXXRecordDecl()->getBeginLoc()),
		  " [Realization]");

	const clang::ArrayRef<clang::TemplateArgument>	spelledArguments(tsType->template_arguments());

	if (!spelledArguments.empty())
		unpackTemplateArguments(baseTemplateClassifier, binding, spelledArguments, treeParser);
	else if (tsType->getAsCXXRecordDecl())
	{
		if (clang::isa<clang::ClassTemplateSpecializationDecl>(tsType->getAsCXXRecordDecl()))
		{
			auto	ctsd(llvm::cast<clang::ClassTemplateSpecializationDecl>(tsType->getAsCXXRecordDecl()));

				//
				// getTemplateArgs contains the "as written" args, but getTemplateInstantiationArgs includes
				// the "as used" args after application of defaults and de-aliasing.
				//
				unpackTemplateArguments(baseTemplateClassifier, binding, ctsd->getTemplateInstantiationArgs().asArray(),
			  treeParser);
		}
		else if (clang::isa<clang::ClassTemplatePartialSpecializationDecl>(tsType->getAsCXXRecordDecl()))
		{
			auto	ctpsd(llvm::cast<clang::ClassTemplatePartialSpecializationDecl>(tsType->getAsCXXRecordDecl()));

			unpackTemplateArguments(baseTemplateClassifier, binding, ctpsd->getTemplateInstantiationArgs().asArray(),
			  treeParser);
		}
		else
			unpackTemplateArguments(baseTemplateClassifier, binding, tsType->template_arguments(),
			  treeParser);
	}
	else
		unpackTemplateArguments(baseTemplateClassifier, binding, tsType->template_arguments(), treeParser);

	std::shared_ptr<UML::Classification::Generalization>
	  newGeneralization(std::make_shared<UML::Classification::Generalization>());

	newGeneralization->setGeneral(baseTemplateClassifier);
	newGeneralization->setSpecific(instantiation);
	newGeneralization->setIsSubstitutable(true);
	instantiation->addGeneralization(newGeneralization);

	return instantiation;
}

void setTemplateArgument(std::shared_ptr<UML::CommonStructure::TemplateableElement> baseTemplate,
  std::shared_ptr<UML::CommonStructure::TemplateBinding> binding,
  std::shared_ptr<UML::CommonStructure::TemplateParameterSubstitution> parameter,
  const clang::TemplateArgument & arg,
  TreeParserVisitor * treeParser)
{
	auto setValueActual([&](const std::string & value)
	{
		std::shared_ptr<UML::SimpleClassifiers::DataType>	valueType(std::make_shared<UML::SimpleClassifiers::DataType>());

		valueType->setName(value.empty() ? "<value>" : value);
		valueType->setTemplateParameter(parameter->getFormal());
		parameter->setOwnedActual(valueType);
	});

	switch(arg.getKind())
	{
	case clang::TemplateArgument::Null:
	{
		std::shared_ptr<ClassifierImpl>	nullType(std::dynamic_pointer_cast<ClassifierImpl>(makeSimpleType("NullArgument")));

		nullType->setTemplateParameter(parameter->getFormal());
		parameter->setOwnedActual(nullType);
		break;
	}
	case clang::TemplateArgument::Type:
	{
		auto [returnUMLType, returnTypeName, returnCardinality]	=
		  buildType(arg.getAsType(), std::shared_ptr<UML::CommonStructure::Type>(), treeParser);

		if (returnUMLType)
		{
			returnUMLType->setTemplateParameter(parameter->getFormal());
			parameter->setOwnedActual(returnUMLType);
		}
		else
		{
			LLVM_DEBUG({llvm::dbgs() << "Unable to find parameter type for template argument " << returnTypeName <<
			  ".";});
			std::shared_ptr<ClassifierImpl>
			  nullType(std::dynamic_pointer_cast<ClassifierImpl>(makeSimpleType("UnknownArgument_" + returnTypeName)));

			nullType->setTemplateParameter(parameter->getFormal());
			parameter->setOwnedActual(nullType);
		}
		break;
	}
	case clang::TemplateArgument::Declaration:
	{
		clang::ValueDecl *	declaration(arg.getAsDecl());

		if (declaration)
		{
			std::string	declarationName(declaration->getQualifiedNameAsString());

			if (declarationName.empty())
				declarationName	= declaration->getNameAsString();

			setValueActual(declarationName.empty() ? "<declaration>" : declarationName);
		}
		else
		{
			setValueActual("<declaration>");
		}
		break;
	}
	case clang::TemplateArgument::NullPtr:
	{
		//
		// Ideally you should call arg.getAsNullPtr(), but there are indetereminate circumstances where this
		// function will raise an assertion, and there is no way to test for this so just skip it entirely.
		//
		setValueActual("nullptr");
		break;
	}
	case clang::TemplateArgument::Integral:
	{
		// Make string with number of decimal digits given the number of bits.
		llvm::SmallVector<char>	llvmString(1 + arg.getAsIntegral().getBitWidth() *3 / 10);
		arg.getAsIntegral().toString(llvmString);
		std::string	cString(llvmString.begin(), llvmString.end());

		setValueActual(cString);
		break;
	}
	case clang::TemplateArgument::StructuralValue:
	{
		std::string	structuralValue;

		if (treeParser && treeParser->getContext())
		{
			llvm::raw_string_ostream	stream(structuralValue);

			arg.getAsStructuralValue().printPretty(stream, *(treeParser->getContext()), arg.getStructuralValueType());
			stream.flush();
		}

		if (structuralValue.empty())
			structuralValue	= "<structural>";

		setValueActual(structuralValue);
		break;
	}
	case clang::TemplateArgument::Template:
	{
		auto [returnTemplateType, returnTypeName]	= getTemplateFromName(arg.getAsTemplate(), treeParser);

		if (!returnTemplateType)
		{
			std::string	fallbackName("templateUnknown");

			if (const clang::TemplateDecl * td = arg.getAsTemplate().getAsTemplateDecl())
				fallbackName	= td->getQualifiedNameAsString();

			returnTemplateType	= makeSimpleType(fallbackName);
		}

		returnTemplateType->setTemplateParameter(parameter->getFormal());
		parameter->setOwnedActual(returnTemplateType);

		break;
	}
	case clang::TemplateArgument::TemplateExpansion:
		setTemplateArgument(baseTemplate,binding, parameter, arg.getPackExpansionPattern(), treeParser);
		break;
	case clang::TemplateArgument::Expression:
	{
		ExpressionText	expressionText;

		std::shared_ptr<UML::StructuredClassifiers::Class>
		  owningClass(std::dynamic_pointer_cast<UML::StructuredClassifiers::Class>(baseTemplate));

		if (arg.getAsExpr())
			(void )buildExpression(owningClass, expressionText, arg.getAsExpr(), treeParser);

		auto expression = expressionText.retain();

		if (expression->stringValue().empty())
		{
			expression->setForm(ExpressionNotation::Unqualified, "<expr>");
			expression->setForm(ExpressionNotation::ReceiverQualified, "<expr>");
		}
		auto actual = std::make_shared<ExpressionType>(expression);
		actual->setTemplateParameter(parameter->getFormal());
		parameter->setOwnedActual(actual);
		break;
	}
	case clang::TemplateArgument::Pack:
	{
		LLVM_DEBUG({llvm::dbgs() << "Unexpected Pack in " << __FUNCTION__ <<
		  "; pack expansion should be handled in unpackTemplateArguments.";});

		std::shared_ptr<ClassifierImpl>	nullType(std::dynamic_pointer_cast<ClassifierImpl>(makeSimpleType("PackArgument")));

		nullType->setTemplateParameter(parameter->getFormal());
		parameter->setOwnedActual(nullType);
		break;
	}
	}
}
}

namespace TreeParserType
{

std::string describeReceiverType(const clang::QualType & type, TreeParserVisitor * treeParser)
{
	if (type.isNull())
		return {};

	//
	// Match buildType's receiver description, including aliases and its existing
	// template-base spelling. Do not materialize records/templates just for text.
	//
	if (const auto * alias = type->getAs<clang::TypedefType>())
		return getPseudoQualifiedName(alias->getDecl());
	if (const auto * paren = clang::dyn_cast<clang::ParenType>(type.getTypePtr()))
		return describeReceiverType(paren->getInnerType(), treeParser);
	if (const auto * elaborated = clang::dyn_cast<clang::ElaboratedType>(type.getTypePtr()))
		return describeReceiverType(elaborated->getNamedType(), treeParser);
	if (const auto * specialization = type->getAs<clang::TemplateSpecializationType>())
	{
		if (const auto * declaration = specialization->getTemplateName().getAsTemplateDecl())
		{
			if (const auto * alias = clang::dyn_cast<clang::TypeAliasTemplateDecl>(declaration))
				return describeReceiverType(alias->getTemplatedDecl()->getUnderlyingType(), treeParser);
			if (const auto * templ = clang::dyn_cast<clang::ClassTemplateDecl>(declaration))
				return getRecordIdentity(treeParser->recordOrdinals(), templ->getTemplatedDecl());
		}
	}
	if (const auto * record = type->getAsCXXRecordDecl())
		return getRecordIdentity(treeParser->recordOrdinals(), record);
	// No receiver fact is available. Leave the call's existing partial spelling.
	return {};
}

std::tuple<std::shared_ptr<UML::CommonStructure::Type>, std::string /* description */, std::string /* upper cardinality */>
  buildType(const clang::QualType & qType, std::shared_ptr<UML::CommonStructure::Type> containerType, TreeParserVisitor * treeParser)
{
	std::string			prefix;
	std::string			suffix;
	bool				isMaxCardinality(false);
	std::string			symbolicCardinality;
	unsigned			upperCardinality(1);
	clang::QualType			baseType(qType);

	for (const clang::Type * pType = baseType.getTypePtr();
	  pType->isPointerType() || pType->isReferenceType() || pType->isMemberPointerType() || pType->isArrayType(); )
		if (pType->isPointerType())
		{
			prefix			+= buildQualifierString(baseType) + "*";
			//
			// Uncomment this to assume that pointers are pointing to C-style arrays with '*' cardinality.
			//
			// isMaxCardinality	= true;

			baseType= pType->castAs<clang::PointerType>()->getPointeeType();
			pType	= baseType.getTypePtr();
			// recursively call this if-sequence with QualType pointerType->getPointeeType()
		}
		else if (pType->isReferenceType())
		{
			prefix			+= buildQualifierString(baseType) + "&";

			baseType= pType->castAs<clang::ReferenceType>()->getPointeeType();
			pType	= baseType.getTypePtr();
			// recursively call this if-sequence with QualType referenceType->getPointeeType()
		}
		else if (pType->isMemberPointerType())
		{
			prefix			+= buildQualifierString(baseType) + "*";
			//
			// Uncomment this to assume that pointers are pointing to C-style arrays with '*' cardinality.
			//
			// isMaxCardinality	= true;

			baseType= pType->castAs<clang::MemberPointerType>()->getPointeeType();
			pType	= baseType.getTypePtr();
			// recursively call if-sequence with Type * memberPointerType->getClass()
			// recursively call if-sequence with Qualtype memberPointerType->getPointeeType()
		}
		else if (pType->isArrayType())
		{
			const clang::ArrayType *	arrayType(pType->castAsArrayTypeUnsafe());

			auto [arraySize, cardinalitySize, isNumeric]	= getArraySize(arrayType, treeParser);

			suffix			+= "[" + arraySize + "]";

			if (isNumeric)
			{
				if (!symbolicCardinality.empty())
					symbolicCardinality += " * " + cardinalitySize;
				else
					upperCardinality *= std::atoi(cardinalitySize.c_str());
			}
			else if (!cardinalitySize.empty())
			{
				if (symbolicCardinality.empty() && upperCardinality > 1)
					symbolicCardinality = std::to_string(upperCardinality);

				if (!symbolicCardinality.empty())
					symbolicCardinality += " * ";

				symbolicCardinality += cardinalitySize;
			}
			else
				isMaxCardinality = true;

			baseType= arrayType->getElementType();
			pType	= baseType.getTypePtr();
			// recursively call if-sequence with QualType arrayType->getElementType()
		}

	if (baseType->getTypeClass() == clang::Type::Paren)
	{
		LLVM_DEBUG({llvm::dbgs() << "Descending paren around function pointer.";});
		clang::QualType	parenType(baseType->castAs<clang::ParenType>()->getInnerType());

		return buildType(parenType, containerType, treeParser);
	}
	else if (baseType->getTypeClass() == clang::Type::Typedef)
	{
		LLVM_DEBUG({llvm::dbgs() << "Descending typedef around because of getTypeClass.";});
		clang::QualType	tdType(baseType->castAs<clang::TypedefType>()->getDecl()->getCanonicalDecl()->getUnderlyingType());
		auto		tdTuple(buildType(tdType, containerType, treeParser));
		std::string	alias(getPseudoQualifiedName(baseType->castAs<clang::TypedefType>()->getDecl()));

		auto [aliasType, aliasName] = mergeAliasIntoType(alias, std::get<0>(tdTuple),
		  baseType->castAs<clang::TypedefType>()->getDecl(), treeParser);

		std::get<0>(tdTuple)	= aliasType;
		std::get<1>(tdTuple)	= aliasName;

		return tdTuple;
	}
	else if (const clang::TypedefType * tdt = baseType->getAs<clang::TypedefType>())
	{
		LLVM_DEBUG({llvm::dbgs() << "Descending typedef around because of dyn_cast<TypedefType>.";});
		clang::QualType	tdType(tdt->getDecl()->getUnderlyingType());
		auto		tdTuple(buildType(tdType, containerType, treeParser));
		std::string	alias(getPseudoQualifiedName(tdt->getDecl()));

		if (!std::get<0>(tdTuple))
		{
			std::get<0>(tdTuple)	= std::make_shared<ClassImpl>();
			std::get<0>(tdTuple)->setName("(anonymous)");
		}

		auto [aliasType, aliasName] = mergeAliasIntoType(alias, std::get<0>(tdTuple), tdt->getDecl(), treeParser);

		std::get<0>(tdTuple)	= aliasType;
		std::get<1>(tdTuple)	= aliasName;

		return tdTuple;
	}

	std::string					fullyQualifiedName;
	std::shared_ptr<UML::CommonStructure::Type>	umlType;

	if (baseType->isFunctionType())
	{
		const clang::FunctionType *	functionType(baseType->castAs<clang::FunctionType>());
		clang::QualType			returnType(functionType->getReturnType());

		auto [returnUMLType, returnTypeName, returnCardinality]	= buildType(returnType, containerType, treeParser);
		fullyQualifiedName					= returnTypeName;

		prefix	= std::string("(") + prefix;

		suffix	+= ")(";

		if (baseType->getTypeClass() == clang::Type::FunctionProto)
		{
			const clang::FunctionProtoType*	functionType(baseType->castAs<clang::FunctionProtoType>());
			bool				isFirstArg(true);

			for (const clang::QualType & parameter : functionType->param_types())
			{
				auto [paramType, paramTypeName, paramCardinality]	=
				  buildType(parameter, containerType, treeParser);

				if (isFirstArg || paramTypeName != "void" || paramCardinality != "1")
					suffix	+= (isFirstArg ? "" : ", ") + paramTypeName;

				isFirstArg	= false;
			}
		}
		else if (baseType->getTypeClass() == clang::Type::Elaborated)
		{
			const clang::ElaboratedType *	elaboratedType(baseType->castAs<clang::ElaboratedType>());

			return buildType(elaboratedType->getNamedType(), containerType, treeParser);
		}
		else if (baseType->getTypeClass() != clang::Type::FunctionNoProto)
		{
			// TODO:  This TypeClass might be AttributedType, but something else TBD, also.
			LLVM_DEBUG({llvm::dbgs() << "Class " << baseType->getTypeClassName();});
			assert(false && "Unknown FunctionType subclass.");
		}

		suffix	+= std::string(")") + (functionType->isConst() ? " const" : "");

		umlType	= makeSimpleType(fullyQualifiedName + prefix + suffix);

		return {umlType, fullyQualifiedName + prefix + suffix, isMaxCardinality ? "*" : std::to_string(upperCardinality)};
	}
	else if (baseType->isMemberPointerType())
	{
		const clang::MemberPointerType *	memberType(baseType->castAs<clang::MemberPointerType>());
		auto [membersClass, membersClassName]	= getClassFromType(memberType->getCanonicalTypeInternal(), treeParser);

		prefix					+= membersClassName + "::";

		if (memberType->isMemberFunctionPointer())
		{
			clang::QualType	memberPointerType(memberType->getPointeeType());

			auto [functionUMLType, functionTypeName, functionCardinality] =
			  buildType(memberPointerType, containerType, treeParser);

			umlType	= makeSimpleType(functionTypeName + prefix + suffix);

			return {functionUMLType, functionTypeName + prefix + suffix, functionCardinality};
		}
		else
		{
			clang::QualType	memberPointerType(memberType->getPointeeType());

			auto [fieldUMLType, fieldTypeName, fieldCardinality]	=
			  buildType(memberPointerType, containerType, treeParser);

			umlType	= makeSimpleType(fieldTypeName + prefix + suffix);

			return {fieldUMLType, fieldTypeName + prefix + suffix, fieldCardinality};
		}
	}
	else if (baseType->isClassType() ||
	  baseType->isRecordType() ||
	  baseType->isUnionType() ||
	  baseType->isStructureType())
	{
		const clang::CXXRecordDecl *	baseClass(baseType->getAsCXXRecordDecl());

		assert(baseClass && "Record/class/struct type has no CXXRecordDecl.");

		fullyQualifiedName	= getRecordIdentity(treeParser->recordOrdinals(), baseClass);

		LLVM_DEBUG({llvm::dbgs() << "Descending class/record/union/struct " << fullyQualifiedName;});

		const clang::TemplateSpecializationType *	tsType(baseType->getAs<clang::TemplateSpecializationType>());

		if (fullyQualifiedName.contains("<anonymous_record"))
		{
			LLVM_DEBUG({llvm::dbgs() << "Found anonymous buildType Class " << fullyQualifiedName;});

			std::shared_ptr<ClassRecord>	classRecord(treeParser->findClass(fullyQualifiedName));

			if (!classRecord->node)
			{
				std::shared_ptr<ClassImpl>	newClass(std::make_shared<ClassImpl>());

				assert(!classRecord->node || classRecord->node == newClass);
				classRecord->node = newClass;
				classRecord->node->setName("(anonymous)");
			}

			umlType	= classRecord->node;

			addDependencyToClass(containerType, umlType);
		}
		else if (tsType)
		{
			//
			// There used to be a call here to call buildType recursively on basetype->desugar(), but this appears
			// to take us back to the template instead of the template instantiation.
			//
			std::tie(umlType, fullyQualifiedName)	= getTemplateFromName(tsType->getTemplateName(), treeParser);

			LLVM_DEBUG({llvm::dbgs() << "Descending class branch Template Specialization not sugared. " <<
			  fullyQualifiedName;});

			if (umlType)
			{
				auto	baseTemplateClassifier(std::dynamic_pointer_cast<UML::Classification::Classifier>(umlType));

				if (baseTemplateClassifier && baseTemplateClassifier->getOwnedTemplateSignature())
				{
					umlType				= makeTemplateInstantiation(umlType, tsType, treeParser);

					addDependencyToClass(containerType, umlType);
				}
				else
				{
					LLVM_DEBUG({llvm::dbgs() << 	
					  "Class Template Specialization without parameters???  " << fullyQualifiedName;});
				}
			}
			else
			{
				LLVM_DEBUG({llvm::dbgs() << "Unknown template specialization " << baseType->getTypeClassName();});

				fullyQualifiedName	= baseType->getTypeClassName();
				umlType			= makeSimpleType(fullyQualifiedName);
			}
		}
		else
		{
			std::shared_ptr<ClassRecord> existingRecord(treeParser->findClass(fullyQualifiedName));

			umlType = materializeClassRecord(existingRecord, baseClass, treeParser);

			addDependencyToClass(containerType, umlType);
		}
	}
	else if (baseType->isVoidType())
	{
		umlType	= makeSimpleType(fullyQualifiedName = "void");
	}
	else if (baseType->isEnumeralType())
	{
		const clang::EnumType *	enumType(baseType->castAs<clang::EnumType>());
		// The integer representation is not the declared type of an enum-valued field or parameter.
		fullyQualifiedName	= getEnumIdentity(treeParser->recordOrdinals(), enumType->getDecl());
		umlType			= std::make_shared<UML::SimpleClassifiers::DataType>();
		umlType->setName(fullyQualifiedName);
	}
	else if (baseType->isVoidPointerType())
	{
		umlType	= makeSimpleType(fullyQualifiedName = "void *");
	}
	else if (baseType->isBuiltinType())
	{
		const clang::BuiltinType *	builtinType(baseType->castAs<clang::BuiltinType>());

		fullyQualifiedName	= computeBuiltinTypeName(builtinType);
		umlType			= makeSimpleType(fullyQualifiedName);
	}
	else if (baseType->isDecltypeType())
	{
		LLVM_DEBUG({llvm::dbgs() << "Descending decltype.";});

		const clang::DecltypeType *	decltypeType(baseType->castAs<clang::DecltypeType>());

		//
		// None of the Decltype or Elaborated types so far encountered in testing have been
		// wrapped in their own pointer, reference, etc., types, so it's apparently safe to discard
		// them here and just return the underlying types directly.
		//
		return buildType(decltypeType->getUnderlyingType(), containerType, treeParser);
	}
	else if (baseType->getTypeClass() == clang::Type::Elaborated)
	{
		LLVM_DEBUG({llvm::dbgs() << "Descending elaborated type.";});

		const clang::ElaboratedType *	elaboratedType(baseType->castAs<clang::ElaboratedType>());

		return buildType(elaboratedType->getNamedType(), containerType, treeParser);
	}
	else if (baseType->isTemplateTypeParmType())
	{
		LLVM_DEBUG({llvm::dbgs() << "Descending TemplateTypeParm.";});

		const clang::TemplateTypeParmType *	ttpType(baseType->castAs<clang::TemplateTypeParmType>());

		if (ttpType->getDecl())
			umlType	= makeSimpleType(fullyQualifiedName = ttpType->getDecl()->getNameAsString());
		else if (ttpType->isParameterPack())
			umlType	= makeSimpleType(fullyQualifiedName = "...");
		else
			umlType	= makeSimpleType(fullyQualifiedName = "<unspecified>");
	}
	else if (baseType->getTypeClass() == clang::Type::DependentName)
	{
		LLVM_DEBUG({llvm::dbgs() << "Descending DependentName.";});

		const clang::DependentNameType *	ttpType(baseType->castAs<clang::DependentNameType>());

		if (ttpType->getIdentifier())
			umlType	= makeSimpleType(fullyQualifiedName = ttpType->getIdentifier()->getNameStart());
		else
			umlType	= makeSimpleType(fullyQualifiedName = ttpType->getTypeClassName());
	}
	else if (baseType->getTypeClass() == clang::Type::InjectedClassName)
	{
		LLVM_DEBUG({llvm::dbgs() << "Descending Injected class name.";});

		const clang::InjectedClassNameType *	icnType(baseType->castAs<clang::InjectedClassNameType>());

		assert(icnType->getDecl() && icnType->getInjectedTST() &&
		  "Injected class name type without decl or specialization.");

		const clang::CXXRecordDecl *	baseClass(icnType->getDecl());

		fullyQualifiedName	= getRecordIdentity(treeParser->recordOrdinals(), baseClass);

		std::shared_ptr<ClassRecord> existingRecord(treeParser->findClass(fullyQualifiedName));

		auto	baseTemplateClassifier
		  (std::dynamic_pointer_cast<UML::Classification::Classifier>(existingRecord->node));

		if (baseTemplateClassifier && baseTemplateClassifier->getOwnedTemplateSignature())
		{
			umlType	= makeTemplateInstantiation(existingRecord->node, icnType->getInjectedTST(), treeParser);

			addDependencyToClass(containerType, umlType);
		}
		else
		{
			if (existingRecord->node)
			{
				LLVM_DEBUG({llvm::dbgs() << 	
				  "Partially instantiated template without its parameters???  " << fullyQualifiedName;});
				umlType	= existingRecord->node;
			}
			else
				umlType = materializeClassRecord(existingRecord, baseClass, treeParser);
		}

		addDependencyToClass(containerType, umlType);
	}
	else if (baseType->getTypeClass() == clang::Type::TemplateSpecialization)
	{
		const clang::TemplateSpecializationType *	tsType(baseType->getAs<clang::TemplateSpecializationType>());

		//
		// There used to be a call here to call buildType recursively on basetype->desugar(), but this appears
		// to take us back to the template instead of the template instantiation.
		//
		LLVM_DEBUG({llvm::dbgs() << "Descending Template Specialization not sugared.";});

		std::tie(umlType, fullyQualifiedName)	= getTemplateFromName(tsType->getTemplateName(), treeParser);

		if (umlType)
		{
			auto	baseTemplateClassifier(std::dynamic_pointer_cast<UML::Classification::Classifier>(umlType));

			if (baseTemplateClassifier && baseTemplateClassifier->getOwnedTemplateSignature())
			{
				umlType				= makeTemplateInstantiation(umlType, tsType, treeParser);

				addDependencyToClass(containerType, umlType);
			}
			else
				LLVM_DEBUG({llvm::dbgs() << "Template Specialization without parameters???  " <<
				  fullyQualifiedName;});
		}
		else
		{
			LLVM_DEBUG({llvm::dbgs() << "Unknown template specialization " << baseType->getTypeClassName();});

			fullyQualifiedName	= baseType->getTypeClassName();
			umlType			= makeSimpleType(fullyQualifiedName);
		}
	}
	else
	{
		LLVM_DEBUG({llvm::dbgs() << "Unknown attribute type " << baseType->getTypeClassName();});

		fullyQualifiedName	= baseType->getTypeClassName();
		umlType			= makeSimpleType(fullyQualifiedName);
	}

	return {umlType,
	  prefix + fullyQualifiedName + suffix,
	  isMaxCardinality ? "*" : (!symbolicCardinality.empty() ? symbolicCardinality : std::to_string(upperCardinality))};
} // buildType

std::shared_ptr<UML::CommonStructure::Type> makeSimpleType(const std::string & typeName)
{
	std::shared_ptr<ClassifierImpl>	newType(std::make_shared<ClassifierImpl>());

	newType->setName(typeName);
	return newType;
}

std::tuple<std::shared_ptr<ClassImpl>, std::string> getClassFromType(const clang::QualType & type, TreeParserVisitor * treeParser)
{
	auto [returnType, description, cardinality] = buildType(type, std::shared_ptr<UML::CommonStructure::Type>(), treeParser);

	if (!returnType)
	{
		LLVM_DEBUG({llvm::dbgs() << __FUNCTION__ << " found no type for description " << description;});
	}

	return std::make_tuple(std::dynamic_pointer_cast<ClassImpl>(returnType), description);
}

std::tuple<std::shared_ptr<UML::CommonStructure::Type>, std::string> getTemplateFromName(const clang::TemplateName & templateName,
  TreeParserVisitor * treeParser)
{
	switch(templateName.getKind())
	{
	case clang::TemplateName::Template:
	{
		const clang::TemplateDecl *	templateDecl(templateName.getAsTemplateDecl());

		if (const clang::TypeAliasTemplateDecl * aliasDecl =
		  clang::dyn_cast<const clang::TypeAliasTemplateDecl>(templateDecl))
		{
			auto [aliasType, aliasName, aliasCardinality] =buildType(aliasDecl->getTemplatedDecl()->getUnderlyingType(),
			  std::shared_ptr<UML::CommonStructure::Type>(),
			  treeParser);

			return std::make_tuple(aliasType, aliasName);
		}

		const clang::ClassTemplateDecl *templateClassDecl(dynamic_cast<const clang::ClassTemplateDecl *>(templateDecl));
		const clang::CXXRecordDecl *	templateClass(templateClassDecl ? templateClassDecl->getTemplatedDecl() : nullptr);
		const std::string
		  fullyQualifiedName(templateClass ? getRecordIdentity(treeParser->recordOrdinals(), templateClass) : "UNNAMED");
		std::shared_ptr<ClassRecord>	rootRecord(treeParser->findClass(fullyQualifiedName));

		//
		// If we've found a template instantiation with this name get the reference to the bound template instead.
		//
		if (rootRecord->node &&
		  !rootRecord->node->getTemplateBinding().empty() &&
		  std::dynamic_pointer_cast<ClassImpl>(rootRecord->node->getTemplateBinding()[0]->getBoundElement()))
			rootRecord->node	=
			  std::dynamic_pointer_cast<ClassImpl>(rootRecord->node->getTemplateBinding()[0]->getBoundElement());

		LLVM_DEBUG({llvm::dbgs() << "\t\t\t\tTemplate from name " << fullyQualifiedName;});

		return std::make_tuple(rootRecord->node, fullyQualifiedName);
	}
	case clang::TemplateName::QualifiedTemplate:
	{
		const clang::QualifiedTemplateName *	qualifiedTemplate(templateName.getAsQualifiedTemplateName());

		LLVM_DEBUG({llvm::dbgs() << "\t\t\t\tOverloaded template name";});

		return getTemplateFromName(qualifiedTemplate->getUnderlyingTemplate(), treeParser);
	}
	case clang::TemplateName::OverloadedTemplate:
	case clang::TemplateName::AssumedTemplate:
	case clang::TemplateName::DependentTemplate:
	case clang::TemplateName::SubstTemplateTemplateParm:
	case clang::TemplateName::SubstTemplateTemplateParmPack:
		//
		// These won't occur for classes, just function templates.
		//
		LLVM_DEBUG({llvm::dbgs() << "\t\t\t\tOther template name";});

		return std::make_tuple(std::shared_ptr<UML::CommonStructure::Type>(), "");
	case clang::TemplateName::UsingTemplate:
	{
		const clang::UsingShadowDecl *	usingDecl(templateName.getAsUsingShadowDecl()->getCanonicalDecl());
		const clang::TemplateDecl *	templateDecl(dynamic_cast<clang::TemplateDecl *>(usingDecl->getTargetDecl()));

		if (templateDecl)
		{
			if (const clang::TypeAliasTemplateDecl * aliasDecl =
			  clang::dyn_cast<const clang::TypeAliasTemplateDecl>(templateDecl))
			{
				auto [aliasType, aliasName, aliasCardinality] =
				  buildType(aliasDecl->getTemplatedDecl()->getUnderlyingType(),
				  std::shared_ptr<UML::CommonStructure::Type>(),
				  treeParser);

				return std::make_tuple(aliasType, aliasName);
			}

			const clang::ClassTemplateDecl *
			  templateClassDecl(dynamic_cast<const clang::ClassTemplateDecl *>(templateDecl));
			const clang::CXXRecordDecl *
			 templateClass(templateClassDecl ? templateClassDecl->getTemplatedDecl() : nullptr);
			const std::string
			  fullyQualifiedName(templateClass ? getRecordIdentity(treeParser->recordOrdinals(), templateClass) : "UNNAMED");
			std::shared_ptr<ClassRecord>	rootRecord(treeParser->findClass(fullyQualifiedName));

			LLVM_DEBUG({llvm::dbgs() << "\t\t\t\tTemplate from name " << fullyQualifiedName;});

			return std::make_tuple(rootRecord->node, fullyQualifiedName);
		}

		LLVM_DEBUG({llvm::dbgs() << "\t\t\t\tIncomplete using template name";});

		return std::make_tuple(std::shared_ptr<UML::CommonStructure::Type>(), "");
	}
	case clang::TemplateName::DeducedTemplate:
		return getTemplateFromName(templateName.getAsDeducedTemplateName()->getUnderlying(), treeParser);
	}
}

void unpackTemplateArguments(std::shared_ptr<UML::CommonStructure::TemplateableElement> baseTemplate,
  std::shared_ptr<UML::CommonStructure::TemplateBinding> binding,
  const clang::ArrayRef<clang::TemplateArgument> & args,
  TreeParserVisitor * treeParser)
{
	if (!binding->getParameterSubstitution().empty())
	{
		LLVM_DEBUG({llvm::dbgs() << "TreeParserVisitor::" << __FUNCTION__ <<
		  ":  Skipping binding template arguments for template that is already bound.";});
		return;
	}

	if (!baseTemplate || !baseTemplate->getOwnedTemplateSignature())
	{
		LLVM_DEBUG({llvm::dbgs() << "TreeParserVisitor::" << __FUNCTION__ <<
		  ":  Missing template signature for bound template.";});
		return;
	}

	const std::vector<std::shared_ptr<UML::CommonStructure::TemplateParameter>> &	formals
	  (baseTemplate->getOwnedTemplateSignature()->getOwnedParameter());
	size_t										formalIndex(0);

	auto attachParameterSubstitution([&](const clang::TemplateArgument & arg,
	  std::shared_ptr<UML::CommonStructure::TemplateParameter> formal)
	{
		auto	parameter(std::make_shared<UML::CommonStructure::TemplateParameterSubstitution>());

		binding->addParameterSubstitution(parameter);
		parameter->setTemplateBinding(binding);
		parameter->setFormal(formal);
		setTemplateArgument(baseTemplate, binding, parameter, arg, treeParser);
	} );

	for (const clang::TemplateArgument & arg : args)
	{
		std::shared_ptr<UML::CommonStructure::TemplateParameter>	formal;

		if (formalIndex < formals.size())
			formal	= formals[formalIndex];
		else
			LLVM_DEBUG({llvm::dbgs() << "TreeParserVisitor::" << __FUNCTION__ <<
			  ":  More template arguments than formal parameters.";});

		switch(arg.getKind())
		{
		case clang::TemplateArgument::Null:
			assert(false && "Unexpected TemplateArgument of type Null");
			break;
		case clang::TemplateArgument::Type:
		case clang::TemplateArgument::Declaration:
		case clang::TemplateArgument::NullPtr:
		case clang::TemplateArgument::Integral:
		case clang::TemplateArgument::Template:
		case clang::TemplateArgument::StructuralValue:
		case clang::TemplateArgument::Expression:
			attachParameterSubstitution(arg, formal);
			++formalIndex;
			break;
		case clang::TemplateArgument::TemplateExpansion:
			LLVM_DEBUG({llvm::dbgs() << "D " << __FUNCTION__;});

			attachParameterSubstitution(arg.getPackExpansionPattern(), formal);
			++formalIndex;
			break;
		case clang::TemplateArgument::Pack:
			LLVM_DEBUG({llvm::dbgs() << "E " << __FUNCTION__;});

			for (const clang::TemplateArgument & packArg : arg.pack_elements())
				attachParameterSubstitution(packArg, formal);

			++formalIndex;
			break;
		}
	}
}

} // namespace TreeParserType
