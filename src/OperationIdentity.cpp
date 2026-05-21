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
#include "TreeParser.h"

#include <clang/AST/ASTContext.h>
#include <clang/AST/PrettyPrinter.h>
#include <clang/AST/Type.h>

#include <cctype>

namespace
{
clang::PrintingPolicy buildSignaturePrintingPolicy(TreeParserVisitor * treeParser)
{
	clang::PrintingPolicy printingPolicy(treeParser && treeParser->getContext() ?
	  treeParser->getContext()->getPrintingPolicy() :
	  clang::PrintingPolicy(clang::LangOptions()));

	printingPolicy.SuppressTagKeyword	= true;
	printingPolicy.SuppressScope		= false;
	printingPolicy.FullyQualifiedName	= false;
	printingPolicy.AnonymousTagLocations	= false;
	printingPolicy.UsePreferredNames	= false;
	printingPolicy.SplitTemplateClosers	= false;

	return printingPolicy;
}

std::string normalizeSignatureTypeIdentity(std::string typeIdentity)
{
	std::string normalized;
	bool inWhitespace(false);

	normalized.reserve(typeIdentity.size());

	for (const char c : typeIdentity)
	{
		if (std::isspace(static_cast<unsigned char>(c)))
		{
			inWhitespace = true;
			continue;
		}

		if (inWhitespace && !normalized.empty() && normalized.back() != '<' && normalized.back() != '(' &&
		  c != '>' && c != ')' && c != ',' && c != '*' && c != '&')
			normalized.push_back(' ');

		normalized.push_back(c);
		inWhitespace = false;
	}

	if (normalized.empty())
		return "<unspecified type>";

	return normalized;
}
}

std::string buildSignatureTypeIdentity(const clang::QualType & qType, TreeParserVisitor * treeParser)
{
	if (qType.isNull())
		return "<null>";

	return normalizeSignatureTypeIdentity(qType.getAsString(buildSignaturePrintingPolicy(treeParser)));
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
