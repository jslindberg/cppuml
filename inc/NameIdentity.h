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
#include <map>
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
	class EnumDecl;
	class NamedDecl;
	class FunctionDecl;
	class QualType;
	class RecordDecl;
}

// Parser-only declaration keys: owned by a visitor and cleared at each translation-unit boundary.
struct LocalRecordOrdinalState
{
	std::map<std::string, unsigned> nextOrdinalByContext;
	std::map<const clang::RecordDecl *, unsigned> assignedOrdinalByDecl;
};

using TypeIdentityResolver = std::function<std::string(const clang::QualType &)>;

//
// Build the fully-qualified name of a UML named element by walking its ownership chain.
//
extern std::string buildQualifiedName(const std::shared_ptr<const UML::CommonStructure::NamedElement> element);
//
// Build a stable alias string for a UML named element suitable for PlantUML identifiers.
//
extern std::string buildAlias(const std::shared_ptr<const UML::CommonStructure::NamedElement> element);
//
// Split a qualified name string into its individual scope components.
//
extern std::vector<std::string> buildNameStringVector(const std::string & qualifiedName);
//
// Build a pseudo-qualified name for a clang declaration, including local scopes that lack true qualifiers.
//
extern std::string getPseudoQualifiedName(const clang::NamedDecl * decl);
//
// Preserve enum scope and typedef names, with a source-location fallback for unnamed enums.
//
extern std::string getEnumIdentity(LocalRecordOrdinalState & state, const clang::EnumDecl * decl);
//
// Build a stable identity key for a clang record declaration, including synthetic names for unnamed
// and function-local records.
//
extern std::string getRecordIdentity(LocalRecordOrdinalState & state, const clang::RecordDecl * decl);
//
// Build a pseudo-qualified name for a clang function declaration including signature owner context.
//
extern std::string getPseudoQualifiedFunctionName(const clang::FunctionDecl * functionDecl);
//
// Build the operation name used for signature identity, preserving conversion targets and avoiding
// template-argument stripping on real operators.
//
extern std::string buildFunctionIdentityName(const clang::FunctionDecl & functionDecl);
//
// Build a normalized trailing-constraint identity for functions that use requires clauses.
//
extern std::string buildFunctionConstraintIdentity(const clang::FunctionDecl & functionDecl);
//
// Build a normalized signature key for a UML operation from its name and parameter types.
//
extern std::string buildOperationSignatureKey(const UML::Classification::Operation & operation);
//
// Build a normalized signature key for a clang function declaration using the supplied type resolver.
//
extern std::string buildFunctionDeclSignatureKey(const clang::FunctionDecl & functionDecl,
  const TypeIdentityResolver & resolver);
//
// Compare a UML operation against a clang function declaration using a shared type identity resolver.
//
extern bool operationMatchesFunctionDecl(const UML::Classification::Operation & operation,
  const clang::FunctionDecl & functionDecl,
  const TypeIdentityResolver & resolver);

#endif // NAMEIDENTITY_H
