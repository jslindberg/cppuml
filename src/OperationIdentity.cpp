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

using namespace TreeParserType;

namespace
{
std::string buildParserTypeIdentity(const clang::QualType & qType, TreeParserVisitor * treeParser)
{
	auto [type, typeName, cardinality] =
	  buildType(qType, std::shared_ptr<UML::CommonStructure::Type>(), treeParser);

	(void )typeName;
	(void )cardinality;

	if (!type)
		return "<null>";

	if (const std::shared_ptr<const UML::CommonStructure::NamedElement> namedType =
	  std::dynamic_pointer_cast<const UML::CommonStructure::NamedElement>(type))
		return buildQualifiedName(namedType);

	return type->getName();
}
}

std::string buildFunctionDeclSignatureKey(const clang::FunctionDecl & functionDecl, TreeParserVisitor * treeParser)
{
	return ::buildFunctionDeclSignatureKey(functionDecl,
	  [treeParser]
	  (const clang::QualType & qType) { return buildParserTypeIdentity(qType, treeParser); });
}

bool operationMatchesFunctionDecl(const UML::Classification::Operation & operation,
  const clang::FunctionDecl & functionDecl,
  TreeParserVisitor * treeParser)
{
	return ::operationMatchesFunctionDecl(operation, functionDecl,
	  [treeParser]
	  (const clang::QualType & qType) { return buildParserTypeIdentity(qType, treeParser); });
}
