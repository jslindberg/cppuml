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
class PropertyImpl;
class TemplateBindingImpl;
class TemplateParameterImpl;
class TemplateParameterSubstitutionImpl;
class TreeParserVisitor;

//
// Class Parsing
//

//
// Use the supplied fully-qualified name to find the owner ot newClass and create appropriate ownership relationships
// between those two Elements.
//
void	initializeClassOwnership(std::shared_ptr<ClassImpl> newClass,
	  const std::vector<std::string> & fqn,
	  TreeParserVisitor * treeParser,
	  bool imagineLocation = false);

//
// Examine the declaration for all of the generalizations of newClass and generate appropriate relationships for them.
// Model C++ public/private/virtual inheritance using Stereotypes in the makeGeneralization subfunction.
//
void	addGeneralizations(std::shared_ptr<ClassImpl> newClass, clang::CXXRecordDecl * declaration, TreeParserVisitor * treeParser);

//
// Examine the declaration for template parameters of newClass.  If any are present, construct a TemplateSignature
// to hold them in newClass.
//
void	addTemplateParameters(std::shared_ptr<UML::CommonStructure::TemplateableElement> newClass,
	  clang::ClassTemplateDecl * declaration,
	  TreeParserVisitor * treeParser);

//
// Construct a Property representing a template parameter, preserving the kind of parameter and any available
// type/default metadata for later export.
//
std::shared_ptr<PropertyImpl>	buildTemplateParameterElement(const clang::NamedDecl * parameter,
	  std::shared_ptr<TemplateParameterImpl> umlTemplateParameter,
	  TreeParserVisitor * treeParser);

//
// Examine the declaration for various types of friend relationships of newClass.  Add these as dependencies of newClass
// with a friend Stereotype.
//
void	addFriends(std::shared_ptr<ClassImpl> newClass, clang::CXXRecordDecl * declaration, TreeParserVisitor * treeParser);

//
// Create a dependency relationship of containerType on dependentType.  Optionally provide a Stereotype identifying
// the type of dependency.  Most of these Stereotypes are used to describe relationships that are not explicitly
// described by UML, e.g., friendship or visibility of generalizations.
//
void	addDependencyToClass(std::shared_ptr<UML::CommonStructure::Type> containerType,
	  std::shared_ptr<UML::CommonStructure::Type> dependentType,
	  std::shared_ptr<UML::Packages::Stereotype> stereotype = nullptr,
	  const std::string & commentBody = "");

//
// Examine the declaration for attributes of newClass and attach.  Attributes are represented as Property objects with the
// isAttribute flag forced true.
//
void	addAttributes(std::shared_ptr<ClassImpl> newClass, clang::CXXRecordDecl * declaration, TreeParserVisitor * treeParser);

//
// Examine the declaration for operations of newClass and attach them.
//
void	addOperations(std::shared_ptr<ClassImpl> newClass, clang::CXXRecordDecl * declaration, TreeParserVisitor * treeParser);


#endif // TREEPARSERCLASS_H
