// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / /
// Program:  PlantUML-Generation Plugin
// File:     Shared helpers for identifying and matching operations by signature
// Date:     18 September 2025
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
#include "OperationIdentity.h"

#include "NameIdentity.h"
#include "TreeParserType.h"

#include <NamedElement.h>
#include <Type.h>

#include <llvm/Support/Casting.h>

#include <clang/AST/Type.h>

using namespace TreeParserType;

namespace
{
std::string buildSignatureTypeIdentityImpl(const clang::QualType & qType, TreeParserVisitor * treeParser)
{
	const clang::Type *	typePtr(qType.getTypePtrOrNull());

	if (!typePtr)
		return "<null>";

	if (const clang::ReferenceType * referenceType = llvm::dyn_cast<clang::ReferenceType>(typePtr))
	{
		const std::string pointeeIdentity(buildSignatureTypeIdentityImpl(referenceType->getPointeeType(), treeParser));

		return pointeeIdentity + (referenceType->isLValueReferenceType() ? " &" : " &&");
	}

	if (const clang::PointerType * pointerType = llvm::dyn_cast<clang::PointerType>(typePtr))
		return buildSignatureTypeIdentityImpl(pointerType->getPointeeType(), treeParser) + " *";

	if (const clang::MemberPointerType * memberPointerType = llvm::dyn_cast<clang::MemberPointerType>(typePtr))
		return buildSignatureTypeIdentityImpl(memberPointerType->getPointeeType(), treeParser) + " *";

	std::string qualifiers;

	if (qType.isConstQualified())
		qualifiers += "const ";
	if (qType.isVolatileQualified())
		qualifiers += "volatile ";

	auto [type, typeName, cardinality] =
	  buildType(qType, std::shared_ptr<UML::CommonStructure::Type>(), treeParser);

	(void )typeName;
	(void )cardinality;

	if (!type)
		return qualifiers + "<null>";

	if (const std::shared_ptr<const UML::CommonStructure::NamedElement> namedType =
	  std::dynamic_pointer_cast<const UML::CommonStructure::NamedElement>(type))
		return qualifiers + buildQualifiedName(namedType);

	return qualifiers + type->getName();
}
}

std::string buildSignatureTypeIdentity(const clang::QualType & qType, TreeParserVisitor * treeParser)
{
	return buildSignatureTypeIdentityImpl(qType, treeParser);
}

std::string buildFunctionDeclSignatureKey(const clang::FunctionDecl & functionDecl, TreeParserVisitor * treeParser)
{
	return ::buildFunctionDeclSignatureKey(functionDecl,
	  [treeParser]
	  (const clang::QualType & qType) { return buildSignatureTypeIdentity(qType, treeParser); });
}

bool operationMatchesFunctionDecl(const UML::Classification::Operation & operation,
  const clang::FunctionDecl & functionDecl,
  TreeParserVisitor * treeParser)
{
	return ::operationMatchesFunctionDecl(operation, functionDecl,
	  [treeParser]
	  (const clang::QualType & qType) { return buildSignatureTypeIdentity(qType, treeParser); });
}
