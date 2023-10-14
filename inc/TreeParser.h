// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 
// Program:  PlantUML-Generation Plugin
// File:     Parser for gcc tree objects
// Date:     20 July 2023
// Author:   J. S. Lindberg
// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 

#include <gcc-plugin.h>
#include <config.h>
#include <system.h>
#include <coretypes.h>
#include <tree.h>
#include <intl.h>
#include <cpplib.h>
#include <incpath.h>
#include <cp/cp-tree.h>

#include <string>
#include <vector>
#include <tuple>
#include <memory>

#include <CommonStructureEnumerations.h>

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
	}
}

class PackageImpl;
class ClassImpl;
class TemplateSignatureImpl;
class OperationImpl;

class TreeParser
{
private:
	typedef std::tuple<std::string,	// fully-qualified name
	  std::vector<std::string>,	// fully-qualified name parts
	  tree,				// Main Type Description
	  tree,				// Type Identifier, indicates template vs. plain type
	  std::shared_ptr<ClassImpl>>					ClassTuple;
	typedef std::vector<ClassTuple>					ClassList;
	ClassList							m_classList;
	ClassList							m_nonclassList;

	typedef std::tuple<std::string,	// fully-qualified name
	  std::vector<std::string>,	// Fully-qualified name parts
	  std::shared_ptr<UML::CommonStructure::Namespace>>		NamespaceTuple;
	typedef std::vector<NamespaceTuple>				NamespaceList;
	NamespaceList							m_namespaces;
	std::vector<std::shared_ptr<UML::SimpleClassifiers::DataType>>	m_basicTypes;
	std::vector<std::shared_ptr<UML::CommonStructure::Comment>>	m_comments;
	std::vector<std::shared_ptr<UML::Packages::Stereotype>>		m_stereotypes;
protected:
	virtual void					collectClassesAndNS(tree ns,
							  ClassList & classList,
							  std::shared_ptr<PackageImpl> nestingPackage);
	virtual std::shared_ptr<ClassImpl>		addTypeToClassList(tree predecl, tree type);
	virtual void					getSubtypes(const std::string & fullyQualifiedName,
							  const std::vector<std::string> & nameParts,
							  std::shared_ptr<ClassImpl> parentClass,
							  tree type);
	virtual std::string				buildNameString(const std::vector<std::string> & parts) const;
	virtual std::vector<std::string>		buildNameStringVector(tree decl) const;

	virtual void					translateClass(ClassTuple & classDesc);
	virtual void					listNamespaces
							  (std::shared_ptr<const UML::CommonStructure::Namespace> package,
							  unsigned indents) const;
	virtual std::shared_ptr<UML::CommonStructure::Namespace>	getNamespace
							  (std::vector<std::string>::const_iterator qualifiedName,
							  std::vector<std::string>::const_iterator end,
							  std::shared_ptr<UML::CommonStructure::Namespace> parentNamespace) const;
	virtual void					addGeneralizations(ClassTuple & classDesc);
	virtual void					addTemplateParameters(ClassTuple & classDesc);
	virtual void					addTemplateParameters(tree type, tree decl,
							  std::shared_ptr<OperationImpl> & op);
	virtual void					addTemplateParametersToSignature
							  (std::shared_ptr<TemplateSignatureImpl> templateSignature,
							  tree templateArgs);
	virtual void					addTemplateParameterToSignature
							  (std::shared_ptr<TemplateSignatureImpl> templateSignature,
							  tree templateParameter,
							  const std::string & prefix,
							  const std::string & suffix);
	virtual const ClassTuple &			getClassTuple(const std::string & fullyQualifiedName) const;
	virtual const std::string			getVisibilityString(tree accessCode) const;
	virtual void					addAttributes(ClassTuple & classDesc);
	virtual std::tuple<std::shared_ptr<UML::CommonStructure::Type>, std::string, std::string>
							buildType(tree type,
							  std::shared_ptr<UML::CommonStructure::Type> containerType);
	virtual std::tuple<std::string, bool>		getArraySize(tree type) const;
	virtual void					addDependencyToClass(
							  std::shared_ptr<UML::CommonStructure::Type> containerType,
							  std::shared_ptr<UML::CommonStructure::Type> dependentType);
	virtual void					addOperation(ClassTuple & classDesc);
	virtual void					addExpressions(tree decl, const std::string & indent);
	virtual UML::CommonStructure::VisibilityKind	getVisibility(tree visibleDecl) const;
public:
	TreeParser(void)		{}
	TreeParser(const TreeParser &)	= delete;

virtual void		collect(tree ns);
virtual void		print_decl(tree decl);
virtual void		print_class(tree type);
virtual std::string	decl_scope(tree decl);
	virtual void					collectClassesAndNS(tree ns);
	virtual void					listClasses(void) const;
	virtual void					listNamespaces(void) const;
	virtual std::shared_ptr<UML::Packages::Package>	getGlobalNamespace(void) const;
	//
	// @brief Finds most specific package of the class referred to by the given fully-qualified name.
	//
	virtual std::shared_ptr<UML::CommonStructure::Namespace> getNamespace(const std::vector<std::string> & qualifiedName) const;

	virtual void					translateClasses(void);
};
