// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / /
// Program:  PlantUML-Generation Plugin
// File:     Shared ownership-aware naming and identity helpers
// Date:     19 April 2026
// Author:   J. S. Lindberg via Codex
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

#include "NameIdentity.h"

#include "CPPStereotypes.h"
#include "UMLImplementations.h"

#include <NamedElement.h>
#include <Operation.h>
#include <Parameter.h>
#include <Stereotype.h>
#include <TemplateBinding.h>
#include <TemplateParameterSubstitution.h>
#include <TemplateableElement.h>
#include <Type.h>

#include <clang/AST/Decl.h>			// for NamedDecl, FunctionDecl
#include <clang/AST/ASTContext.h>
#include <clang/AST/DeclCXX.h>			// for CXXMethodDecl
#include <clang/AST/DeclTemplate.h>
#include <clang/AST/PrettyPrinter.h>
#include <clang/AST/TemplateBase.h>
#include <clang/AST/Type.h>			// for QualType, Type
#include <clang/Lex/Lexer.h>
#include <clang/Basic/SourceManager.h>

#include <algorithm>
#include <cctype>
#include <map>
#include <sstream>
#include <llvm/ADT/SmallVector.h>
#include <llvm/Support/raw_ostream.h>

namespace
{
struct QualifiedNameCacheEntry
{
	std::string	value;
	std::string	localName;
	const UML::CommonStructure::NamedElement * owner;
	std::string	ownerQualifiedName;
};

struct LocalRecordOrdinalState
{
	std::map<std::string, unsigned>				nextOrdinalByContext;
	std::map<const clang::RecordDecl *, unsigned>	assignedOrdinalByDecl;
};

std::string normalizeNameComponent(const std::string & rawName)
{
	std::string	cleanName;

	cleanName.reserve(rawName.size());

	for (const std::string::value_type & c : rawName)
		cleanName.push_back(std::isspace(static_cast<unsigned char>(c)) ? '_' : c);

	return cleanName;
}

std::string normalizeSpaceSeparatedText(const std::string & rawText)
{
	std::string normalized;
	bool inWhitespace(false);

	normalized.reserve(rawText.size());

	for (const char c : rawText)
	{
		if (std::isspace(static_cast<unsigned char>(c)))
		{
			inWhitespace = true;
			continue;
		}

		if (inWhitespace && !normalized.empty() && normalized.back() != '<' && normalized.back() != '(' &&
		  normalized.back() != ':' && c != '>' && c != ')' && c != ',' && c != '*' && c != '&' && c != ':')
			normalized.push_back(' ');

		normalized.push_back(c);
		inWhitespace = false;
	}

	return normalized;
}

std::string sanitizeIdentityComponent(const std::string & rawValue)
{
	std::string	cleanValue;

	cleanValue.reserve(rawValue.size());

	for (const std::string::value_type c : rawValue)
		cleanValue.push_back(std::isalnum(static_cast<unsigned char>(c)) ? c : '_');

	if (cleanValue.empty())
		return "value";

	return cleanValue;
}

std::string stringifyTemplateArgument(const clang::TemplateArgument & arg, const clang::ASTContext & context);

std::string stringifyTemplateArgumentList(const llvm::ArrayRef<clang::TemplateArgument> & args,
  const clang::ASTContext & context)
{
	std::stringstream	out;
	bool			firstArgument(true);

	for (const clang::TemplateArgument & arg : args)
	{
		if (firstArgument)
			firstArgument = false;
		else
			out << "__";

		out << stringifyTemplateArgument(arg, context);
	}

	return out.str();
}

std::string stringifyTemplateArgument(const clang::TemplateArgument & arg, const clang::ASTContext & context)
{
	switch(arg.getKind())
	{
	case clang::TemplateArgument::Null:
		return "n_null";
	case clang::TemplateArgument::Type:
		return std::string("t_") + sanitizeIdentityComponent(arg.getAsType().getAsString());
	case clang::TemplateArgument::Declaration:
	{
		const clang::ValueDecl * declaration(arg.getAsDecl());
		std::string declarationName(declaration ? declaration->getQualifiedNameAsString() : "");

		if (declarationName.empty() && declaration)
			declarationName = declaration->getNameAsString();

		return std::string("d_") + sanitizeIdentityComponent(declarationName.empty() ? "declaration" : declarationName);
	}
	case clang::TemplateArgument::NullPtr:
		return "p_nullptr";
	case clang::TemplateArgument::Integral:
	{
		llvm::SmallVector<char> llvmString(1 + arg.getAsIntegral().getBitWidth() * 3 / 10);
		arg.getAsIntegral().toString(llvmString);

		return std::string("i_") + sanitizeIdentityComponent(std::string(llvmString.begin(), llvmString.end()));
	}
	case clang::TemplateArgument::StructuralValue:
	{
		std::string structuralValue;
		llvm::raw_string_ostream stream(structuralValue);

		arg.getAsStructuralValue().printPretty(stream, context, arg.getStructuralValueType());
		stream.flush();

		return std::string("s_") + sanitizeIdentityComponent(structuralValue.empty() ? "structural" : structuralValue);
	}
	case clang::TemplateArgument::Template:
	{
		const clang::TemplateDecl * templateDecl(arg.getAsTemplate().getAsTemplateDecl());
		std::string templateName(templateDecl ? templateDecl->getQualifiedNameAsString() : "template");

		return std::string("m_") + sanitizeIdentityComponent(templateName);
	}
	case clang::TemplateArgument::TemplateExpansion:
		return std::string("x_") + stringifyTemplateArgument(arg.getPackExpansionPattern(), context);
	case clang::TemplateArgument::Expression:
		return "e_expr";
	case clang::TemplateArgument::Pack:
		return std::string("k_") + stringifyTemplateArgumentList(arg.pack_elements(), context);
	}
}

std::string buildTemplateSpecializationSuffix(const clang::ClassTemplateSpecializationDecl * specialization)
{
	if (!specialization)
		return std::string();

	const clang::ASTContext & context(specialization->getASTContext());
	std::string argumentIdentity;

	if (specialization->getTemplateArgs().size() > 0)
		argumentIdentity = stringifyTemplateArgumentList(specialization->getTemplateArgs().asArray(), context);
	else
		argumentIdentity = stringifyTemplateArgumentList(specialization->getTemplateInstantiationArgs().asArray(), context);

	if (argumentIdentity.empty())
		argumentIdentity = "specialization";

	return std::string("<") + argumentIdentity + ">";
}

std::shared_ptr<const UML::CommonStructure::NamedElement>
  getNamedOwner(const std::shared_ptr<const UML::CommonStructure::NamedElement> & element)
{
	return element ?
	  std::dynamic_pointer_cast<const UML::CommonStructure::NamedElement>(element->getOwner()) :
	  std::shared_ptr<const UML::CommonStructure::NamedElement>();
}

bool hasNamedOwner(const std::shared_ptr<const UML::CommonStructure::NamedElement> & owner)
{
	return owner && !owner->getName().empty();
}

bool isFunctionLikeContext(const clang::DeclContext * context)
{
	return llvm::isa<clang::FunctionDecl>(context) || llvm::isa<clang::BlockDecl>(context);
}

const clang::RecordDecl * getIdentityDecl(const clang::RecordDecl * decl)
{
	if (!decl)
		return nullptr;

	if (const clang::RecordDecl * definition = decl->getDefinition())
		return llvm::dyn_cast<clang::RecordDecl>(definition->getCanonicalDecl());

	return llvm::dyn_cast<clang::RecordDecl>(decl->getCanonicalDecl());
}

std::string buildRecordLeafName(const clang::RecordDecl * decl);

std::string buildContextPath(const clang::DeclContext * context, bool includeFunctions)
{
	std::vector<std::string> parts;

	while (context)
	{
		if (const auto * named = llvm::dyn_cast<clang::NamedDecl>(context))
		{
			std::string name = named->getNameAsString();

			if (!name.empty())
			{
				if (const auto * function = llvm::dyn_cast<clang::FunctionDecl>(context))
				{
					(void)function;

					if (includeFunctions)
						parts.push_back(name + "()");
				}
				else
					parts.push_back(name);
			}
			else if (includeFunctions && llvm::isa<clang::FunctionDecl>(named))
				parts.push_back("<anonymous func>");
		}

		context = context->getParent();
	}

	std::reverse(parts.begin(), parts.end());

	std::string	fullName;

	for (const auto & part : parts)
		fullName += part + "::";

	return fullName;
}

std::string buildIdentityContextPath(const clang::DeclContext * context)
{
	std::vector<std::string> parts;

	while (context)
	{
		if (const auto * recordDecl = llvm::dyn_cast<clang::RecordDecl>(context))
		{
			const clang::RecordDecl * identityDecl(getIdentityDecl(recordDecl));
			const clang::RecordDecl * resolvedDecl(identityDecl ? identityDecl : recordDecl);
			std::string name(buildRecordLeafName(resolvedDecl));

			if (const auto * specialization =
			  llvm::dyn_cast<clang::ClassTemplateSpecializationDecl>(resolvedDecl))
				name += buildTemplateSpecializationSuffix(specialization);

			if (!name.empty())
				parts.push_back(name);
		}
		else if (const auto * named = llvm::dyn_cast<clang::NamedDecl>(context))
		{
			std::string name(named->getNameAsString());

			if (!name.empty())
				parts.push_back(name);
		}

		context = context->getParent();
	}

	std::reverse(parts.begin(), parts.end());

	std::string fullName;

	for (const auto & part : parts)
		fullName += part + "::";

	return fullName;
}

bool isFunctionLocalRecord(const clang::RecordDecl * decl)
{
	for (const clang::DeclContext * context = decl ? decl->getDeclContext() : nullptr;
	  context;
	  context = context->getParent())
		if (isFunctionLikeContext(context))
			return true;

	return false;
}

std::string normalizeFunctionNameForSignature(const std::string & rawFunctionName)
{
	if (rawFunctionName.starts_with("operator"))
		return rawFunctionName;

	std::string::size_type templateStart(rawFunctionName.find('<'));

	return templateStart == std::string::npos ? rawFunctionName : rawFunctionName.substr(0, templateStart);
}

std::string getSourceTextForRange(const clang::SourceRange & range, const clang::ASTContext & context)
{
	if (range.isInvalid())
		return std::string();

	const clang::SourceManager & sourceManager(context.getSourceManager());
	clang::CharSourceRange charRange(clang::Lexer::getAsCharRange(range, sourceManager, context.getLangOpts()));

	if (charRange.isInvalid())
		return std::string();

	return clang::Lexer::getSourceText(charRange, sourceManager, context.getLangOpts()).str();
}

unsigned getStableLocalRecordOrdinal(const clang::RecordDecl * decl)
{
	const clang::RecordDecl *	identityDecl(getIdentityDecl(decl));

	if (!identityDecl)
		return 0;

	if (const auto * cxxDecl = llvm::dyn_cast<clang::CXXRecordDecl>(identityDecl);
	  cxxDecl && cxxDecl->isLambda())
		return cxxDecl->getLambdaManglingNumber();

	if (const auto * namedDecl = llvm::dyn_cast<clang::NamedDecl>(identityDecl))
		return identityDecl->getASTContext().getManglingNumber(namedDecl);

	return 0;
}

unsigned getFallbackLocalRecordOrdinal(const clang::RecordDecl * decl, const std::string & syntheticKind)
{
	static LocalRecordOrdinalState	state;
	const clang::RecordDecl *	identityDecl(getIdentityDecl(decl));

	if (!identityDecl)
		return 1;

	if (auto found = state.assignedOrdinalByDecl.find(identityDecl); found != state.assignedOrdinalByDecl.end())
		return found->second;

	std::stringstream	contextKey;

	contextKey << buildIdentityContextPath(identityDecl->getDeclContext()) << syntheticKind;

	const unsigned ordinal(++state.nextOrdinalByContext[contextKey.str()]);

	state.assignedOrdinalByDecl[identityDecl] = ordinal;
	return ordinal;
}

std::string buildStableLocalRecordSuffix(const clang::RecordDecl * decl)
{
	unsigned ordinal(getStableLocalRecordOrdinal(decl));

	if (ordinal == 0)
	{
		const clang::RecordDecl * identityDecl(getIdentityDecl(decl));
		const clang::RecordDecl * resolvedDecl(identityDecl ? identityDecl : decl);
		const std::string syntheticKind(
		  (llvm::dyn_cast<clang::CXXRecordDecl>(resolvedDecl) &&
		    llvm::cast<clang::CXXRecordDecl>(resolvedDecl)->isLambda()) ?
		  "lambda" :
		  "local_record");

		ordinal = getFallbackLocalRecordOrdinal(resolvedDecl, syntheticKind);
	}

	return std::string("_") + std::to_string(ordinal);
}

std::string buildRecordLeafName(const clang::RecordDecl * decl)
{
	if (!decl)
		return std::string();

	const clang::RecordDecl *	identityDecl(getIdentityDecl(decl));
	const clang::RecordDecl *	resolvedDecl(identityDecl ? identityDecl : decl);
	std::string			name(resolvedDecl->getNameAsString());
	const bool			localRecord(isFunctionLocalRecord(resolvedDecl));
	const std::string		stableLocalSuffix(buildStableLocalRecordSuffix(resolvedDecl));

	if (const auto * cxxDecl = llvm::dyn_cast<clang::CXXRecordDecl>(resolvedDecl);
	  cxxDecl && cxxDecl->isLambda())
		return "<lambda" + stableLocalSuffix + ">";

	if (!name.empty())
		return localRecord ? name + stableLocalSuffix : name;

	if (resolvedDecl->isAnonymousStructOrUnion() && resolvedDecl->getTypedefNameForAnonDecl())
		return resolvedDecl->getTypedefNameForAnonDecl()->getNameAsString();

	return "<anonymous_record" + stableLocalSuffix + ">";
}

QualifiedNameCacheEntry buildCacheEntry(const std::shared_ptr<const UML::CommonStructure::NamedElement> & element,
  const std::string & value)
{
	std::shared_ptr<const UML::CommonStructure::NamedElement> owner(getNamedOwner(element));

	return {
		value,
		element ? element->getName() : "",
		owner.get(),
		hasNamedOwner(owner) ? buildQualifiedName(owner) : ""
	};
}

bool cacheEntryMatches(const QualifiedNameCacheEntry & cacheEntry,
  const std::shared_ptr<const UML::CommonStructure::NamedElement> & element)
{
	if (!element)
		return false;

	std::shared_ptr<const UML::CommonStructure::NamedElement> owner(getNamedOwner(element));
	const std::string ownerQualifiedName(hasNamedOwner(owner) ? buildQualifiedName(owner) : "");

	return cacheEntry.localName == element->getName() &&
	  cacheEntry.owner == owner.get() &&
	  cacheEntry.ownerQualifiedName == ownerQualifiedName;
}

void appendQualifiedName(std::stringstream & stream,
  const std::shared_ptr<const UML::CommonStructure::NamedElement> & element,
  const std::string & separator)
{
	std::shared_ptr<const UML::CommonStructure::NamedElement> owner(getNamedOwner(element));
	const std::string cleanName(normalizeNameComponent(element->getName()));

	if (hasNamedOwner(owner))
	{
		appendQualifiedName(stream, owner, separator);
		stream << separator << cleanName;
	}
	else
		stream << cleanName;
}

std::string buildTypeIdentity(const std::shared_ptr<const UML::CommonStructure::Type> & type)
{
	if (!type)
		return "<null>";

	if (const std::shared_ptr<const UML::CommonStructure::NamedElement> namedType =
	  std::dynamic_pointer_cast<const UML::CommonStructure::NamedElement>(type))
		return buildQualifiedName(namedType);

	return type->getName();
}

std::string buildMethodQualifierIdentity(const clang::FunctionDecl & functionDecl)
{
	std::stringstream	qualifiers;

	if (const clang::CXXMethodDecl * methodDecl = clang::dyn_cast<clang::CXXMethodDecl>(&functionDecl))
	{
		if (methodDecl->isConst())
			qualifiers << " const";
		if (methodDecl->isVolatile())
			qualifiers << " volatile";

		switch(methodDecl->getRefQualifier())
		{
		case clang::RQ_LValue:
			qualifiers << " &";
			break;
		case clang::RQ_RValue:
			qualifiers << " &&";
			break;
		case clang::RQ_None:
			break;
		}
	}

	if (functionDecl.isVariadic())
		qualifiers << " ...";

	return qualifiers.str();
}

std::string buildOperationQualifierIdentity(const UML::Classification::Operation & operation)
{
	std::stringstream	qualifiers;

	for (const std::shared_ptr<UML::Packages::Stereotype> & stereotype : operation.getStereotype())
	{
		if (dynamic_cast<StereotypeConst *>(stereotype.get()))
			qualifiers << " const";
		else if (dynamic_cast<StereotypeVolatile *>(stereotype.get()))
			qualifiers << " volatile";
		else if (dynamic_cast<StereotypeLValueRefQualified *>(stereotype.get()))
			qualifiers << " &";
		else if (dynamic_cast<StereotypeRValueRefQualified *>(stereotype.get()))
			qualifiers << " &&";
		else if (dynamic_cast<StereotypeVariadic *>(stereotype.get()))
			qualifiers << " ...";
	}

	return qualifiers.str();
}
}

std::string buildQualifiedName(const std::shared_ptr<const UML::CommonStructure::NamedElement> element)
{
	static const std::string	colons("::");
	static std::map<const UML::CommonStructure::NamedElement *, QualifiedNameCacheEntry> cache;

	if (!element)
		return std::string();

	auto cachedValue(cache.find(element.get()));

	if (cachedValue != cache.end() && cacheEntryMatches(cachedValue->second, element))
		return cachedValue->second.value;

	std::stringstream	stream;

	appendQualifiedName(stream, element, colons);
	cache[element.get()] = buildCacheEntry(element, stream.str());

	return stream.str();
}

std::string buildAlias(const std::shared_ptr<const UML::CommonStructure::NamedElement> element)
{
	static const std::string	underscore("_");
	static std::map<const UML::CommonStructure::NamedElement *, QualifiedNameCacheEntry> cache;

	if (!element)
		return std::string();

	auto cachedValue(cache.find(element.get()));

	if (cachedValue != cache.end() && cacheEntryMatches(cachedValue->second, element))
		return cachedValue->second.value;

	std::stringstream	stream;

	appendQualifiedName(stream, element, underscore);

	if (const std::shared_ptr<const UML::CommonStructure::TemplateableElement> templateableElement =
	  std::dynamic_pointer_cast<const UML::CommonStructure::TemplateableElement>(element))
		for (const std::shared_ptr<UML::CommonStructure::TemplateBinding> & tb : templateableElement->getTemplateBinding())
			for (const std::shared_ptr<UML::CommonStructure::TemplateParameterSubstitution> & tps :
			  tb->getParameterSubstitution())
			{
				const std::shared_ptr<UML::CommonStructure::NamedElement> ownedActual(
				  std::dynamic_pointer_cast<UML::CommonStructure::NamedElement>(tps->getOwnedActual()));

				if (ownedActual)
					stream << "_" << buildAlias(ownedActual);
			}

	std::string	modString;
	const std::string rawAlias(stream.str());

	modString.reserve(rawAlias.size() + 1);

	for (const std::string::value_type c : rawAlias)
		modString += ((std::isalnum(static_cast<unsigned char>(c)) || c == '_') ? c : '_');

	cache[element.get()] = buildCacheEntry(element, modString);

	return modString;
}

std::vector<std::string> buildNameStringVector(const std::string & qualifiedName)
{
	std::vector<std::string>	parts;

	for (std::string::size_type startPos = 0, endPos = qualifiedName.find("::");
	  startPos != std::string::npos;
	  )
		if (endPos == std::string::npos)
		{
			parts.push_back(qualifiedName.substr(startPos, endPos));
			startPos	= endPos;
		}
		else
		{
			parts.push_back(qualifiedName.substr(startPos, endPos - startPos));
			startPos	= endPos + 2;
			endPos = qualifiedName.find("::", startPos);
		}

	return parts;
}

std::string getPseudoQualifiedName(const clang::NamedDecl * decl)
{
	std::string	fullName(buildContextPath(decl ? decl->getDeclContext() : nullptr, true));

	if (decl)
		fullName += decl->getNameAsString();

	return fullName;
}

std::string getEnumIdentity(const clang::EnumDecl * decl)
{
	if (!decl)
		return std::string();

	decl = decl->getCanonicalDecl();
	std::string name(decl->getNameAsString());

	if (name.empty())
	{
		if (const clang::TypedefNameDecl * alias = decl->getTypedefNameForAnonDecl())
			name = alias->getNameAsString();
		else
		{
			const clang::SourceManager & sourceManager(decl->getASTContext().getSourceManager());
			const clang::SourceLocation location(sourceManager.getExpansionLoc(decl->getLocation()));

			name = "<anonymous_enum_" + std::to_string(sourceManager.getSpellingLineNumber(location)) +
			  "_" + std::to_string(sourceManager.getSpellingColumnNumber(location)) + ">";
		}
	}

	return buildIdentityContextPath(decl->getDeclContext()) + name;
}

std::string getRecordIdentity(const clang::RecordDecl * decl)
{
	if (!decl)
		return std::string();

	const clang::RecordDecl *	identityDecl(getIdentityDecl(decl));
	const clang::RecordDecl *	resolvedDecl(identityDecl ? identityDecl : decl);
	std::string			fullName(buildIdentityContextPath(resolvedDecl->getDeclContext()));

	fullName += buildRecordLeafName(resolvedDecl);

	if (const clang::ClassTemplateSpecializationDecl * specialization =
	  llvm::dyn_cast<clang::ClassTemplateSpecializationDecl>(resolvedDecl))
		fullName += buildTemplateSpecializationSuffix(specialization);

	return fullName;
}

std::string getPseudoQualifiedFunctionName(const clang::FunctionDecl * functionDecl)
{
	if (!functionDecl)
		return std::string();

	return normalizeFunctionNameForSignature(getPseudoQualifiedName(functionDecl));
}

std::string buildFunctionIdentityName(const clang::FunctionDecl & functionDecl)
{
	if (const clang::CXXConversionDecl * conversionDecl = clang::dyn_cast<clang::CXXConversionDecl>(&functionDecl))
	{
		if (const clang::TypeSourceInfo * typeSourceInfo = conversionDecl->getTypeSourceInfo())
		{
			std::string typeText(getSourceTextForRange(typeSourceInfo->getTypeLoc().getSourceRange(),
			  functionDecl.getASTContext()));

			if (!typeText.empty())
				return std::string("operator ") + normalizeSpaceSeparatedText(typeText);
		}
	}

	return normalizeFunctionNameForSignature(functionDecl.isCXXClassMember() ?
	  functionDecl.getDeclName().getAsString() :
	  getPseudoQualifiedFunctionName(&functionDecl));
}

std::string buildFunctionConstraintIdentity(const clang::FunctionDecl & functionDecl)
{
	const clang::AssociatedConstraint & associatedConstraint(functionDecl.getTrailingRequiresClause());

	if (const clang::Expr * requiresClause = associatedConstraint.ConstraintExpr)
	{
		std::string constraintText(getSourceTextForRange(requiresClause->getSourceRange(), functionDecl.getASTContext()));

		if (!constraintText.empty())
			return std::string(" requires ") + normalizeSpaceSeparatedText(constraintText);
	}

	return std::string();
}

std::string buildOperationSignatureKey(const UML::Classification::Operation & operation)
{
	std::stringstream	signature;

	signature << operation.getName() << "(";

	bool	firstParameter(true);

	for (const std::shared_ptr<UML::Classification::Parameter> & parameter : operation.getOwnedParameterRedefined())
	{
		if (parameter->getDirection() == UML::Classification::RETURN)
			continue;

		if (firstParameter)
			firstParameter = false;
		else
			signature << ",";

		if (const std::shared_ptr<const ParameterImpl> parameterImpl =
		  std::dynamic_pointer_cast<const ParameterImpl>(parameter))
		{
			if (!parameterImpl->getSignatureIdentity().empty())
			{
				signature << parameterImpl->getSignatureIdentity();
				continue;
			}
		}

		signature << buildTypeIdentity(parameter->getType());
	}

	signature << ")" << buildOperationQualifierIdentity(operation);

	if (const OperationImpl * operationImpl = dynamic_cast<const OperationImpl *>(&operation))
		signature << operationImpl->getConstraintIdentity();

	return signature.str();
}

std::string buildFunctionDeclSignatureKey(const clang::FunctionDecl & functionDecl,
  const TypeIdentityResolver & resolver)
{
	std::stringstream	signature;
	const clang::FunctionDecl * canonicalDecl(functionDecl.getCanonicalDecl());
	std::string functionName(buildFunctionIdentityName(*canonicalDecl));

	signature << functionName << "(";

	bool	firstParameter(true);

	for (const clang::ParmVarDecl * parmDecl : canonicalDecl->parameters())
	{
		if (firstParameter)
			firstParameter = false;
		else
			signature << ",";

		signature << (resolver ? resolver(parmDecl->getType()) : parmDecl->getType().getAsString());
	}

	signature << ")" << buildMethodQualifierIdentity(functionDecl) <<
	  buildFunctionConstraintIdentity(*canonicalDecl);

	return signature.str();
}

bool operationMatchesFunctionDecl(const UML::Classification::Operation & operation,
  const clang::FunctionDecl & functionDecl,
  const TypeIdentityResolver & resolver)
{
	return buildOperationSignatureKey(operation) == buildFunctionDeclSignatureKey(functionDecl, resolver);
}
