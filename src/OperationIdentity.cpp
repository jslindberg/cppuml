// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / /
// Program:  PlantUML-Generation Plugin
// File:     Shared helpers for identifying and matching operations by signature
// Date:     18 September 2025
// Author:   J. S. Lindberg via Codex
// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / /
#include "OperationIdentity.h"

#include "CPPStereotypes.h"
#include "TreeParser.h"
#include "TreeParserType.h"
#include "UtilityFunctions.h"

#include <Operation.h>

#include <clang/AST/Decl.h>
#include <clang/AST/DeclCXX.h>

#include <sstream>

static std::string buildTypeIdentity(const std::shared_ptr<const UML::CommonStructure::Type> & type)
{
	if (!type)
		return "<null>";

	if (const std::shared_ptr<const UML::CommonStructure::NamedElement> namedType =
	  std::dynamic_pointer_cast<const UML::CommonStructure::NamedElement>(type))
		return buildQualifiedName(namedType);

	return type->getName();
}

static std::string buildMethodQualifierIdentity(const clang::FunctionDecl & functionDecl)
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

static std::string buildOperationQualifierIdentity(const UML::Classification::Operation & operation)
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
			firstParameter	= false;
		else
			signature << ",";

		signature << buildTypeIdentity(parameter->getType());
	}

	signature << ")" << buildOperationQualifierIdentity(operation);

	return signature.str();
}

std::string buildFunctionDeclSignatureKey(const clang::FunctionDecl & functionDecl, TreeParserVisitor * treeParser)
{
	std::stringstream	signature;
	const clang::FunctionDecl * canonicalDecl(functionDecl.getCanonicalDecl());

	signature << (canonicalDecl->isCXXClassMember() ?
	  canonicalDecl->getDeclName().getAsString() :
	  getPseudoQualifiedFunctionName(canonicalDecl)) << "(";

	bool	firstParameter(true);

	for (const clang::ParmVarDecl * parmDecl : canonicalDecl->parameters())
	{
		auto [parmType, parmTypeName, parmCardinality] =
		  buildType(parmDecl->getType(), std::shared_ptr<UML::CommonStructure::Type>(), treeParser);

		if (firstParameter)
			firstParameter	= false;
		else
			signature << ",";

		signature << buildTypeIdentity(parmType);
	}

	signature << ")" << buildMethodQualifierIdentity(functionDecl);

	return signature.str();
}

bool operationMatchesFunctionDecl(const UML::Classification::Operation & operation,
  const clang::FunctionDecl & functionDecl,
  TreeParserVisitor * treeParser)
{
	return buildOperationSignatureKey(operation) == buildFunctionDeclSignatureKey(functionDecl, treeParser);
}
