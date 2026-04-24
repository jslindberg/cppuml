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
#ifndef NAMEIDENTITY_H
#define NAMEIDENTITY_H

#include <functional>
#include <memory>
#include <string>
#include <vector>

namespace UML
{
	namespace CommonStructure
	{
		class NamedElement;
		class Type;
	}
	namespace Classification
	{
		class Operation;
	}
}

namespace clang
{
	class NamedDecl;
	class FunctionDecl;
	class QualType;
}

using TypeIdentityResolver = std::function<std::string(const clang::QualType &)>;

extern std::string buildQualifiedName(const std::shared_ptr<const UML::CommonStructure::NamedElement> element);
extern std::string buildAlias(const std::shared_ptr<const UML::CommonStructure::NamedElement> element);
extern std::vector<std::string> buildNameStringVector(const std::string & qualifiedName);
extern std::string getPseudoQualifiedName(const clang::NamedDecl * decl);
extern std::string getPseudoQualifiedFunctionName(const clang::FunctionDecl * functionDecl);
extern std::string buildOperationSignatureKey(const UML::Classification::Operation & operation);
extern std::string buildFunctionDeclSignatureKey(const clang::FunctionDecl & functionDecl,
  const TypeIdentityResolver & resolver);
extern bool operationMatchesFunctionDecl(const UML::Classification::Operation & operation,
  const clang::FunctionDecl & functionDecl,
  const TypeIdentityResolver & resolver);

#endif // NAMEIDENTITY_H
