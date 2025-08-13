// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 
// Program:  PlantUML-Generation Plugin
// File:     Parser for clang tree objects
// Date:     20 July 2023
// Author:   J. S. Lindberg
// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 
#ifndef TREEPARSER_H
#define TREEPARSER_H

#include <string>
#include <vector>
#include <map>
#include <tuple>
#include <memory>

#include <CommonStructureEnumerations.h>
#include <InteractionsEnumerations.h>

#include <clang/AST/ASTConsumer.h>		// for ASTConsumer
#include <clang/AST/RecursiveASTVisitor.h>	// for RecursiveASTVisitor
#include <clang/Frontend/CompilerInstance.h>	// for FrontendAction
#include <clang/Frontend/FrontendActions.h>	// for FrontendAction
#include <clang/Tooling/Tooling.h>		// for ClangTool
#include <clang/AST/Comment.h>			// for Comment and FullComment
#include <clang/Lex/Preprocessor.h>		// for Preprocessor
#include <clang/Lex/PreprocessorOptions.h>	// for Preprocessor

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

class PackageImpl;
class ClassImpl;
class TemplateSignatureImpl;
class OperationImpl;
class TemplateBindingImpl;
class TemplateParameterSubstitutionImpl;
class GeneralizationImpl;
class CombinedFragmentImpl;
class InteractionImpl;
class TypedefStringExpression;

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

class TreeParserVisitor : public clang::RecursiveASTVisitor<TreeParserVisitor>
{
private:
	typedef std::tuple<std::string,	// fully-qualified name
	  std::vector<std::string>,	// Fully-qualified name parts
	  std::shared_ptr<UML::CommonStructure::Namespace>>						NamespaceTuple;
	typedef std::vector<std::shared_ptr<NamespaceTuple>>						NamespaceList;
	NamespaceList											m_namespaces;

	typedef std::tuple<std::string,	// fully-qualified name
	  std::vector<std::string>,	// fully-qualified name parts
	  std::shared_ptr<ClassImpl>>									ClassTuple;
	typedef std::vector<std::shared_ptr<ClassTuple>>						ClassList;
	ClassList											m_classList;
	unsigned											anonymousClassCount = 0;

	//
	// Rather than doing a two-step processing of the classes where we create all of the operations then
	// go back and create all of the interactions inside of the operations we parse all at once and create
	// dummy behavior-lifeline connections for the endpoints.  This also works for the case where
	// we only know the interface of a class and not the method definitions.  When we go to create a
	// particular diagram we will look up the real class.  The class lookup will tolerate artificial utility
	// classes like one for containing predefined functions.
	//
	typedef std::tuple<std::string, // fully-qualified name
	  std::shared_ptr<UML::Interactions::Interaction>>						DummyEndpointTuple;
	std::vector<std::shared_ptr<DummyEndpointTuple>>						m_dummyEndpoints;

	std::multimap<std::string,
	  std::pair<std::shared_ptr<ClassImpl>, std::shared_ptr<UML::Packages::Stereotype>>>		m_pendingFriends;

	clang::ASTContext *										m_context;
	clang::Preprocessor *										m_preprocessor;

	std::set<clang::FileID>										m_commentedFiles;
	std::map<std::tuple<std::string, unsigned, unsigned, unsigned, unsigned>, std::string>		m_comments;
	std::set<std::string>										m_cachedIgnoredMacros;

	std::vector<std::tuple<std::string /* fully qualified name */, std::shared_ptr<GeneralizationImpl>>>
													m_unresolvedGeneralizations;
public:
	explicit TreeParserVisitor(void);

	virtual void						setContext(clang::ASTContext * context);
	virtual void						setPreprocessor(clang::Preprocessor * preprocessor);

	bool							VisitNamespaceDecl(clang::NamespaceDecl * declaration);
	bool							VisitCXXRecordDecl(clang::CXXRecordDecl * declaration);
	bool							VisitFunctionDecl(clang::FunctionDecl * functionDecl);
	virtual void						extractConfigurationFromComments(clang::Decl* declaration);

	virtual void						listNamespaces(void) const;

	virtual void								resolveGeneralizations(void);
	virtual std::vector<std::shared_ptr<UML::CommonStructure::Namespace>>	getNamespaces(void) const;
	virtual std::vector<std::shared_ptr<UML::StructuredClassifiers::Class>>	getClasses(void) const;
protected:
	virtual std::vector<std::string>			buildNameStringVector(const std::string & qualifiedName) const;
	virtual void						initializeClassOwnership(std::shared_ptr<ClassImpl> newClass,
								  const std::vector<std::string> & fqn,
								  bool imagineLocation = false);
	virtual std::shared_ptr<UML::CommonStructure::Namespace>
	  findContainingNamespace(const std::vector<std::string> & fullyQualifiedName);
	virtual std::shared_ptr<UML::StructuredClassifiers::Class>
	  findContainingClass(const std::vector<std::string> & fullyQualifiedName);
	virtual std::shared_ptr<UML::CommonStructure::Namespace> findNamespace(const std::string & fullyQualifiedName) const;
	virtual std::shared_ptr<UML::Packages::Package>		getGlobalNamespace(void);
	virtual std::shared_ptr<UML::Packages::Package>		getGlobalNamespace(void) const;
	virtual std::shared_ptr<UML::CommonStructure::Comment>
	  getLocationComment(const std::shared_ptr<UML::CommonStructure::Element> element);
	virtual std::shared_ptr<UML::CommonStructure::Comment>
	  getLocationComment(const std::shared_ptr<const UML::CommonStructure::Element> element) const;
	virtual std::shared_ptr<UML::CommonStructure::Comment>
	  getTypedefComment(const std::shared_ptr<UML::CommonStructure::Element> element);
	virtual bool appendLocationCommentOnce(std::shared_ptr<UML::CommonStructure::Element> element,
	  const clang::FullSourceLoc & fullLocation, const std::string & label);
	virtual void mergeTypedefComment(std::shared_ptr<ClassTuple> tdClass, clang::TypedefNameDecl * declaration);
	virtual void mergeTypedefComment(std::shared_ptr<UML::Classification::Classifier> c, const std::string & tdString,
	  bool isDirect);
	virtual bool						ignoreMacroContent(clang::SourceRange sourceRange);

	virtual std::string					getPseudoQualifiedName(const clang::NamedDecl * decl) const;
	virtual std::string					getLiteralText(const clang::Expr * literal) const;
	virtual void						listNamespaces
								  (std::shared_ptr<const UML::CommonStructure::Namespace> package,
								  unsigned indents) const;

	virtual void						addGeneralizations
								  (std::shared_ptr<ClassImpl> newClass,
								  clang::CXXRecordDecl * declaration);
	virtual void						makeGeneralization
								  (std::shared_ptr<ClassImpl> newClass,
								  std::shared_ptr<ClassImpl> baseClass,
								  UML::CommonStructure::VisibilityKind visibility,
								  bool isVirtual);

	virtual void						addTemplateParameters
								  (std::shared_ptr<UML::StructuredClassifiers::Class> newClass,
								  clang::ClassTemplateDecl * declaration) const;
	virtual void						addTemplateParameters(std::shared_ptr<OperationImpl> op,
								  clang::FunctionTemplateDecl * declaration) const;
	virtual void						addTemplateArguments(std::shared_ptr<OperationImpl> op,
								  const clang::TemplateArgumentList * arguments);
	virtual void						addTemplateArguments
								  (std::shared_ptr<UML::Interactions::Interaction> op,
								  const clang::TemplateArgumentList * arguments);

	virtual void						addFriends
								  (std::shared_ptr<ClassImpl> newClass,
								  clang::CXXRecordDecl * declaration);

	virtual void						addDependencyToClass
								  (std::shared_ptr<UML::CommonStructure::Type> containerType,
								  std::shared_ptr<UML::CommonStructure::Type> dependentType,
								  std::shared_ptr<UML::Packages::Stereotype> stereotype = nullptr);

	virtual void						addAttributes
								  (std::shared_ptr<ClassImpl> newClass,
								  clang::CXXRecordDecl * declaration);

	virtual void						addOperations
								  (std::shared_ptr<ClassImpl> newClass,
								  clang::CXXRecordDecl * declaration);

	virtual void						recordComment(const std::string & filename,
								  unsigned startLineNumber,
								  unsigned startColumnNumber,
								  unsigned endLineNumber,
								  unsigned endColumnNumber,
								  const std::string & comment);

	virtual void						addHeaderComment
								  (std::shared_ptr<UML::CommonStructure::Element> element,
								  const clang::FullSourceLoc & fullLocation);

	virtual void						addLabelComment
								  (std::shared_ptr<UML::CommonStructure::Element> element,
								  const char * name);

	virtual void						addGotoComment
								  (std::shared_ptr<UML::CommonStructure::Element> element,
								  const char * name);

	virtual void						addAttributeComment
								  (std::shared_ptr<UML::CommonStructure::Element> element,
								  llvm::ArrayRef<const clang::Attr *> attributes);

	//
	// Once oldFriend has been parsed add it as a friend to all of the classes attached to that name in the pending friend list.
	//
	virtual void						addPendingFriends(std::shared_ptr<ClassTuple> oldFriend);
	//
	// Find the previously defined class during parsing given the Type.
	// These functions do only the abbreviated parsing of QualType and Type necessary to find the types that can be class bases.
	//
	virtual std::tuple<std::shared_ptr<ClassImpl>, std::string>
								getClassFromType(const clang::QualType & type);

	virtual std::shared_ptr<ClassTuple>			findClass(const std::string & fullyQualifiedName);
	//
	// Make up a fake class for places where a template parameter is used in the place of an actual class definition.
	// The referenced class may be substituted later with an actual class.
	// The imagined class wili exist in the namespace of the class that uses the template parameter, and normally
	// be just a name with no members defined.
	//
	virtual void						imagineClass(std::shared_ptr<ClassTuple> imaginedClass);

	virtual UML::CommonStructure::VisibilityKind	getVisibilityFromAccessSpecifier(clang::AccessSpecifier aSpec) const;

	virtual std::tuple<const std::string, clang::CXXRecordDecl *>
							decipherNestedNameSpecifier(const clang::NestedNameSpecifier * nnSpec)const;
	virtual std::string				extractNestedName(clang::NestedNameSpecifier * qualifier);

	virtual const std::string			getTypeQualifiedName(const clang::TemplateSpecializationType * type) const;
	virtual clang::CXXRecordDecl *			getTypeDeclaration(const clang::TemplateSpecializationType * type) const;

	virtual std::tuple<std::shared_ptr<UML::CommonStructure::Type>, std::string, std::string>
							buildType(const clang::QualType & qType,
							  std::shared_ptr<UML::CommonStructure::Type> containerType);
	virtual const std::string &			buildQualifierString(const clang::QualType & qType) const;
	virtual std::shared_ptr<UML::CommonStructure::Type>	makeSimpleType(const std::string & typeName) const;
	virtual std::tuple<std::string, bool>		getArraySize(const clang::ArrayType * arrayType) const;
	virtual std::shared_ptr<ClassTuple>		mergeAliasIntoType(std::string alias,
							  std::shared_ptr<UML::CommonStructure::Type> type,
							  clang::TypedefNameDecl * declaration);

	virtual std::tuple<std::shared_ptr<UML::CommonStructure::Type>, std::string>
	  getTemplateFromName(const clang::TemplateName & templateName);
	virtual std::shared_ptr<UML::CommonStructure::Type>
	  makeTemplateInstantiation(std::shared_ptr<UML::CommonStructure::Type> baseTemplate,
	  const clang::TemplateSpecializationType * tsType);
	virtual std::shared_ptr<UML::CommonStructure::TemplateParameter>
	  findTemplateParameter(std::shared_ptr<UML::CommonStructure::TemplateSignature> signature,
	  const std::string & parameterName);
	virtual void
	  unpackTemplateArguments(std::shared_ptr<UML::CommonStructure::TemplateableElement> baseTemplate,
	  std::shared_ptr<TemplateBindingImpl> binding,
	  const clang::ArrayRef<clang::TemplateArgument> & args);
	virtual const clang::TemplateArgumentList *	getClassTemplateArguments(const clang::CXXRecordDecl * c);
	virtual void
	  setTemplateArgument(std::shared_ptr<UML::CommonStructure::TemplateableElement> baseTemplate,
	  std::shared_ptr<TemplateBindingImpl> binding,
	  std::shared_ptr<TemplateParameterSubstitutionImpl> parameter,
	  const clang::TemplateArgument & arg);
	virtual std::string computeBuiltinTypeName(const clang::BuiltinType * builtinType) const;

	virtual void					buildFunctionBody
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  const clang::FunctionDecl * functionDecl);
	virtual std::shared_ptr<OperationImpl>		buildOperation(const std::string & functionName,
							  std::shared_ptr<UML::CommonStructure::Type> resultType,
							  std::shared_ptr<UML::StructuredClassifiers::Class> parentClass,
							  const clang::FunctionDecl * functionDecl);
	virtual const std::string &			getBinaryOperatorString(clang::BinaryOperatorKind op) const;
	virtual const std::string &			getUnaryOperatorString(clang::UnaryOperatorKind op) const;
	virtual const std::string &			getOverloadedOperatorString(clang::OverloadedOperatorKind op) const;
	virtual std::string				getConstructorName(const clang::FunctionDecl * constructor) const;

	virtual std::shared_ptr<UML::Interactions::Interaction>
							buildFunctionFoundation
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function);
	virtual void					initializeInteraction
							  (std::shared_ptr<UML::Interactions::Interaction> interaction,
							  std::shared_ptr<UML::Interactions::Lifeline> lifeline);
	virtual void					initializeOperand(std::shared_ptr<UML::Interactions::CombinedFragment> cf,
							  std::shared_ptr<UML::Interactions::InteractionOperand> operand,
							  std::shared_ptr<InteractionImpl> interaction,
							  std::shared_ptr<InteractionImpl> interactionBody,
							  std::shared_ptr<UML::Interactions::Interaction> fragment);
	virtual void					appendFragment(std::shared_ptr<UML::Interactions::Interaction> compoundStmt,
							  std::shared_ptr<UML::Interactions::Interaction> newStmt,
							  std::shared_ptr<UML::Interactions::CombinedFragment> cf);
	virtual std::shared_ptr<UML::Interactions::BehaviorExecutionSpecification>
							getBehaviorSpecification
							  (std::shared_ptr<UML::Interactions::Interaction> compoundStmt);
	virtual std::shared_ptr<InteractionImpl> buildBlockStatement(UML::Interactions::InteractionOperatorKind interactionOperator,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const std::string & constraintString);
	virtual std::shared_ptr<DummyEndpointTuple>	findDummyClass(const clang::CXXRecordDecl * dummyClass,
							  const std::string & fullyQualifiedName);
	virtual void					appendFunctionCall
							  (std::shared_ptr<UML::Interactions::Interaction> compoundStmt,
							  std::shared_ptr<OperationImpl> operation,
							  std::shared_ptr<UML::Interactions::Lifeline> otherLifeline,
							  const clang::FullSourceLoc & callLocation,
							  UML::Interactions::MessageSort callType);

	virtual void					buildStatement
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::Stmt * compoundStatement);
	virtual void					buildExpression
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::Expr * expression);
	virtual std::stringstream &			buildExpression
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::Expr * expression);

	virtual void					buildDeclStmt
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::DeclStmt * declStatement);
	virtual void					buildNullStmt
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::NullStmt * nullStatement);
	virtual void					buildCompoundStmt
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::CompoundStmt * compoundStatement);
	virtual void					buildSwitchCase
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::SwitchCase * switchCaseStatement);
	virtual void					buildLabelStmt
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::LabelStmt * labelStatement);
	virtual void					buildAttributedStmt
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::AttributedStmt * attributedStatement);
	virtual void					buildIfStmt
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::IfStmt * ifStatement);
	virtual void					buildSwitchStmt
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::SwitchStmt * switchStatement);
	virtual void					buildWhileStmt
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::WhileStmt * whileStatement);
	virtual void					buildDoStmt
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::DoStmt * doStatement);
	virtual void					buildForStmt
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::ForStmt * forStatement);
	virtual void					buildCXXForRangeStmt
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::CXXForRangeStmt * cxxForRangeStatement);
	virtual void					buildGotoStmt
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::GotoStmt * gotoStatement);
	virtual void					buildIndirectGotoStmt
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::IndirectGotoStmt * indirectGotoStatement);
	virtual void					buildContinueStmt
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::ContinueStmt * continueStatement);
	virtual void					buildBreakStmt
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::BreakStmt * breakStatement);
	virtual void					buildReturnStmt
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::ReturnStmt * returnStatement);
	virtual void					buildCapturedStmt
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::CapturedStmt * capturedStatement);
	virtual void					buildCXXCatchStmt
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::CXXCatchStmt * cxxCatchStatement);
	virtual void					buildCXXTryStmt
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::CXXTryStmt * cxxTryStatement);
	virtual void					buildCoroutineBodyStmt
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::CoroutineBodyStmt * coroutineBodyStatement);
	virtual void					buildCoreturnStmt
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::CoreturnStmt * coreturnStatement);

	virtual void					buildCXXRewrittenBinaryOperator
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::CXXRewrittenBinaryOperator * cxxRewrittenBinaryOperator);
	virtual std::stringstream &			buildCXXRewrittenBinaryOperator
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::CXXRewrittenBinaryOperator * cxxRewrittenBinaryOperator);
	virtual void					buildCXXBoolLiteralExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::CXXBoolLiteralExpr * cxxBoolLiteralExpr);
	virtual std::stringstream &			buildCXXBoolLiteralExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::CXXBoolLiteralExpr * cxxBoolLiteralExpr);
	virtual void					buildCXXNullPtrLiteralExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::CXXNullPtrLiteralExpr * cxxNullPtrLiteralExpr);
	virtual std::stringstream &			buildCXXNullPtrLiteralExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::CXXNullPtrLiteralExpr * cxxNullPtrLiteralExpr);
	virtual void					buildCXXStdInitializerListExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::CXXStdInitializerListExpr * cxxStdInitializerListExpr);
	virtual std::stringstream &			buildCXXStdInitializerListExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::CXXStdInitializerListExpr * cxxStdInitializerListExpr);
	virtual void					buildCXXTypeidExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::CXXTypeidExpr * cxxTypeidExpr);
	virtual std::stringstream &			buildCXXTypeidExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::CXXTypeidExpr * cxxTypeidExpr);
	virtual void					buildCXXThisExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::CXXThisExpr * cxxThisExpr);
	virtual std::stringstream &			buildCXXThisExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::CXXThisExpr * cxxThisExpr);
	virtual void					buildCXXThrowExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::CXXThrowExpr * cxxThrowExpr);
	virtual std::stringstream &			buildCXXThrowExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::CXXThrowExpr * cxxThrowExpr);
	virtual void					buildCXXDefaultArgExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::CXXDefaultArgExpr * cxxDefaultArgExpr);
	virtual std::stringstream &			buildCXXDefaultArgExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::CXXDefaultArgExpr * cxxDefaultArgExpr);
	virtual void					buildCXXDefaultInitExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::CXXDefaultInitExpr * cxxDefaultInitExpr);
	virtual std::stringstream &			buildCXXDefaultInitExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::CXXDefaultInitExpr * cxxDefaultInitExpr);
	virtual void					buildCXXBindTemporaryExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::CXXBindTemporaryExpr * cxxBindTemporaryExpr);
	virtual std::stringstream &			buildCXXBindTemporaryExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::CXXBindTemporaryExpr * cxxBindTemporaryExpr);
	virtual void					buildCXXConstructExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::CXXConstructExpr * cxxConstructExpr);
	virtual std::stringstream &			buildCXXConstructExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::CXXConstructExpr * cxxConstructExpr);
	virtual void					buildCXXInheritedCtorInitExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::CXXInheritedCtorInitExpr * cxxInheritedCtorInitExpr);
	virtual std::stringstream &			buildCXXInheritedCtorInitExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::CXXInheritedCtorInitExpr * cxxInheritedCtorInitExpr);
	virtual void					buildLambdaExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::LambdaExpr * lambdaExpr);
	virtual std::stringstream &			buildLambdaExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::LambdaExpr * lambdaExpr);
	virtual void					buildCXXScalarValueInitExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::CXXScalarValueInitExpr * cxxScalarValueInitExpr);
	virtual std::stringstream &			buildCXXScalarValueInitExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::CXXScalarValueInitExpr * cxxScalarValueInitExpr);
	virtual void					buildCXXNewExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::CXXNewExpr * cxxNewExpr);
	virtual std::stringstream &			buildCXXNewExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::CXXNewExpr * cxxNewExpr);
	virtual void					buildCXXDeleteExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::CXXDeleteExpr * cxxDeleteExpr);
	virtual std::stringstream &			buildCXXDeleteExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::CXXDeleteExpr * cxxDeleteExpr);
	virtual void					buildCXXPseudoDestructorExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::CXXPseudoDestructorExpr * cxxPseudoDestructorExpr);
	virtual std::stringstream &			buildCXXPseudoDestructorExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::CXXPseudoDestructorExpr * cxxPseudoDestructorExpr);
	virtual void					buildTypeTraitExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::TypeTraitExpr * typeTraitExpr);
	virtual std::stringstream &			buildTypeTraitExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::TypeTraitExpr * typeTraitExpr);
	virtual void					buildArrayTypeTraitExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::ArrayTypeTraitExpr * arrayTypeTraitExpr);
	virtual std::stringstream &			buildArrayTypeTraitExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::ArrayTypeTraitExpr * arrayTypeTraitExpr);
	virtual void					buildExpressionTraitExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::ExpressionTraitExpr * expressionTraitExpr);
	virtual std::stringstream &			buildExpressionTraitExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::ExpressionTraitExpr * expressionTraitExpr);
	virtual void					buildOverloadExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::OverloadExpr * overloadExpr);
	virtual std::stringstream &			buildOverloadExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::OverloadExpr * overloadExpr);
	virtual void					buildDependentScopeDeclRefExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::DependentScopeDeclRefExpr * dependentScopeDeclRefExpr);
	virtual std::stringstream &			buildDependentScopeDeclRefExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::DependentScopeDeclRefExpr * dependentScopeDeclRefExpr);
	virtual void					buildCXXUnresolvedConstructExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::CXXUnresolvedConstructExpr * cxxUnresolvedConstructExpr);
	virtual std::stringstream &			buildCXXUnresolvedConstructExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::CXXUnresolvedConstructExpr * cxxUnresolvedConstructExpr);
	virtual void					buildCXXDependentScopeMemberExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::CXXDependentScopeMemberExpr * cxxDependentScopeMemberExpr);
	virtual std::stringstream &			buildCXXDependentScopeMemberExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::CXXDependentScopeMemberExpr * cxxDependentScopeMemberExpr);
	virtual void					buildCXXNoexceptExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::CXXNoexceptExpr * cxxNoexceptExpr);
	virtual std::stringstream &			buildCXXNoexceptExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::CXXNoexceptExpr * cxxNoexceptExpr);
	virtual void					buildPackExpansionExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::PackExpansionExpr * packExpansionExpr);
	virtual std::stringstream &			buildPackExpansionExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::PackExpansionExpr * packExpansionExpr);
	virtual void					buildSizeOfPackExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::SizeOfPackExpr * sizeOfPackExpr);
	virtual std::stringstream &			buildSizeOfPackExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::SizeOfPackExpr * sizeOfPackExpr);
	virtual void					buildSubstNonTypeTemplateParmExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::SubstNonTypeTemplateParmExpr * substNonTypeTemplateParmExpr);
	virtual std::stringstream &			buildSubstNonTypeTemplateParmExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::SubstNonTypeTemplateParmExpr * substNonTypeTemplateParmExpr);
	virtual void					buildSubstNonTypeTemplateParmPackExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::SubstNonTypeTemplateParmPackExpr *
							    substNonTypeTemplateParmPackExpr);
	virtual std::stringstream &			buildSubstNonTypeTemplateParmPackExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::SubstNonTypeTemplateParmPackExpr *
							    substNonTypeTemplateParmPackExpr);
	virtual void					buildFunctionParmPackExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::FunctionParmPackExpr * functionParmPackExpr);
	virtual std::stringstream &			buildFunctionParmPackExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::FunctionParmPackExpr * functionParmPackExpr);
	virtual void					buildMaterializeTemporaryExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::MaterializeTemporaryExpr * materializeTemporaryExpr);
	virtual std::stringstream &			buildMaterializeTemporaryExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::MaterializeTemporaryExpr * materializeTemporaryExpr);
	virtual void					buildCXXFoldExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::CXXFoldExpr * cxxFoldExpr);
	virtual std::stringstream &			buildCXXFoldExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::CXXFoldExpr * cxxFoldExpr);
	virtual void					buildCoroutineSuspendExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::CoroutineSuspendExpr * coroutineSuspendExpr);
	virtual std::stringstream &			buildCoroutineSuspendExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::CoroutineSuspendExpr * coroutineSuspendExpr);
	virtual void					buildDependentCoawaitExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::DependentCoawaitExpr * dependentCoawaitExpr);
	virtual std::stringstream &			buildDependentCoawaitExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::DependentCoawaitExpr * dependentCoawaitExpr);
	virtual void					buildFullExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::FullExpr * fullExpr);
	virtual std::stringstream &			buildFullExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::FullExpr * fullExpr);
	virtual void					buildOpaqueValueExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::OpaqueValueExpr * opaqueValueExpr);
	virtual std::stringstream &			buildOpaqueValueExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::OpaqueValueExpr * opaqueValueExpr);
	virtual void					buildDeclRefExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::DeclRefExpr * declRefExpr);
	virtual std::stringstream &			buildDeclRefExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::DeclRefExpr * declRefExpr);
	virtual void					buildIntegerLiteral
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::IntegerLiteral * integerLiteral);
	virtual std::stringstream &			buildIntegerLiteral
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::IntegerLiteral * integerLiteral);
	virtual void					buildFixedPointLiteral
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::FixedPointLiteral * fixedPointLiteral);
	virtual std::stringstream &			buildFixedPointLiteral
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::FixedPointLiteral * fixedPointLiteral);
	virtual void					buildCharacterLiteral
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::CharacterLiteral * characterLiteral);
	virtual std::stringstream &			buildCharacterLiteral
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::CharacterLiteral * characterLiteral);
	virtual void					buildFloatingLiteral
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::FloatingLiteral * floatingLiteral);
	virtual std::stringstream &			buildFloatingLiteral
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::FloatingLiteral * floatingLiteral);
	virtual void					buildImaginaryLiteral
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::ImaginaryLiteral * imaginaryLiteral);
	virtual std::stringstream &			buildImaginaryLiteral
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::ImaginaryLiteral * imaginaryLiteral);
	virtual void					buildStringLiteral
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::StringLiteral * stringLiteral);
	virtual std::stringstream &			buildStringLiteral
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::StringLiteral * stringLiteral);
	virtual void					buildPredefinedExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::PredefinedExpr * predefinedExpr);
	virtual std::stringstream &			buildPredefinedExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::PredefinedExpr * predefinedExpr);
	virtual void					buildParenExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::ParenExpr * parenExpr);
	virtual std::stringstream &			buildParenExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::ParenExpr * parenExpr);
	virtual void					buildUnaryOperator
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::UnaryOperator * unaryOperator);
	virtual std::stringstream &			buildUnaryOperator
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::UnaryOperator * unaryOperator);
	virtual void					buildOffsetOfExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::OffsetOfExpr * offsetOfExpr);
	virtual std::stringstream &			buildOffsetOfExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::OffsetOfExpr * offsetOfExpr);
	virtual void					buildUnaryExprOrTypeTraitExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::UnaryExprOrTypeTraitExpr * unaryExprOrTypeTraitExpr);
	virtual std::stringstream &			buildUnaryExprOrTypeTraitExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::UnaryExprOrTypeTraitExpr * unaryExprOrTypeTraitExpr);
	virtual void					buildArraySubscriptExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::ArraySubscriptExpr * arraySubscriptExpr);
	virtual std::stringstream &			buildArraySubscriptExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::ArraySubscriptExpr * arraySubscriptExpr);
	virtual void					buildMatrixSubscriptExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::MatrixSubscriptExpr * matrixSubscriptExpr);
	virtual std::stringstream &			buildMatrixSubscriptExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::MatrixSubscriptExpr * matrixSubscriptExpr);
	virtual void					buildCallExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::CallExpr * callExpr);
	virtual std::stringstream &			buildCallExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::CallExpr * callExpr);
	virtual void					buildMemberExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::MemberExpr * memberExpr);
	virtual std::stringstream &			buildMemberExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::MemberExpr * memberExpr);
	virtual void					buildCompoundLiteralExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::CompoundLiteralExpr * compoundLiteralExpr);
	virtual std::stringstream &			buildCompoundLiteralExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::CompoundLiteralExpr * compoundLiteralExpr);
	virtual void					buildCastExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::CastExpr * castExpr);
	virtual std::stringstream &			buildCastExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::CastExpr * castExpr);
	virtual void					buildBinaryOperator
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::BinaryOperator * binaryOperator);
	virtual std::stringstream &			buildBinaryOperator
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::BinaryOperator * binaryOperator);
	virtual void					buildConditionalOperator
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::ConditionalOperator * conditionalOperator);
	virtual std::stringstream &			buildConditionalOperator
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::ConditionalOperator * conditionalOperator);
	virtual void					buildBinaryConditionalOperator
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::BinaryConditionalOperator * binaryConditionalOperator);
	virtual std::stringstream &			buildBinaryConditionalOperator
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::BinaryConditionalOperator * binaryConditionalOperator);
	virtual void					buildAddrLabelExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::AddrLabelExpr * addrLabelExpr);
	virtual std::stringstream &			buildAddrLabelExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::AddrLabelExpr * addrLabelExpr);
	virtual void					buildStmtExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::StmtExpr * stmtExpr);
	virtual std::stringstream &			buildStmtExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::StmtExpr * stmtExpr);
	virtual void					buildShuffleVectorExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::ShuffleVectorExpr * shuffleVectorExpr);
	virtual std::stringstream &			buildShuffleVectorExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::ShuffleVectorExpr * shuffleVectorExpr);
	virtual void					buildConvertVectorExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::ConvertVectorExpr * convertVectorExpr);
	virtual std::stringstream &			buildConvertVectorExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::ConvertVectorExpr * convertVectorExpr);
	virtual void					buildChooseExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::ChooseExpr * chooseExpr);
	virtual std::stringstream &			buildChooseExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::ChooseExpr * chooseExpr);
	virtual void					buildGNUNullExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::GNUNullExpr * gNUNullExpr);
	virtual std::stringstream &			buildGNUNullExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::GNUNullExpr * gNUNullExpr);
	virtual void					buildVAArgExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::VAArgExpr * vAArgExpr);
	virtual std::stringstream &			buildVAArgExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::VAArgExpr * vAArgExpr);
	virtual void					buildSourceLocExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::SourceLocExpr * sourceLocExpr);
	virtual std::stringstream &			buildSourceLocExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::SourceLocExpr * sourceLocExpr);
	virtual void					buildInitListExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::InitListExpr * initListExpr);
	virtual std::stringstream &			buildInitListExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::InitListExpr * initListExpr);
	virtual void					buildDesignatedInitExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::DesignatedInitExpr * designatedInitExpr);
	virtual std::stringstream &			buildDesignatedInitExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::DesignatedInitExpr * designatedInitExpr);
	virtual void					buildNoInitExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::NoInitExpr * noInitExpr);
	virtual std::stringstream &			buildNoInitExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::NoInitExpr * noInitExpr);
	virtual void					buildDesignatedInitUpdateExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::DesignatedInitUpdateExpr * designatedInitUpdateExpr);
	virtual std::stringstream &			buildDesignatedInitUpdateExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::DesignatedInitUpdateExpr * designatedInitUpdateExpr);
	virtual void					buildArrayInitLoopExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::ArrayInitLoopExpr * arrayInitLoopExpr);
	virtual std::stringstream &			buildArrayInitLoopExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::ArrayInitLoopExpr * arrayInitLoopExpr);
	virtual void					buildArrayInitIndexExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::ArrayInitIndexExpr * arrayInitIndexExpr);
	virtual std::stringstream &			buildArrayInitIndexExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::ArrayInitIndexExpr * arrayInitIndexExpr);
	virtual void					buildImplicitValueInitExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::ImplicitValueInitExpr * implicitValueInitExpr);
	virtual std::stringstream &			buildImplicitValueInitExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::ImplicitValueInitExpr * implicitValueInitExpr);
	virtual void					buildParenListExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::ParenListExpr * parenListExpr);
	virtual std::stringstream &			buildParenListExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::ParenListExpr * parenListExpr);
	virtual void					buildGenericSelectionExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::GenericSelectionExpr * genericSelectionExpr);
	virtual std::stringstream &			buildGenericSelectionExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::GenericSelectionExpr * genericSelectionExpr);
	virtual void					buildExtVectorElementExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::ExtVectorElementExpr * extVectorElementExpr);
	virtual std::stringstream &			buildExtVectorElementExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::ExtVectorElementExpr * extVectorElementExpr);
	virtual void					buildBlockExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::BlockExpr * blockExpr);
	virtual std::stringstream &			buildBlockExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::BlockExpr * blockExpr);
	virtual void					buildAsTypeExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::AsTypeExpr * asTypeExpr);
	virtual std::stringstream &			buildAsTypeExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::AsTypeExpr * asTypeExpr);
	virtual void					buildPseudoObjectExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::PseudoObjectExpr * pseudoObjectExpr);
	virtual std::stringstream &			buildPseudoObjectExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::PseudoObjectExpr * pseudoObjectExpr);
	virtual void					buildAtomicExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::shared_ptr<OperationImpl> function,
							  std::shared_ptr<UML::Interactions::Interaction> fragment,
							  const clang::AtomicExpr * atomicExpr);
	virtual std::stringstream &			buildAtomicExpr
							  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
							  std::stringstream & sstream,
							  const clang::AtomicExpr * atomicExpr);
};

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

class TreeParserConsumer : public clang::ASTConsumer
{
public:
	explicit TreeParserConsumer(TreeParserVisitor * visitor, clang::ASTContext * context, clang::Preprocessor * preprocessor) :
	  m_visitor(visitor)
	{
		m_visitor->setContext(context);
		m_visitor->setPreprocessor(preprocessor);
	}

	virtual void	HandleTranslationUnit(clang::ASTContext & context)
	{
		//
		// This seems to work the same as
		//	m_visitor->TraverseDecl(context.getTranslationUnitDecl());
		// but maybe provides more "global" coverage of the AST?
		//
		m_visitor->TraverseAST(context);
		m_visitor->listNamespaces();
		m_visitor->setContext(nullptr);		//Reset because the ASTContext is no longer valid after returning from here.
		m_visitor->setPreprocessor(nullptr);	//Reset because the ASTContext is no longer valid after returning from here.
	}
private:
	TreeParserVisitor *	m_visitor;
};

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

extern void			setGlobalVisitor(TreeParserVisitor * visitor);
extern TreeParserVisitor *	getGlobalVisitor(void);

class TreeParserAction : public clang::ASTFrontendAction
{
public:
	virtual std::unique_ptr<clang::ASTConsumer> CreateASTConsumer(clang::CompilerInstance & compiler, llvm::StringRef inFile)
	{
		assert(getGlobalVisitor() && "No TreeParserVisitor provided to TreeParserAction.");

		return
		  std::make_unique<TreeParserConsumer>(getGlobalVisitor(), &compiler.getASTContext(), &compiler.getPreprocessor());
	}
};

#endif // TREEPARSER_H
