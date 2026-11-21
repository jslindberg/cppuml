// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 
// Program:  PlantUML-Generation Plugin
// File:     Parser for clang tree objects
// Date:     20 July 2023
// Author:   J. S. Lindberg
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
#ifndef TREEPARSER_H
#define TREEPARSER_H

#include <TreeParserTypes.h>
#include <TreeParserVirtualDispatch.h>
#include <UMLConfig.h>
#include <NameIdentity.h>
#include <clang/Tooling/Tooling.h>

#include <string>
#include <vector>
#include <map>
#include <unordered_map>
#include <memory>
#include <sstream>

#include <clang/AST/ASTConsumer.h>		// for ASTConsumer
#include <clang/AST/RecursiveASTVisitor.h>	// for RecursiveASTVisitor
#include <clang/Frontend/CompilerInstance.h>	// for CompilerInstance
#include <clang/Frontend/FrontendActions.h>	// for ASTFrontendAction
#include <clang/Lex/Preprocessor.h>		// for Preprocessor

namespace UML
{
	namespace Packages
	{
		class Package;
		class Stereotype;
	}
	namespace SimpleClassifiers
	{
		class Interface;
		class DataType;
	}
	namespace StructuredClassifiers
	{
		class Class;
	}
	namespace CommonStructure
	{
		class Comment;
		class Namespace;
		class Element;
		class Type;
		class TemplateableElement;
		class TemplateParameter;
		class TemplateSignature;
	}
	namespace Classification
	{
		class Classifier;
		class Generalization;
	}
	namespace Interactions
	{
		class InteractionFragment;
		class Interaction;
		class BehaviorExecutionSpecification;
		class Lifeline;
		class CombinedFragment;
		class InteractionOperand;
	}
}

class ClassImpl;
class OperationImpl;
class StereotypeFriend;

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

class TreeParserVisitor : public clang::RecursiveASTVisitor<TreeParserVisitor>
{
private:
	UMLConfig & m_config;
	mutable LocalRecordOrdinalState m_recordOrdinals;
	NamespaceList											m_namespaces;
	ClassList											m_classList;
	unsigned											anonymousClassCount = 0;
	std::unordered_map<std::string, std::shared_ptr<NamespaceRecord>>				m_namespacesByQualifiedName;
	std::unordered_map<std::string, std::shared_ptr<ClassRecord>>					m_classesByQualifiedName;

	//
	// Rather than doing a two-step processing of the classes where we create all of the operations then
	// go back and create all of the interactions inside of the operations we parse all at once and create
	// dummy behavior-lifeline connections for the endpoints.  This also works for the case where
	// we only know the interface of a class and not the method definitions.  When we go to create a
	// particular diagram we will look up the real class.  The class lookup will tolerate artificial utility
	// classes like one for containing predefined functions.
	//
	std::vector<std::shared_ptr<DummyEndpointRecord>>						m_dummyEndpoints;
	std::unordered_map<std::string, std::shared_ptr<DummyEndpointRecord>>				m_dummyEndpointsByQualifiedName;

	std::multimap<std::string,
	  std::pair<std::shared_ptr<ClassImpl>, std::shared_ptr<UML::Packages::Stereotype>>>		m_pendingFriends;

	clang::ASTContext *										m_context = nullptr;
	clang::Preprocessor *										m_preprocessor = nullptr;
	clang::DiagnosticsEngine *									m_diagnosticsEngine = nullptr;
	unsigned											m_warningDiagnostic;
	unsigned											m_errorDiagnostic;

	std::set<clang::FileID>										m_commentedFiles;
	std::set<std::string>										m_cachedIgnoredMacros;

	std::vector<std::tuple<std::string /* fully qualified name */, std::shared_ptr<UML::Classification::Generalization>>>
													m_unresolvedGeneralizations;
	std::unordered_map<const clang::FunctionDecl *, std::shared_ptr<OperationImpl>>			m_operationsByCanonicalDecl;
	std::unordered_map<const ClassImpl *, std::unordered_map<std::string, std::shared_ptr<OperationImpl>>>
													m_operationsBySignature;

	TreeParserVirtualDispatch::PendingCalls							m_virtualCalls;

	std::shared_ptr<UML::Packages::Package>			ensureNamespaceChain(const std::vector<std::string> & nameParts,
								  const clang::FullSourceLoc & location);
	void							indexNamespaceRecord(std::shared_ptr<NamespaceRecord> namespaceRecord);
	void							indexClassRecord(std::shared_ptr<ClassRecord> classRecord);
public:
	explicit TreeParserVisitor(UMLConfig & config);
	UMLConfig & config() const { return m_config; }
	void endTranslationUnit();

	void reserveVirtualCall(const TreeParserVirtualDispatch::Call & call,
	  std::shared_ptr<UML::Interactions::InteractionFragment> scope, const clang::FullSourceLoc & location);
	void collectVirtualDispatchClasses() { m_virtualCalls.collectTranslationUnit(*this); }
	void completeVirtualCalls() { m_virtualCalls.complete(); }
	void ensureDeclarationContext(const clang::DeclContext * context);
	LocalRecordOrdinalState & recordOrdinals() const { return m_recordOrdinals; }

	//
	// Preserve the ASTContext used to initialize this AST Visitor.  Also serves as a flag of the Visitor's active status.
	//
	virtual void						setContext(clang::ASTContext * context);
	//
	// Retrieve the Visitor's ASTContext.
	//
	virtual clang::ASTContext *				getContext(void) const	{ return m_context; }
	//
	// Preserve the Preprocessor used to initialize this AST.
	//
	virtual void						setPreprocessor(clang::Preprocessor * preprocessor);
	//
	// Preserve the DiagnosticsEngine for interacting with Clang error reporting system.
	//
	virtual void						setDiagnosticsEngine(clang::DiagnosticsEngine * de);

	//
	// Visit functions implemented by this Visitor for accessing all of the parts of the AST that are of interest:
	//   NamespaceDecl:  Parses only namespaces.
	//   CXXRecordDecl:  Parses classes and structs, templates associated with those types and all of the dependent types
	//     that they use.
	//   FunctionDecl:  Parses both standalone and member functions.  Creates placeholder classes when necessary in the
	//     case where a method is encountered before the class definition.
	bool							VisitNamespaceDecl(clang::NamespaceDecl * declaration);
	bool							VisitCXXRecordDecl(clang::CXXRecordDecl * declaration);
	bool							VisitFunctionDecl(clang::FunctionDecl * functionDecl);
	//
	// Examine block comments adjacent to class and function definitions to extract configuration items from them.
	// Store the configuration items in a configuration object associated with the class or function for later
	// use in the UMLExporter.
	//
	virtual void						extractConfigurationFromComments(clang::Decl* declaration);

	//
	// Print a list of all of the namespaces.
	//
	virtual void						listNamespaces(void) const;

	//
	// Some generalization relationships are encountered before the target's declaration is first found.
	// Placeholders for these target classes are placed in a temporary location.  This function is called
	// after all classes have been parsed and replaces the temporary references with references to the
	// complete class definitions.
	//
	virtual void								resolveGeneralizations(void);
	//
	// Build a vector of all of the namespaces found by the visitor.
	//
	virtual std::vector<std::shared_ptr<UML::CommonStructure::Namespace>>	getNamespaces(void) const;
	//
	// Build a vector of all of the classes found by the visitor.
	//
	virtual std::vector<std::shared_ptr<UML::StructuredClassifiers::Class>>	getClasses(void) const;
	//
	// Walk down the parts of the fully-qualified name starting with the global namespace until the
	// the namespace that owns the named element is found.  Always returns a Namespace; returns nullptr
	// if the owning namespace is actually a Class.  This function also includes code for managing
	// pseudo-namespaces employed by the AST to represent the namespaces of functions defined inside of
	// other functions.
	//
	virtual std::shared_ptr<UML::CommonStructure::Namespace>
	  findContainingNamespace(const std::vector<std::string> & fullyQualifiedName);
	//
	// Walk down the parts of the fully-qualified name starting with the global namespace until the
	// class owning the named element is found.  The expectation is that this function will always
	// be called after using findContainingNamespace to determine that the owner is not just a
	// Namespace.  This function always returns a Class.  It raises an assertion if a class is not
	// found.  This would normally only occur if the owner is a Namespace, and is the reason that
	// findContainingNamespace should be called first.
	//
	virtual std::shared_ptr<UML::StructuredClassifiers::Class>
	  findContainingClass(const std::vector<std::string> & fullyQualifiedName);
	//
	// If the target of a class's generalization has not been encountered yet, store it here until it can
	// be fixed with resolveGeneralizations after the visitor has finished traversing the AST.
	//
	virtual void						saveGeneralizationForLater(const std::string & baseClassName,
								  std::shared_ptr<UML::Classification::Generalization> generalization);
	//
	// If the target of a class's friend relationship has not been encountered yet, store it here until it can be
	// fixed with addPendingFriends after the visitor has finished parsing the class.
	//
	virtual void						insertPendingFriend(const std::string & frienClassName,
								  std::shared_ptr<ClassImpl> newClass,
								  std::shared_ptr<StereotypeFriend> friendStereotype);
	//
	// Find the named class in the list of classes stored in the visitor.  Adds an empty class to the list
	// if the requested class is not already present.
	//
	virtual std::shared_ptr<ClassRecord>			findClass(const std::string & fullyQualifiedName);
	//
	// Look up a previously created operation using the canonical declaration of the given function.
	//
	virtual std::shared_ptr<OperationImpl>			findOperationByDecl(const clang::FunctionDecl * functionDecl) const;
	//
	// Look up a previously created operation in the owningClass by normalized method signature.
	//
	virtual std::shared_ptr<OperationImpl>			findOperationBySignature(std::shared_ptr<ClassImpl> owningClass,
								  const std::string & signatureKey) const;
	//
	// Look up a previously created operation in the owningClass by the signature of the given function.
	//
	virtual std::shared_ptr<OperationImpl>			findOperationBySignature(std::shared_ptr<ClassImpl> owningClass,
								  const clang::FunctionDecl * functionDecl);
	//
	// Associate the canonical declaration of functionDecl with the given operation for later lookup.
	//
	virtual void						indexOperationDecl(const clang::FunctionDecl * functionDecl,
								  std::shared_ptr<OperationImpl> operation);
	// Look up the class-owned operation for a method selected by Clang.
	std::shared_ptr<OperationImpl>			findModeledMethod(const clang::CXXMethodDecl & method);
	//
	// Used by the statement parsing functions to make dummy references to utility classes.
	//
	std::shared_ptr<DummyEndpointRecord>			findDummyClass(const clang::CXXRecordDecl * dummyClass,
								  const std::string & fullyQualifiedName);

	//
	// Test if the given macro definition has previously been encountered.
	//
	virtual bool						isMacroCached(const std::string & name);
	//
	// Store a record that the named macro has already been encountered.
	//
	virtual void						cacheMacro(const std::string & name);
	//
	// Add the given class definition to the list maintained in the visitor.
	//
	virtual void						addClassTuple(std::shared_ptr<ClassRecord> newClass)
								{
									indexClassRecord(newClass);
								}
	//
	// Report errors and warnings via clang, only usable during visitation.
	//
	template <typename... Args> void			reportWarning(clang::SourceLocation & location, Args&&... args)
	{
		std::stringstream	messageContent;

		(messageContent << ... << std::forward<Args>(args));
		m_diagnosticsEngine->Report(location, m_warningDiagnostic) << messageContent.str();
	}

	template <typename... Args> void			reportError(clang::SourceLocation & location, Args&&... args)
	{
		std::stringstream	messageContent;

		(messageContent << ... << std::forward<Args>(args));
		m_diagnosticsEngine->Report(location, m_errorDiagnostic) << messageContent.str();
	}
protected:
	//
	// Perform a simple search for the namespace.
	//
	virtual std::shared_ptr<UML::CommonStructure::Namespace> findNamespace(const std::string & fullyQualifiedName) const;
	//
	// Return a reference to the global namespace.
	//
	virtual std::shared_ptr<UML::Packages::Package>		getGlobalNamespace(void);
	virtual std::shared_ptr<UML::Packages::Package>		getGlobalNamespace(void) const;
	//
	// Once oldFriend has been parsed add it as a friend to all of the classes attached to that name in the pending friend list.
	//
	virtual void						addPendingFriends(std::shared_ptr<ClassRecord> oldFriend);

	//
	// Recursive helper function for the zero-argument version of listNamespaces.
	//
	virtual void						listNamespaces
								  (std::shared_ptr<const UML::CommonStructure::Namespace> package,
								  unsigned indents) const;
};

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

class TreeParserConsumer : public clang::ASTConsumer
{
public:
	explicit TreeParserConsumer(TreeParserVisitor * visitor,
	  clang::ASTContext * context,
	  clang::Preprocessor * preprocessor,
	  clang::DiagnosticsEngine * de) :
	  m_visitor(visitor)
	{
		m_visitor->setContext(context);
		m_visitor->setPreprocessor(preprocessor);
		m_visitor->setDiagnosticsEngine(de);
	}

	virtual void	HandleTranslationUnit(clang::ASTContext & context)
	{
		//
		// This seems to work the same as
		//	m_visitor->TraverseDecl(context.getTranslationUnitDecl());
		// but maybe provides more "global" coverage of the AST?
		//
		m_visitor->TraverseAST(context);
		m_visitor->collectVirtualDispatchClasses();
		m_visitor->listNamespaces();
		m_visitor->setContext(nullptr);		//Reset because the ASTContext is no longer valid after returning from here.
		m_visitor->setPreprocessor(nullptr);	//Reset because the ASTContext is no longer valid after returning from here.
	}
private:
	TreeParserVisitor *	m_visitor;
};

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

class TreeParserAction : public clang::ASTFrontendAction
{
	TreeParserVisitor &	m_visitor;
public:
	explicit TreeParserAction(TreeParserVisitor & visitor) : m_visitor(visitor) {}
	void EndSourceFileAction() override { m_visitor.endTranslationUnit(); }
	std::unique_ptr<clang::ASTConsumer> CreateASTConsumer(clang::CompilerInstance & compiler, llvm::StringRef) override
	{
		return std::make_unique<TreeParserConsumer>(&m_visitor, &compiler.getASTContext(),
		  &compiler.getPreprocessor(), &compiler.getDiagnostics());
	}
};

class TreeParserActionFactory : public clang::tooling::FrontendActionFactory
{
	TreeParserVisitor &	m_visitor;
public:
	explicit TreeParserActionFactory(TreeParserVisitor & visitor) : m_visitor(visitor) {}
	std::unique_ptr<clang::FrontendAction> create() override
	{ return std::make_unique<TreeParserAction>(m_visitor); }
};

#endif // TREEPARSER_H
