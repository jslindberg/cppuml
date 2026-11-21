// Copyright (C) 2026 Jon S. Lindberg
// SPDX-License-Identifier: LGPL-3.0-or-later
#ifndef TREEPARSERVIRTUALDISPATCH_H
#define TREEPARSERVIRTUALDISPATCH_H

#include <memory>
#include <optional>
#include <vector>

namespace clang
{
class CXXMemberCallExpr;
class CXXMethodDecl;
class CXXRecordDecl;
class FullSourceLoc;
}

namespace UML::Interactions
{
class InteractionFragment;
}

class OperationImpl;
class TreeParserVisitor;
struct DummyEndpointRecord;

namespace TreeParserVirtualDispatch
{
// All declaration references in this description are local to the current AST.
struct Call
{
	const clang::CXXRecordDecl *			receiver;
	const clang::CXXMethodDecl *			method;
	std::vector<const clang::CXXRecordDecl *>	declaringBasePath;
	const clang::CXXRecordDecl *			receiverOrigin;
	std::vector<const clang::CXXRecordDecl *>	receiverBasePath;
	bool						exactObject			= false;
	bool						duringConstructionOrDestruction	= false;
};

struct Target
{
	std::shared_ptr<DummyEndpointRecord>	endpoint;
	std::shared_ptr<OperationImpl>		operation;
};

std::optional<Call>				describeCall(const clang::CXXMemberCallExpr & expression);
std::vector<const clang::CXXMethodDecl *>	resolveInClass(const Call & call,
  const clang::CXXRecordDecl & candidate);
Target						prepareTarget(const clang::CXXMethodDecl & method, TreeParserVisitor & parser);
//
// The AST declarations are consumed at the end of each translation unit. Only
// owned identities and UML elements are used to complete the reserved calls.
//
class PendingCalls
{
	struct State;
	std::unique_ptr<State>	m_state;

public:
	PendingCalls();
	~PendingCalls();

	void	observeClass(const clang::CXXRecordDecl & record);
	void	reserve(const Call & call, std::shared_ptr<UML::Interactions::InteractionFragment> scope,
		  const clang::FullSourceLoc & location, TreeParserVisitor & parser);
	void	collectTranslationUnit(TreeParserVisitor & parser);
	void	clearTranslationUnit();
	void	complete();
};
}

#endif
