// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 
// Program:  PlantUML-Generation Plugin
// File:     Class parsing functions
// Date:     23 August 2025
// Author:   J. S. Lindberg
// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 
#ifndef TREEPARSERCLASS_H
#define TREEPARSERCLASS_H

#include <TreeParserTypes.h>

#include <clang/AST/DeclBase.h>

#include <string>
#include <memory>

namespace UML
{
	namespace CommonStructure
	{
		class TemplateableElement;
		class Type;
	}

	namespace Interactions
	{
		class Interaction;
	}

	namespace Packages
	{
		class Stereotype;
	}

	namespace StructuredClassifiers
	{
		class Class;
	}
}

namespace clang
{
	class ClassTemplateDecl;
	class CXXRecordDecl;
	class Expr;
	class FunctionTemplateDecl;
	class NestedNameSpecifier;
	class QualType;
	class TemplateArgument;
	class TemplateArgumentList;
	class TemplateSpecializationType;;
}

class ClassImpl;
class OperationImpl;
class TemplateBindingImpl;
class TemplateParameterSubstitutionImpl;
class TreeParserVisitor;

//
// Class Parsing
//
void	initializeClassOwnership(std::shared_ptr<ClassImpl> newClass,
	  const std::vector<std::string> & fqn,
	  TreeParserVisitor * treeParser,
	  bool imagineLocation = false);

void	addGeneralizations(std::shared_ptr<ClassImpl> newClass, clang::CXXRecordDecl * declaration, TreeParserVisitor * treeParser);

void	addTemplateParameters(std::shared_ptr<UML::StructuredClassifiers::Class> newClass, clang::ClassTemplateDecl * declaration);

void	addFriends(std::shared_ptr<ClassImpl> newClass, clang::CXXRecordDecl * declaration, TreeParserVisitor * treeParser);

void	addDependencyToClass(std::shared_ptr<UML::CommonStructure::Type> containerType,
	  std::shared_ptr<UML::CommonStructure::Type> dependentType,
	  std::shared_ptr<UML::Packages::Stereotype> stereotype = nullptr);

void	addAttributes(std::shared_ptr<ClassImpl> newClass, clang::CXXRecordDecl * declaration, TreeParserVisitor * treeParser);

void	addOperations(std::shared_ptr<ClassImpl> newClass, clang::CXXRecordDecl * declaration, TreeParserVisitor * treeParser);


#endif // TREEPARSERCLASS_H
