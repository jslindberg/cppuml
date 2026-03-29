// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / /
// Program:  PlantUML-Generation Plugin
// File:     Shared helpers for identifying and matching operations by signature
// Date:     18 September 2025
// Author:   J. S. Lindberg via Codex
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
}

class TreeParserVisitor;

//
// Build a normalized signature key for an existing UML operation using its name and non-return parameters.
//
std::string	buildOperationSignatureKey(const UML::Classification::Operation & operation);
//
// Build a normalized signature key for a function declaration using its unqualified declaration name,
// parameter types, and method qualifiers.
//
std::string	buildFunctionDeclSignatureKey(const clang::FunctionDecl & functionDecl, TreeParserVisitor * treeParser);
//
// Compare a UML operation against a clang function declaration using their normalized signature keys.
//
bool		operationMatchesFunctionDecl(const UML::Classification::Operation & operation,
		  const clang::FunctionDecl & functionDecl,
		  TreeParserVisitor * treeParser);

#endif // OPERATIONIDENTITY_H
