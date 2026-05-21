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
#ifndef OPERATIONIDENTITY_H
#define OPERATIONIDENTITY_H

#include <string>

namespace UML
{
	namespace Classification
	{
		class Operation;
	}
}

namespace clang
{
	class FunctionDecl;
	class QualType;
}

class TreeParserVisitor;

//
// Build a normalized signature key for a function declaration using parser-driven type naming.
//
//
// Build a stable parameter type identity for operation signature matching while preserving
// cv/ref/pointer qualifiers that are significant for overload resolution.
//
std::string	buildSignatureTypeIdentity(const clang::QualType & qType, TreeParserVisitor * treeParser);

//
// Build a canonicalized parameter identity for declaration/definition matching across spelling differences.
//
std::string	buildMatchingTypeIdentity(const clang::QualType & qType, TreeParserVisitor * treeParser);

//
// Build a normalized signature key for a function declaration using parser-driven type naming.
//
std::string	buildFunctionDeclSignatureKey(const clang::FunctionDecl & functionDecl, TreeParserVisitor * treeParser);

//
// Compare a UML operation against a clang function declaration using normalized signature keys.
//
bool		operationMatchesFunctionDecl(const UML::Classification::Operation & operation,
		  const clang::FunctionDecl & functionDecl,
		  TreeParserVisitor * treeParser);

#endif // OPERATIONIDENTITY_H
