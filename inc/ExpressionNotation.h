// Copyright (C) 2026 Jon S. Lindberg
// SPDX-License-Identifier: LGPL-3.0-or-later
#ifndef EXPRESSIONNOTATION_H
#define EXPRESSIONNOTATION_H

#include <OpaqueExpression.h>
#include <Comment.h>
#include <DataType.h>
#include <algorithm>
#include <sstream>
#include <stdexcept>
#include <string_view>
#include <utility>

// Application notation, not an evaluated UML String. The inherited arrays are
// the only expression payload; each language identifies the body at that index.
class ExpressionNotation : public virtual UML::Values::OpaqueExpression
{
public:
	static constexpr std::string_view Unqualified = "cppuml.expr.unqualified";
	static constexpr std::string_view ReceiverQualified = "cppuml.expr.receiver-qualified";

	ExpressionNotation() = default;
	ExpressionNotation(const std::string & plain, const std::string & qualified)
	{
		setForm(Unqualified, plain);
		setForm(ReceiverQualified, qualified);
	}

	void setForm(std::string_view language, const std::string & text)
	{
		if (language.empty()) throw std::invalid_argument("Expression notation identifier is empty");
		auto languages = _language;
		auto bodies = _body;
		auto found = std::find(languages.begin(), languages.end(), language);
		if (found == languages.end())
		{
			languages.emplace_back(language);
			bodies.push_back(text);
		}
		else bodies[found - languages.begin()] = text;
		_language.swap(languages);
		_body.swap(bodies);
	}

	const std::string * findForm(std::string_view language) const
	{
		auto found = std::find(_language.begin(), _language.end(), language);
		return found == _language.end() ? nullptr : &_body[found - _language.begin()];
	}

	// Missing/unknown requested forms fall back to unqualified, then empty.
	// A present empty body is a valid form, not a request for fallback.
	const std::string & selectForm(std::string_view language) const
	{
		if (auto text = findForm(language)) return *text;
		if (auto text = findForm(Unqualified)) return *text;
		static const std::string empty;
		return empty;
	}

	void removeForm(std::string_view language)
	{
		auto found = std::find(_language.begin(), _language.end(), language);
		if (found == _language.end()) return;
		_body.erase(_body.begin() + (found - _language.begin()));
		_language.erase(found);
	}
	void clearForms() { _body.clear(); _language.clear(); }
	std::string stringValue() override { return selectForm(Unqualified); }

	// Single-array mutations cannot express a paired update. Reject them even
	// through an OpaqueExpression pointer; use the application API above.
	void addBody(const std::string &) override { rejectUnpairedMutation(); }
	void removeBody(const std::string &) override { rejectUnpairedMutation(); }
	void clearBody() override { rejectUnpairedMutation(); }
	void addLanguage(const std::string &) override { rejectUnpairedMutation(); }
	void removeLanguage(const std::string &) override { rejectUnpairedMutation(); }
	void clearLanguage() override { rejectUnpairedMutation(); }
private:
	[[noreturn]] static void rejectUnpairedMutation()
	{
		throw std::logic_error("Use ExpressionNotation paired form modifiers");
	}
};

// Translation-unit-local composition only. Every AST node is dispatched once;
// ordinary tokens go to both streams and children preserve both spellings.
class ExpressionText
{
	std::stringstream m_plain, m_qualified;
public:
	ExpressionText() = default;
	ExpressionText(const char * text) { *this << text; }
	ExpressionText(const std::string & text) { *this << text; }
	template <typename T> ExpressionText & operator<<(const T & token)
	{
		m_plain << token;
		m_qualified << token;
		return *this;
	}
	ExpressionText & operator<<(const ExpressionText & text)
	{
		m_plain << text.m_plain.str();
		m_qualified << text.m_qualified.str();
		return *this;
	}
	void appendReceiver(const std::string & receiver)
	{
		if (!receiver.empty()) m_qualified << receiver << "::";
	}
	std::shared_ptr<ExpressionNotation> retain() const
	{
		return std::make_shared<ExpressionNotation>(m_plain.str(), m_qualified.str());
	}
};

// Template substitutions require a ParameterableElement. Keep their expression
// in this application DataType wrapper, rather than flattening it into a name.
class ExpressionType : public virtual UML::SimpleClassifiers::DataType
{
	std::shared_ptr<ExpressionNotation> m_expression;
public:
	explicit ExpressionType(std::shared_ptr<ExpressionNotation> expression) : m_expression(std::move(expression))
	{
		if (!m_expression) throw std::invalid_argument("ExpressionType requires a notation");
	}
	const std::shared_ptr<ExpressionNotation> & getExpression() const { return m_expression; }
	const std::string & getName() const override { return m_expression->selectForm(ExpressionNotation::Unqualified); }
};

// Preserve existing generated-annotation placement and filtering. Source comment
// extraction is unaffected; only this generated annotation has alternate text.
class ExpressionComment : public virtual UML::CommonStructure::Comment
{
	std::shared_ptr<ExpressionNotation> m_expression;
public:
	explicit ExpressionComment(std::shared_ptr<ExpressionNotation> expression) : m_expression(std::move(expression))
	{
		if (!m_expression) throw std::invalid_argument("ExpressionComment requires a notation");
	}
	const std::shared_ptr<ExpressionNotation> & getExpression() const { return m_expression; }
	const std::string & getBody() const override { return m_expression->selectForm(ExpressionNotation::Unqualified); }
};

#endif
