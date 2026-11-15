// Copyright (C) 2026 Jon S. Lindberg
// SPDX-License-Identifier: LGPL-3.0-or-later
#include "ExpressionNotation.h"
#include "TreeParser.h"
#include "TreeParserStatement.h"
#include "UMLImplementations.h"
#include <clang/Tooling/Tooling.h>
#include <iostream>
#include <vector>

int main()
{
	struct Case { std::string expression, plain, qualified; };
	const std::vector<Case> cases = {
		{"freeCall(a, b)", "freeCall(a, b)", "freeCall(a, b)"},
		{"a.member(b)", "member(b)", "Number::member(b)"},
		{"a + b", "a + b", "a + b"},
		{"a - b", "a - b", "a - b"},
		{"++a", "++a", "++a"},
		{"a++", "a++", "a++"},
		{"--a", "--a", "--a"},
		{"a--", "a--", "a--"},
		{"!a", "!a", "!a"},
		{"a(b, b)", "a(b, b)", "a(b, b)"},
		{"a()", "a()", "a()"},
		{"a[b]", "a[b]", "a[b]"},
		{"a[b, b]", "a[b, b]", "a[b, b]"},
		{"s(b)", "s(b)", "s(b)"},
		{"a.member(a + b)", "member(a + b)", "Number::member(a + b)"},
		{"a[a.member(b)]", "a[member(b)]", "a[Number::member(b)]"},
		{"a(a.member(b), b)", "a(member(b), b)", "a(Number::member(b), b)"},
		{"a.operator+(b)", "operator+(b)", "Number::operator+(b)"},
		// Preserve existing literal text; these must not gain a call's closing parenthesis.
		{"12_cooked", "12_cooked", "12_cooked"},
		{"12_raw", "operator\"\"_raw ", "operator\"\"_raw "},
		{"12_templated", "operator\"\"_templated ", "operator\"\"_templated "},
	};
	std::string source = R"cpp(
struct Number {
    int member(int);
    int member(Number &);
    int operator+(Number &);
    Number & operator++();
    Number & operator++(int);
    Number & operator--();
    Number & operator--(int);
    bool operator!();
    int operator()();
    int operator()(Number &, Number &);
    int operator()(int, Number &);
    int operator[](Number &);
    int operator[](int);
    int operator[](Number &, Number &);
};
struct Static { static int operator()(Number &); };
int operator-(Number &, Number &);
int freeCall(Number &, Number &);
int operator""_cooked(unsigned long long);
int operator""_raw(const char *);
template<char...> int operator""_templated();
)cpp";
	for (unsigned i = 0; i < cases.size(); ++i)
		source += "void case_" + std::to_string(i) + "(Number &a, Number &b, Static &s) { " + cases[i].expression + "; }\n";
	auto ast = clang::tooling::buildASTFromCodeWithArgs(source, {"-std=c++23", "-Wno-unused-value"});
	if (!ast || ast->getDiagnostics().hasErrorOccurred()) return 1;
	UMLConfig config;
	TreeParserVisitor parser(config);
	parser.setContext(&ast->getASTContext());
	auto owner = std::make_shared<ClassImpl>();
	unsigned checked = 0;
	for (const auto * declaration : ast->getASTContext().getTranslationUnitDecl()->decls())
	{
		const auto * function = clang::dyn_cast<clang::FunctionDecl>(declaration);
		if (!function || !function->getNameAsString().starts_with("case_")) continue;
		const auto & test = cases.at(std::stoul(function->getNameAsString().substr(5)));
		const auto * body = clang::cast<clang::CompoundStmt>(function->getBody());
		const auto * expression = clang::cast<clang::Expr>(*body->body_begin());
		ExpressionText text;
		TreeParserStatement::buildExpression(owner, text, expression, &parser);
		auto notation = text.retain();
		if (notation->stringValue() != test.plain ||
		  notation->selectForm(ExpressionNotation::ReceiverQualified) != test.qualified)
		{
			std::cerr << test.expression << "\nExpected: " << test.plain << " | " << test.qualified
			  << "\nActual: " << notation->stringValue() << " | "
			  << notation->selectForm(ExpressionNotation::ReceiverQualified) << '\n';
			return 1;
		}
		++checked;
	}
	parser.endTranslationUnit();
	return checked == cases.size() ? 0 : 1;
}
