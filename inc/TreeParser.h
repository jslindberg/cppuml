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
		class TemplateParameter;
		class TemplateSignature;
	}
	namespace Classification
	{
		class Classifier;
	}
}

class PackageImpl;
class ClassImpl;
class TemplateSignatureImpl;
class OperationImpl;
class TemplateBindingImpl;
class TemplateParameterSubstitutionImpl;
class GeneralizationImpl;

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

	std::multimap<std::string, std::shared_ptr<ClassImpl>>						m_pendingFriends;

	clang::ASTContext *										m_context;
	clang::Preprocessor *										m_preprocessor;

	std::map<std::tuple<std::string, unsigned, unsigned, unsigned, unsigned>, std::string>		m_comments;

	std::vector<std::tuple<std::string /* fully qualified name */, std::shared_ptr<GeneralizationImpl>>>
													m_unresolvedGeneralizations;
public:
	explicit TreeParserVisitor(void);

	virtual void						setContext(clang::ASTContext * context);
	virtual void						setPreprocessor(clang::Preprocessor * preprocessor);

	bool							VisitNamespaceDecl(clang::NamespaceDecl * declaration);
	bool							VisitCXXRecordDecl(clang::CXXRecordDecl * declaration);
	virtual void						extractConfigurationFromComments(clang::CXXRecordDecl* declaration);
#if (0)	// Maybe this will work in clang 19?
	void							Visit(const clang::comments::Comment *C,
								  const clang::comments::FullComment *FC);
	void							VisitTextComment(const clang::comments::Comment *C,
								  const clang::comments::FullComment *FC);
#endif

	virtual void						listNamespaces(void) const;

	virtual void								resolveGeneralizations(void);
	virtual std::vector<std::shared_ptr<UML::CommonStructure::Namespace>>	getNamespaces(void) const;
	virtual std::vector<std::shared_ptr<UML::StructuredClassifiers::Class>>	getClasses(void) const;
protected:
	virtual std::vector<std::string>			buildNameStringVector(const std::string & qualifiedName) const;
	virtual std::shared_ptr<UML::CommonStructure::Namespace> findContainingNamespace(const std::string & fullyQualifiedName)
	  const;
	virtual std::shared_ptr<UML::StructuredClassifiers::Class> findContainingClass(const std::string & fullyQualifiedName)
	  const;
	virtual std::shared_ptr<UML::CommonStructure::Namespace> findNamespace(const std::string & fullyQualifiedName) const;
	virtual std::shared_ptr<UML::Packages::Package>		getGlobalNamespace(void);
	virtual std::shared_ptr<UML::Packages::Package>		getGlobalNamespace(void) const;
	virtual std::shared_ptr<UML::CommonStructure::Comment>
	  getLocationComment(const std::shared_ptr<UML::CommonStructure::Element> element);
	virtual std::shared_ptr<UML::CommonStructure::Comment>
	  getLocationComment(const std::shared_ptr<const UML::CommonStructure::Element> element) const;
	virtual bool appendLocationCommentOnce(std::shared_ptr<UML::CommonStructure::Element> element,
	  const clang::FullSourceLoc & fullLocation, const std::string & label);
#if (0)	// See the comment at the definition of TreeParserVisitor::declIsDefedOut.
	virtual bool						declIsDefedOut(const clang::Decl * decl) const;
#endif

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
								  (std::shared_ptr<ClassImpl> newClass,
								  clang::ClassTemplateDecl * declaration);

	virtual void						addFriends
								  (std::shared_ptr<ClassImpl> newClass,
								  clang::CXXRecordDecl * declaration);

	virtual void						addDependencyToClass
								  (std::shared_ptr<UML::CommonStructure::Type> containerType,
								  std::shared_ptr<UML::CommonStructure::Type> dependentType);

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

	//
	// Once oldFriend has been parsed add it as a friend to all of the classes attached to that name in the pending friend list.
	//
	virtual void						addPendingFriends(std::shared_ptr<ClassTuple> oldFriend);
	//
	// Find the previously defined class during parsing given the Type.
	// These functions do only the abbreviated parsing of QualType and Type necessary to find the types that can be class bases.
	//
	virtual std::shared_ptr<ClassTuple>			getClassFromType(const clang::QualType & type);
	virtual std::shared_ptr<ClassTuple>			getClassFromType(const clang::Type * type);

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

	virtual const std::string			getTypeQualifiedName(const clang::TemplateSpecializationType * type) const;
	virtual clang::CXXRecordDecl *			getTypeDeclaration(const clang::TemplateSpecializationType * type) const;

	virtual std::tuple<std::shared_ptr<UML::CommonStructure::Type>, std::string, std::string>
							buildType(const clang::QualType & qType,
							  std::shared_ptr<UML::CommonStructure::Type> containerType);
	virtual const std::string &			buildQualifierString(const clang::QualType & qType) const;
	virtual std::shared_ptr<UML::CommonStructure::Type>	makeSimpleType(const std::string & typeName) const;
	virtual std::tuple<std::string, bool>		getArraySize(const clang::ArrayType * arrayType) const;

	virtual std::tuple<std::shared_ptr<UML::CommonStructure::Type>, std::string>
	  getTemplateFromName(const clang::TemplateName & templateName);
	virtual std::shared_ptr<UML::CommonStructure::Type>
	  makeTemplateInstantiation(std::shared_ptr<UML::CommonStructure::Type> baseTemplate,
	  const clang::TemplateSpecializationType * tsType);
	virtual std::shared_ptr<UML::CommonStructure::TemplateParameter>
	  findTemplateParameter(std::shared_ptr<UML::CommonStructure::TemplateSignature> signature,
	  const std::string & parameterName);
	virtual void
	  unpackTemplateArguments(std::shared_ptr<UML::Classification::Classifier> baseTemplate,
	  std::shared_ptr<TemplateBindingImpl> binding,
	  const clang::ArrayRef<clang::TemplateArgument> & args);
	virtual void				setTemplateArgument(std::shared_ptr<UML::Classification::Classifier> baseTemplate,
	  std::shared_ptr<TemplateBindingImpl> binding,
	  std::shared_ptr<TemplateParameterSubstitutionImpl> parameter,
	  const clang::TemplateArgument & arg);
	virtual std::string computeBuiltinTypeName(const clang::BuiltinType * builtinType) const;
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
#if (0) // See the comment at the definition of TreeParserVisitor::declIsDefedOut.
	bool BeginSourceFileAction(clang::CompilerInstance & compiler)
	{
		clang::Preprocessor &	pp(compiler.getPreprocessor());

		compiler.getPreprocessorOpts().DetailedRecord	= true;

		if (!pp.getPreprocessingRecord())
			pp.createPreprocessingRecord();

		return true;
	}
#endif

	// ---------TODO:  Have to do something with this???----------------------------------------------------------------V
	// Is the inFile the same as getTranslationUnitDecl???
	virtual std::unique_ptr<clang::ASTConsumer> CreateASTConsumer(clang::CompilerInstance & compiler, llvm::StringRef inFile)
	{
		assert(getGlobalVisitor() && "No TreeParserVisitor provided to TreeParserAction.");

		return
		  std::make_unique<TreeParserConsumer>(getGlobalVisitor(), &compiler.getASTContext(), &compiler.getPreprocessor());
	}
};

#endif // TREEPARSER_H
