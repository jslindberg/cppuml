// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 
// Program:  PlantUML-Generation Plugin
// File:     Parser for gcc tree objects
// Date:     20 July 2023
// Author:   J. S. Lindberg
// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 

#include "TreeParser.h"
#include "UMLConfig.h"
#include "UtilityFunctions.h"

#include <Package.h>
#include <Namespace.h>
#include <Stereotype.h>
#include <Interface.h>
#include <DataType.h>
#include <Type.h>
#include <Class.h>
#include <Generalization.h>
#include <Comment.h>
#include <Property.h>
#include <TemplateParameter.h>
#include <TemplateSignature.h>
#include <Property.h>
#include <Dependency.h>
#include <Operation.h>
#include <Parameter.h>
#include <Stereotype.h>
#include <TemplateBinding.h>
#include <TemplateParameterSubstitution.h>

#include <log4cxx/logger.h>
#include <log4cxx/basicconfigurator.h>
#include <log4cxx/logmanager.h>

#include <clang/AST/Comment.h>
#include <clang/AST/RawCommentList.h>
#include <clang/AST/RawCommentList.h>

#include <iostream>
#include <sstream>
#include <algorithm>
#include <iterator>
#include <cstdlib>
#include <limits>
#include <cassert>
#include <cstring>
#include <tuple>

using namespace log4cxx;

static auto getLogger(const std::string & name) -> LoggerPtr
{
	static struct log4cxx_initializer
	{
		log4cxx_initializer()
		{
			log4cxx::BasicConfigurator::configure();
			log4cxx::Logger::getRootLogger()->setAdditivity(false);
		}
		~log4cxx_initializer()
		{
			log4cxx::LogManager::shutdown();
		}

	} initAndShutdown;

	return name.empty() ? log4cxx::LogManager::getRootLogger() : log4cxx::LogManager::getLogger(name);
}

static LoggerPtr	logger(getLogger("TreeParser"));
//static LoggerPtr	logger(Logger::getLogger("TreeParser"));

// TODO:  Initialize basic type members.
class PackageImpl : public virtual UML::Packages::Package
{
public: 
	using UML::CommonStructure::Element::setOwner;
	using UML::Packages::Package::addNestedPackage;
	using UML::Packages::Package::addOwnedType;
};
class ClassImpl : public virtual UML::StructuredClassifiers::Class
{
public:
	using UML::CommonStructure::Element::setOwner;
	using UML::CommonStructure::NamedElement::setNamespaceKW;
	using UML::CommonStructure::NamedElement::addClientDependency;
	using UML::StructuredClassifiers::Class::addOwnedOperation;
};
class GeneralizationImpl : public virtual UML::Classification::Generalization
{
public:
};
class CommentImpl : public virtual UML::CommonStructure::Comment
{
public:
};
class TemplateSignatureImpl : public virtual UML::CommonStructure::TemplateSignature
{
public:
};
class TemplateParameterImpl : public virtual UML::CommonStructure::TemplateParameter
{
public:
};
class TypeImpl : public virtual UML::CommonStructure::Type
{
public:
	using UML::CommonStructure::NamedElement::addClientDependency;
};
class PropertyImpl : public virtual UML::Classification::Property
{
public:
};
class AttributeImpl : public virtual UML::Classification::Property
{
public:
	virtual bool	isAttribute(void) const	{ return true; }
	using UML::CommonStructure::MultiplicityElement::setLower;
	using UML::CommonStructure::MultiplicityElement::clearLower;
	using UML::CommonStructure::MultiplicityElement::setUpper;
	using UML::CommonStructure::MultiplicityElement::clearUpper;
};
class DependencyImpl : public virtual UML::CommonStructure::Dependency
{
public:
};
class OperationImpl : public virtual UML::Classification::Operation
{
public:
	using UML::Classification::Operation::setType;
	using UML::Classification::Operation::setLower;
	using UML::Classification::Operation::clearLower;
	using UML::Classification::Operation::setUpper;
	using UML::Classification::Operation::clearUpper;
};
class ParameterImpl : public virtual UML::Classification::Parameter
{
public:
};
class TemplateBindingImpl : public virtual UML::CommonStructure::TemplateBinding
{
public:
};
class TemplateParameterSubstitutionImpl : public virtual UML::CommonStructure::TemplateParameterSubstitution
{
public:
};
class DataTypeImpl : public virtual UML::SimpleClassifiers::DataType
{
public:
};

//
// TODO:  Move the Stereotypes to their own header.
//
class StereotypeVirtual : public UML::Packages::Stereotype {};
// Used for Generalizations and other concepts that are not NamedElements.
class StereotypeVisibility : public UML::Packages::Stereotype
{
public:
	StereotypeVisibility(UML::CommonStructure::VisibilityKind v) : m_visibility(v)	{}

	virtual UML::CommonStructure::VisibilityKind	getVisibility(void)		{ return m_visibility; }
private:
	UML::CommonStructure::VisibilityKind	m_visibility;
};
class StereotypeUnion : public UML::Packages::Stereotype {};

TreeParserVisitor::TreeParserVisitor(void)
{
	//
	// Ensure that the global namespace is the first one in the list of namespaces.
	//
	std::shared_ptr<PackageImpl>	newPackage(std::make_shared<PackageImpl>());
	std::vector<std::string>	nameParts;
	std::shared_ptr<NamespaceTuple>	namespaceTuple(new NamespaceTuple("", nameParts, newPackage));
	m_namespaces.push_back(namespaceTuple);
	newPackage->setName("");

	std::shared_ptr<CommentImpl>	locationComment(std::make_shared<CommentImpl>());

	std::stringstream		ss;

	ss << COMMENT_START << "\n" << "  <Global>";

	locationComment->setBody(ss.str());
	newPackage->addOwnedComment(locationComment);
	locationComment->addAnnotatedElement(newPackage);
}

void TreeParserVisitor::setContext(clang::ASTContext * context)
{
	m_context	= context;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Utilities
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

std::vector<std::string> TreeParserVisitor::buildNameStringVector(const std::string & qualifiedName) const
{
	std::vector<std::string>	parts;

	for (std::string::size_type startPos = 0, endPos = qualifiedName.find("::");
	  startPos != std::string::npos;
	  )
		if (endPos == std::string::npos)
		{
			parts.push_back(qualifiedName.substr(startPos, endPos));
			startPos	= endPos;
		}
		else
		{
			parts.push_back(qualifiedName.substr(startPos, endPos - startPos));
			startPos	= endPos + 2;
			endPos = qualifiedName.find("::", startPos);
		}

	return parts;
}

//
// Use of this function assumes for now that containing namespaces are always visited before their contents.
//
// Return the namespace identified by the next-to-last identifier in the fully qualified name.
//
std::shared_ptr<UML::CommonStructure::Namespace> TreeParserVisitor::findContainingNamespace(const std::string & fullyQualifiedName)
  const
{
	std::string::size_type	pos(fullyQualifiedName.rfind("::"));

	if (pos == std::string::npos)
		return getGlobalNamespace();

	std::string	parentName(fullyQualifiedName.substr(0, pos));

	for (const std::shared_ptr<NamespaceTuple> nst : m_namespaces)
		if (parentName == std::get<0>(*nst))
			return std::get<2>(*nst);

	return std::shared_ptr<UML::CommonStructure::Namespace>();	// Must be a containing class
}

std::shared_ptr<UML::StructuredClassifiers::Class> TreeParserVisitor::findContainingClass(const std::string & fullyQualifiedName)
  const
{
	std::string::size_type	pos(fullyQualifiedName.rfind("::"));

	if (pos == std::string::npos)
	{
		assert((false && "Attempted to find class in global namespace without first checking findContainingNamespace."));
	}

	std::string	parentName(fullyQualifiedName.substr(0, pos));

	//
	// This is a kludgy fix until processing of templated types is implemented.
	// It assumes that there is just one containing parameterized type and strips its template parameters.
	// Add -Wall -Wextra [-pedantic] to compile line, too.
	//
	pos	= parentName.find("<");

	if (pos != std::string::npos)
	{
		LOG4CXX_WARN(logger, "Stripping template parameters from containing class:  " << parentName);
		parentName	= parentName.substr(0, pos);
	}

	for (const std::shared_ptr<ClassTuple> cst : m_classList)
		if (parentName == std::get<0>(*cst))
			return std::get<2>(*cst);

	assert((false && "Containing class not found."));
}

std::shared_ptr<UML::CommonStructure::Namespace> TreeParserVisitor::findNamespace(const std::string & fullyQualifiedName) const
{
	for (const std::shared_ptr<NamespaceTuple> nst : m_namespaces)
		if (fullyQualifiedName == std::get<0>(*nst))
			return std::get<2>(*nst);

	return std::shared_ptr<UML::CommonStructure::Namespace>();
}

std::shared_ptr<UML::Packages::Package> TreeParserVisitor::getGlobalNamespace(void)
{
	return std::dynamic_pointer_cast<UML::Packages::Package>(std::get<2>(*m_namespaces[0]));
}

std::shared_ptr<UML::Packages::Package> TreeParserVisitor::getGlobalNamespace(void) const
{
	return std::dynamic_pointer_cast<UML::Packages::Package>(std::get<2>(*m_namespaces[0]));
}

std::shared_ptr<UML::CommonStructure::Comment>
  TreeParserVisitor::getLocationComment(const std::shared_ptr<UML::CommonStructure::Element> element)
{
	for (const std::shared_ptr<UML::CommonStructure::Comment> c : element->getOwnedComment())
		if (c->getBody().starts_with(COMMENT_START))
			return c;

	return std::shared_ptr<UML::CommonStructure::Comment>();
}

std::shared_ptr<UML::CommonStructure::Comment>
  TreeParserVisitor::getLocationComment(const std::shared_ptr<const UML::CommonStructure::Element> element) const
{
	for (const std::shared_ptr<UML::CommonStructure::Comment> c : element->getOwnedComment())
		if (c->getBody().starts_with(COMMENT_START))
			return c;

	return std::shared_ptr<UML::CommonStructure::Comment>();
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Utilities
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Comment Parsing
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#if (0) // Maybe this will work in clang 19?
void TreeParserVisitor::Visit(const clang::comments::Comment *C, const clang::comments::FullComment *FC)
{
	LOG4CXX_ERROR(logger, "Visit");
}

void TreeParserVisitor::VisitTextComment(const clang::comments::Comment *C, const clang::comments::FullComment *FC)
{
	LOG4CXX_ERROR(logger, "VisitTextComment");
}
#endif

//
// TODO:  The use of this function from VisitCXXRecordDecl is greatly redundant, but the "correct" approach
// using Visit(Comment*, FullComment*) or VisitTextComment(Comment *, FullComment *) does not work.
// The functions are never called.  Reinvestigate those functions when moving to clang 19.
//
void TreeParserVisitor::extractConfigurationFromComments(clang::CXXRecordDecl * declaration)
{
	clang::ASTContext &	localContext(declaration->getASTContext());

	// TODO:  Modify this function to only execute this block the first time that any FileID is encountered.
	if (const std::map<unsigned, clang::RawComment *> * rcl =
	  localContext.Comments.getCommentsInFile(m_context->getFullLoc(declaration->getBeginLoc()).getFileID()))
	{
		UMLConfig	config;

		for (const std::pair<unsigned, clang::RawComment *> & comment : *rcl)
		{
			clang::FullSourceLoc	fullLocation(m_context->getSourceManager().
			  getComposedLoc(m_context->getFullLoc(declaration->getBeginLoc()).getFileID(), comment.first),
			  m_context->getSourceManager());
			clang::FullSourceLoc	endLocation(m_context->getSourceManager().
			  getComposedLoc(m_context->getFullLoc(declaration->getEndLoc()).getFileID(), comment.first),
			  m_context->getSourceManager());
			clang::RawComment *	rc(comment.second);

			if (rc && !rc->isInvalid())
			{
				LOG4CXX_DEBUG(logger, "\tRaw Comment A (" << comment.first << " = " <<
				  // This is just the relative directory.
				  // ((fullLocation.getFileEntry() && fullLocation.getFileEntry()->getDir()) ? 
				  //   fullLocation.getFileEntry()->getDir()->getName().str() : "<unspecified>") << "/" <<
				  // This is the relative directory with the filename.
				  (fullLocation.getFileEntry() ? fullLocation.getFileEntry()->getName().str() : "<unspecified>") <<
				  ":" <<
				  // This pair of values appears to be the same in all examples I've encountered...
				  // fullLocation.getSpellingLineNumber() << ":" <<
				  // fullLocation.getSpellingColumnNumber() << " (" <<
				  // ...as this pair pf values.
				  fullLocation.getLineNumber() << ":" <<
				  fullLocation.getColumnNumber() << " to " <<
				  endLocation.getLineNumber() << ":" <<
				  endLocation.getColumnNumber() <<
				  "):  " << rc->getRawText(localContext.getSourceManager()).str());

				recordComment
				  (fullLocation.getFileEntry() ? fullLocation.getFileEntry()->getName().str() : "<unspecified>",
				  fullLocation.getLineNumber(),
				  fullLocation.getColumnNumber(),
				  endLocation.getLineNumber(),
				  endLocation.getColumnNumber(),
				  rc->getRawText(localContext.getSourceManager()).str());
				config.extractLocalFlags
				  (fullLocation.getFileEntry() ? fullLocation.getFileEntry()->getName().str() : "<unspecified>",
				  fullLocation.getLineNumber(),
				  fullLocation.getColumnNumber(),
				  endLocation.getLineNumber(),
				  endLocation.getColumnNumber(),
				  rc->getRawText(localContext.getSourceManager()).str());
			}
		}
	}

	//
	// None of these three approaches ever returns a complete comment.
	// Retaining for instructional purposes.
	//
#if (0)
	LOG4CXX_DEBUG(logger, "\t            -----------------------------------------------------------------------------");
	clang::RawComment * rc(localContext.getRawCommentForDeclNoCache(declaration));
	if (rc)
	{
		LOG4CXX_DEBUG(logger, "\tNamespace Comment:  " << rc->getBriefText(localContext));
		LOG4CXX_DEBUG(logger, "\tNamespace Comment:  " << rc->getRawText(localContext.getSourceManager()).str());
	}
	LOG4CXX_DEBUG(logger, "\t            -----------------------------------------------------------------------------");

	LOG4CXX_DEBUG(logger, "\t" << localContext.DeclRawComments.size() << " Raw Comments");
	for (const llvm::detail::DenseMapPair<const clang::Decl*, const clang::RawComment*> & rcPair : localContext.DeclRawComments)
	{
		LOG4CXX_DEBUG(logger, "\tRaw Comment B:  " << rcPair.second->getRawText(localContext.getSourceManager()).str());
	}
	LOG4CXX_DEBUG(logger, "\t            -----------------------------------------------------------------------------");

	LOG4CXX_DEBUG(logger, "\t" << localContext.ParsedComments.size() << " Full Comments");
	for (const llvm::detail::DenseMapPair<const clang::Decl *, clang::comments::FullComment *> & fcPair :
	  localContext.ParsedComments)
	{
		LOG4CXX_DEBUG(logger, "\tFull Comment:  " << fcPair.second);
	}
	LOG4CXX_DEBUG(logger, "\t            =============================================================================");
#endif
}

void TreeParserVisitor::recordComment(const std::string & filename,
  unsigned startLineNumber,
  unsigned startColumnNumber,
  unsigned endLineNumber,
  unsigned endColumnNumber,
  const std::string & comment)
{
	UMLConfig	config;

	if (!config.getElisionFlag())
	{
		m_comments[std::make_tuple(filename, startLineNumber, startColumnNumber, endLineNumber, endColumnNumber)] = comment;
	}

	std::istringstream	lines(comment);
	std::stringstream	cleanComment;
	bool			firstLine(true);

	for (std::string line; std::getline(lines, line); )
	{
		std::string::size_type	flagPos(line.find(config.getCommentFlag()));

		if (flagPos == std::string::npos)
		{
			cleanComment << (firstLine ? "" : "\n") << line;
			firstLine	= false;
		}
		else
		{
			std::string	elidedLine(line.substr(0, flagPos));

			if (elidedLine.find_first_not_of(" \t/*") != std::string::npos)
			{
				cleanComment << (firstLine ? "" : "\n") << elidedLine;
				firstLine	= false;
			}
		}
	}
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Comment Parsing
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Namespace Parsing
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


bool TreeParserVisitor::VisitNamespaceDecl(clang::NamespaceDecl * declaration)
{
	std::string	name(declaration->getNameAsString());
	std::string	fullyQualifiedName(declaration->getQualifiedNameAsString());

	LOG4CXX_DEBUG(logger, "Namespace " << name << " is " << fullyQualifiedName);

	if (!declaration->isOriginalNamespace())
	{
		std::shared_ptr<PackageImpl> existingPackage(dynamic_pointer_cast<PackageImpl>(findNamespace(fullyQualifiedName)));

		if (existingPackage)
		{
			appendLocationComment(existingPackage, m_context->getFullLoc(declaration->getBeginLoc()));
			return true;
		}
	}

	//
	// Ideally the parent namespaces of the current namespace could be discovered by simply walking up the
	// ladder of parent Decl/DeclContext/ASTContext structures referred to by declaration.  While this is
	// possible it is not simple.  NamedDecl::printNestedNameSpecifier is an example of how to do this at
	// https://clang.llvm.org/doxygen/Decl_8cpp_source.html line 1717.  Reproducing that complexity here
	// also runs the high risk of becoming obsolete with changes to the AST, so this implementation lets
	// NamedDecl do the hard work and deconstructs the qualified name to find the desired parent contexts.
	//

	std::shared_ptr<PackageImpl>	newPackage(std::make_shared<PackageImpl>());
	std::vector<std::string>	nameParts(buildNameStringVector(fullyQualifiedName));
	std::shared_ptr<NamespaceTuple>	namespaceTuple(new NamespaceTuple(fullyQualifiedName, nameParts, newPackage));
	m_namespaces.push_back(namespaceTuple);
	newPackage->setName(name);

	std::shared_ptr<PackageImpl>
	  containingNS(std::dynamic_pointer_cast<PackageImpl>(findContainingNamespace(fullyQualifiedName)));

	if (containingNS)
	{
		newPackage->setNestingPackage(containingNS);
		newPackage->setOwner(containingNS);
		containingNS->addNestedPackage(newPackage);
	}
	else
	{
		//
		// Unexpectedly looking for a namespace contained in a class, which can't happen.
		//
		assert((false && "Containing namespace not found."));
	}

	appendLocationComment(newPackage, m_context->getFullLoc(declaration->getBeginLoc()));

	// put the newClass stuff from collectClassesAndNS in the VisitCXXRecordDecl function

	return true;
}

void TreeParserVisitor::listNamespaces(void) const
{
	if (!logger->isInfoEnabled() || m_namespaces.empty())
		return;

	for (const std::shared_ptr<NamespaceTuple> p : m_namespaces)
	{
		std::shared_ptr<UML::CommonStructure::Comment>	comment(getLocationComment(std::get<2>(*p)));

		LOG4CXX_INFO(logger, "Namespace:  " << std::get<2>(*p)->getName() << "\n" <<
		  (comment ? comment->getBody() : ""));
	}

	LOG4CXX_INFO(logger, "");

	listNamespaces(std::get<2>(*m_namespaces[0]), 0);
}

void TreeParserVisitor::listNamespaces(std::shared_ptr<const UML::CommonStructure::Namespace> package, unsigned indents) const
{
	std::stringstream	indentation;

	for (int i = 0; i < indents; i++)
		indentation << "\t";

	std::shared_ptr<UML::CommonStructure::Comment>	comment(getLocationComment(package));

	LOG4CXX_INFO(logger, indentation.str() << "Namespace:  " << package->getName() << "\n" <<
	  (comment ? comment->getBody() : ""));

	for (std::shared_ptr<const UML::CommonStructure::NamedElement> p : package->getOwnedMember())
		if (std::shared_ptr<const UML::CommonStructure::Namespace> ns =
		  std::dynamic_pointer_cast<const UML::CommonStructure::Namespace>(p))
			listNamespaces(ns, indents + 1);
}

std::vector<std::shared_ptr<UML::CommonStructure::Namespace>> TreeParserVisitor::getNamespaces(void) const
{
	std::vector<std::shared_ptr<UML::CommonStructure::Namespace>>	namespaces;

	namespaces.reserve(m_namespaces.size());

	for (const std::shared_ptr<NamespaceTuple> ns : m_namespaces)
		namespaces.emplace_back(std::get<2>(*ns));

	return namespaces;
}

std::vector<std::shared_ptr<UML::StructuredClassifiers::Class>> TreeParserVisitor::getClasses(void) const
{
	std::vector<std::shared_ptr<UML::StructuredClassifiers::Class>>	classes;

	classes.reserve(m_classList.size());

	for (const std::shared_ptr<ClassTuple> c : m_classList)
	{
		if (!std::get<2>(*c))
		{
			LOG4CXX_ERROR(logger, "NULL CLASS FOUND");
			continue;
		}
		classes.emplace_back(std::get<2>(*c));
	}

	return classes;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Namespace Parsing
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Class Parsing
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

bool TreeParserVisitor::VisitCXXRecordDecl(clang::CXXRecordDecl * declaration)
{
	if (!(declaration = declaration->getCanonicalDecl()))
		return true;

	extractConfigurationFromComments(declaration);

	std::string	name(declaration->getNameAsString());
	std::string	fullyQualifiedName(declaration->getQualifiedNameAsString());

	//
	// TODO:  Find a better way to deal with anonymous classes better here and in buildType.
	// Find a way to get them to go safely through the regular logic after this block.
	//
	if (name.empty())
	{
		LOG4CXX_WARN(logger, "Found anonymous Class " << fullyQualifiedName);

		std::shared_ptr<ClassTuple>	classTuple
		  (new ClassTuple(fullyQualifiedName, buildNameStringVector(fullyQualifiedName), std::make_shared<ClassImpl>()));
		std::get<2>(*classTuple)->setName("(anonymous)");
		m_classList.push_back(classTuple);

		return true;
	}

	std::shared_ptr<ClassTuple>	classTuple(findClass(fullyQualifiedName));

	LOG4CXX_DEBUG(logger, "Class " << name << " is " << fullyQualifiedName);

	//
	// If this class has already been parsed during the recursive elaboration of another class, then don't do it again.
	// TODO:  This currently treats all template instantiations as identical, so only the first, hopefully the actual
	// template definition, gets recorded here.  If the template instantiations are to be distinguished, the template
	// arguments will have to be captured here and used to distinguish the different instantiations.
	//
	if (std::get<2>(*classTuple))
		return true;

	clang::FullSourceLoc		fullLocation(m_context->getFullLoc(declaration->getBeginLoc()));
	std::shared_ptr<ClassImpl>	newClass(new ClassImpl);

// TODO:  Make use of ignoringImplicit?  Or analogous feature of CXXRecordDecl?
if (fullLocation.isValid())
	// TODO:  Use std::path in <filesystem> to canonicalize the path name.
	llvm::outs() << "Found declaration of " << declaration->getQualifiedNameAsString() << " at " <<
	  ((fullLocation.getFileEntry() && fullLocation.getFileEntry()->getDir()) ? 
	    fullLocation.getFileEntry()->getDir()->getName() : "<unspecified>") << "/" <<
	  (fullLocation.getFileEntry() ? fullLocation.getFileEntry()->getName() : "<unspecified>") << ":" <<
	  fullLocation.getSpellingLineNumber() << ":" <<
	  fullLocation.getSpellingColumnNumber() << " (" <<
	  fullLocation.getLineNumber() << ":" <<
	  fullLocation.getColumnNumber() << ")\n";
else
	llvm::outs() << "Found declaration of " << declaration->getQualifiedNameAsString() << " at unknown location\n";

	std::get<2>(*classTuple)	= newClass;
	newClass->setName(name);

	std::shared_ptr<PackageImpl>
	  containingNS(std::dynamic_pointer_cast<PackageImpl>(findContainingNamespace(fullyQualifiedName)));

	if (containingNS)
	{
		newClass->setOwner(containingNS);
		newClass->setNamespaceKW(containingNS);
		containingNS->addOwnedType(newClass);
	}
	else
	{
		std::shared_ptr<ClassImpl>
		  containingClass(std::dynamic_pointer_cast<ClassImpl>(findContainingClass(fullyQualifiedName)));

		if (containingClass)
		{
			newClass->setOwner(containingClass);
			newClass->setNamespaceKW(containingClass);
			containingClass->addNestedClassifier(newClass);
		}
	}

	if (declaration->isUnion())
		newClass->addStereotype(std::make_shared<StereotypeUnion>());

	appendLocationComment(newClass, m_context->getFullLoc(declaration->getBeginLoc()));
	addHeaderComment(newClass, m_context->getFullLoc(declaration->getBeginLoc()));
	UMLConfig().recordLocation(newClass,
	  m_context->getFullLoc(declaration->getBeginLoc()),
	  m_context->getFullLoc(declaration->getEndLoc()));
	addGeneralizations(newClass, declaration);
	addTemplateParameters(newClass, declaration->getDescribedClassTemplate());
	addPendingFriends(classTuple);
	addFriends(newClass, declaration);
	addAttributes(newClass, declaration);
	addOperations(newClass, declaration);

clang::RawComment * rc(declaration->getASTContext().getRawCommentForDeclNoCache(declaration));
if (rc)
{
LOG4CXX_DEBUG(logger, "\tClass Comment:  " << rc->getBriefText(declaration->getASTContext()));
LOG4CXX_DEBUG(logger, "\tClass Comment:  " << rc->getRawText(declaration->getASTContext().getSourceManager()).str());
}

	return true;
}

void TreeParserVisitor::addGeneralizations(std::shared_ptr<ClassImpl> newClass, clang::CXXRecordDecl * declaration)
{
	if (!declaration->hasDefinition())
	{
		// This class is only declared, i.e., a forward declaration only.
		// No base class data is available in this case.
		return;
	}

	LOG4CXX_DEBUG(logger, "\t\t" << declaration->getNumBases() << " base classes");

	for (const clang::CXXBaseSpecifier & base : declaration->bases())
	{
		const std::shared_ptr<ClassTuple>	baseClass(getClassFromType(base.getType()));
		UML::CommonStructure::VisibilityKind	visibility(getVisibilityFromAccessSpecifier(base.getAccessSpecifier()));
		bool					isVirtual(base.isVirtual());

		makeGeneralization(newClass, std::dynamic_pointer_cast<ClassImpl>(std::get<2>(*baseClass)), visibility, isVirtual);

		if (!std::get<2>(*baseClass))
			m_unresolvedGeneralizations.emplace_back(std::get<0>(*baseClass),
			  std::dynamic_pointer_cast<GeneralizationImpl>(newClass->getGeneralization().back()));
	}

#if (0)
	for (clang::CXXBaseSpecifier & base : declaration->vbases())
	{
		const std::shared_ptr<ClassTuple>	baseClass(getClassFromType(base.getType()));
		UML::CommonStructure::VisibilityKind	visibility(getVisibilityFromAccessSpecifier(base.getAccessSpecifier()));
		bool					isVirtual(base.isVirtual());

		makeGeneralization(newClass, std::dynamic_pointer_cast<ClassImpl>(std::get<2>(*baseClass)), visibility, isVirtual);
	}
#endif
}

void TreeParserVisitor::resolveGeneralizations(void)
{
	for (std::tuple<std::string, std::shared_ptr<GeneralizationImpl>> & unresolved : m_unresolvedGeneralizations)
		if (!std::get<1>(unresolved))
		{
			LOG4CXX_ERROR(logger, std::get<0>(unresolved) <<
			  " is somehow part of a generalization that is not a GeneralizationImpl.");
		}
		else
		{
			std::shared_ptr<ClassTuple>	c(findClass(std::get<0>(unresolved)));

			if (!std::get<2>(*c))
			{
				LOG4CXX_ERROR(logger, std::get<0>(unresolved) << " is still unresolved?!?!");
			}
			else
				std::get<1>(unresolved)->setGeneral(std::get<2>(*c));
		}
}

void TreeParserVisitor::makeGeneralization(std::shared_ptr<ClassImpl> newClass,
  std::shared_ptr<ClassImpl> baseClass,
  UML::CommonStructure::VisibilityKind visibility,
  bool isVirtual)
{
	std::shared_ptr<GeneralizationImpl>	newGeneralization(std::make_shared<GeneralizationImpl>());

	newGeneralization->setGeneral(baseClass);
	newGeneralization->setSpecific(newClass);
	newGeneralization->setIsSubstitutable(true);
	if (isVirtual)
		newGeneralization->addStereotype(std::make_shared<StereotypeVirtual>());
	newGeneralization->addStereotype(std::make_shared<StereotypeVisibility>(visibility));
	newClass->addGeneralization(newGeneralization);
}

std::shared_ptr<TreeParserVisitor::ClassTuple> TreeParserVisitor::findClass(const std::string & fullyQualifiedName)
{
	for (std::shared_ptr<ClassTuple> c : m_classList)
		if (std::get<0>(*c) == fullyQualifiedName)
			return c;

	std::shared_ptr<ClassTuple>	classTuple
	  (new ClassTuple(fullyQualifiedName, buildNameStringVector(fullyQualifiedName), std::shared_ptr<ClassImpl>()));
	m_classList.push_back(classTuple);

	return m_classList.back();
}

UML::CommonStructure::VisibilityKind TreeParserVisitor::getVisibilityFromAccessSpecifier(clang::AccessSpecifier aSpec) const
{
	switch(aSpec)
	{
	case clang::AS_protected:
		return UML::CommonStructure::PROTECTED;
	case clang::AS_private:
		return UML::CommonStructure::PRIVATE;
	// case clang::AS_public:
	// case clang::AS_none:
	default:
		return UML::CommonStructure::PUBLIC;
	}
}

std::tuple<const std::string, clang::CXXRecordDecl *>
  TreeParserVisitor::decipherNestedNameSpecifier(const clang::NestedNameSpecifier * nnSpec) const
{
	switch(nnSpec->getKind())
	{
	case clang::NestedNameSpecifier::Identifier:
		return std::make_tuple("Identifier", nullptr);
	case clang::NestedNameSpecifier::Namespace:
		return std::make_tuple("Namespace", nullptr);
	case clang::NestedNameSpecifier::NamespaceAlias:
		return std::make_tuple("NamespaceAlias", nullptr);
	case clang::NestedNameSpecifier::TypeSpec:
	case clang::NestedNameSpecifier::TypeSpecWithTemplate:
		switch(nnSpec->getAsType()->getTypeClass())
		{
		case clang::Type::TemplateSpecialization:
			return std::make_tuple
			  (getTypeQualifiedName(static_cast<const clang::TemplateSpecializationType *>(nnSpec->getAsType())),
			  getTypeDeclaration(static_cast<const clang::TemplateSpecializationType *>(nnSpec->getAsType())));
		case clang::Type::DependentTemplateSpecialization:
			return decipherNestedNameSpecifier
			  (static_cast<const clang::DependentTemplateSpecializationType *>(nnSpec->getAsType())->getQualifier());
		default:
			return std::make_tuple(std::string("TypeSpec ") + nnSpec->getAsType()->getTypeClassName(), nullptr);
		}
	case clang::NestedNameSpecifier::Global:
		return std::make_tuple("Global", nullptr);
	case clang::NestedNameSpecifier::Super:
		return std::make_tuple("Super", nullptr);
	}
}

const std::string TreeParserVisitor::getTypeQualifiedName(const clang::TemplateSpecializationType * type) const
{
	//
	// May need to eventually test type->isCurrentInstaniation() and do something different, also in getTypeDeclaration.
	//
	if (type->isTypeAlias())
	{
		switch(type->getAliasedType()->getTypeClass())
		{
		case clang::Type::TemplateSpecialization:
			return getTypeQualifiedName
			  (static_cast<const clang::TemplateSpecializationType *>(type->getAliasedType().getTypePtr()));
		case clang::Type::Elaborated:
		{
			auto	elaboratedType(static_cast<const clang::ElaboratedType *>(type->getAliasedType().getTypePtr()));

			switch(elaboratedType->getNamedType()->getTypeClass())
			{
			case clang::Type::TemplateSpecialization:
				return getTypeQualifiedName(static_cast<const clang::TemplateSpecializationType *>
				  (elaboratedType->getNamedType().getTypePtr()));
			default:
				LOG4CXX_DEBUG(logger, "C1 Elaborated " << "<unknown>" << " contains " <<
				  elaboratedType->getNamedType()->getTypeClassName());
				assert(false);
			}
		}
		default:
			LOG4CXX_DEBUG(logger, "C " << type->getAliasedType()->getTypeClassName());
			assert(false);
		}
	}
	else
	{
		const clang::TemplateDecl *	templateDecl(type->getTemplateName().getAsTemplateDecl());
		const clang::ClassTemplateDecl *templateClassDecl(dynamic_cast<const clang::ClassTemplateDecl *>(templateDecl));
		const clang::CXXRecordDecl *	templateClass(templateClassDecl ? templateClassDecl->getTemplatedDecl() : nullptr);

		//
		// This string needs to be copied for some reason.  It doesn't persist, even though the object returning it does(?).
		//
		return templateClass->getQualifiedNameAsString();
	}
}

clang::CXXRecordDecl * TreeParserVisitor::getTypeDeclaration(const clang::TemplateSpecializationType * type) const
{
	if (type->isTypeAlias())
	{
		switch(type->getAliasedType()->getTypeClass())
		{
		case clang::Type::TemplateSpecialization:
			return getTypeDeclaration
			  (static_cast<const clang::TemplateSpecializationType *>(type->getAliasedType().getTypePtr()));
		case clang::Type::Elaborated:
		{
			auto	elaboratedType(static_cast<const clang::ElaboratedType *>(type->getAliasedType().getTypePtr()));

			switch(elaboratedType->getNamedType()->getTypeClass())
			{
			case clang::Type::TemplateSpecialization:
				return getTypeDeclaration(static_cast<const clang::TemplateSpecializationType *>
				  (elaboratedType->getNamedType().getTypePtr()));
			default:
				LOG4CXX_DEBUG(logger, "D1 Elaborated " << "<unknown>" << " contains " <<
				  elaboratedType->getNamedType()->getTypeClassName());
				assert(false);
			}
		}
		default:
			LOG4CXX_DEBUG(logger, "D " << type->getAliasedType()->getTypeClassName());
			assert(false);
		}
	}
	else
	{
		const clang::TemplateDecl *	templateDecl(type->getTemplateName().getAsTemplateDecl());
		const clang::ClassTemplateDecl *templateClassDecl(dynamic_cast<const clang::ClassTemplateDecl *>(templateDecl));

		return templateClassDecl ? templateClassDecl->getTemplatedDecl() : nullptr;
	}
}

void TreeParserVisitor::addTemplateParameters(std::shared_ptr<ClassImpl> newClass, clang::ClassTemplateDecl * declaration)
{
	if (!declaration || !(declaration = declaration->getCanonicalDecl()))
		return;

	clang::TemplateParameterList *	parameterList(declaration->getTemplateParameters());

	if (!parameterList)
		return;

	std::shared_ptr<TemplateSignatureImpl>	templateSignature(std::make_shared<TemplateSignatureImpl>());

	newClass->setOwnedTemplateSignature(templateSignature);
	templateSignature->setTemplateKW(newClass);

	for (clang::NamedDecl * parameter : parameterList->asArray())
	{
		std::string				name(parameter->getNameAsString());

		LOG4CXX_DEBUG(logger, "\t\tTemplate Parameter:  " << name << " in " << newClass->getName());

		std::shared_ptr<TemplateParameterImpl>	umlTemplateParameter(std::make_shared<TemplateParameterImpl>());
		std::shared_ptr<PropertyImpl>		parameteredElement(std::make_shared<PropertyImpl>());

		parameteredElement->setName(!name.empty() ? name : "<anonymous>");
		umlTemplateParameter->setSignature(templateSignature);
		umlTemplateParameter->setOwnedParameteredElement(parameteredElement);
		templateSignature->addOwnedParameter(umlTemplateParameter);
	}
}

void TreeParserVisitor::addFriends(std::shared_ptr<ClassImpl> newClass, clang::CXXRecordDecl * declaration)
{
	if (!declaration->hasDefinition() || !declaration->hasFriends())
		return;

	for (clang::FriendDecl * frnd : declaration->friends())
	{
		if (clang::TypeSourceInfo * friendType = frnd->getFriendType())
		{
			//
			// These appear to be references to friend classes.
			//
			std::shared_ptr<ClassTuple>	friendClass(getClassFromType(friendType->getType()));

			LOG4CXX_DEBUG(logger, "\t\tFriend declaration with type " << std::get<0>(*friendClass));

			// TODO:  Add friend stereotype to dependency.
			if (std::get<2>(*friendClass))
				addDependencyToClass(newClass, std::get<2>(*friendClass));
			else
				m_pendingFriends.insert( { std::get<0>(*friendClass), newClass } );
		}
		else if (clang::NamedDecl * friendDecl = frnd->getFriendDecl())
		{
			//
			// These appear to be friend functions.
			// TODO:  Find friend functions' classes and show those as friends of a different kind.
			// TODO:  If friend functions are not in a class make a pseudoclass to contain them.
			//
			LOG4CXX_DEBUG(logger, "\t\tFriend declaration " << friendDecl->getNameAsString());
		}
		else if (frnd->getFriendTypeNumTemplateParameterLists() > 0)
		{
			assert(false && "Unexpected friend template parameter lists found.");
		}
		else
			assert(false && "Unexpectedly found friend declaration with no friend information.");
	}
}

void TreeParserVisitor::addDependencyToClass(std::shared_ptr<UML::CommonStructure::Type> containerType,
  std::shared_ptr<UML::CommonStructure::Type> dependentType)
{
	//
	// Exclude trivial self-dependency.
	//
	if (!containerType || containerType == dependentType)
		return;

	std::shared_ptr<DependencyImpl>	dependency(std::make_shared<DependencyImpl>());

	//
	// Exclude duplicate types.
	//
	for (const std::shared_ptr<UML::CommonStructure::Dependency> oldDep : containerType->getClientDependency())
		for (const std::shared_ptr<UML::CommonStructure::NamedElement> oldSupplier : oldDep->getSupplier())
			if (oldSupplier->getName() == dependentType->getName())
				return;

	dependency->addClient(containerType);
	dependency->addSupplier(dependentType);

	if (std::shared_ptr<ClassImpl> c = std::dynamic_pointer_cast<ClassImpl>(containerType))
		c->addClientDependency(dependency);
	else if (std::shared_ptr<TypeImpl> c = std::dynamic_pointer_cast<TypeImpl>(containerType))
		c->addClientDependency(dependency);
}

void TreeParserVisitor::addPendingFriends(std::shared_ptr<ClassTuple> oldFriend)
{
	auto	multimapRange(m_pendingFriends.equal_range(std::get<0>(*oldFriend)));

	for (std::multimap<std::string, std::shared_ptr<ClassImpl>>::iterator i=multimapRange.first; i!=multimapRange.second; i++)
	{
		LOG4CXX_DEBUG(logger, "\t\tRestoring " << std::get<0>(*oldFriend) << " as friend to " << i->second->getName());
		addDependencyToClass(i->second, std::get<2>(*oldFriend));
	}

	// TODO:  Add friend stereotype to dependency.
	m_pendingFriends.erase(multimapRange.first, multimapRange.second);
}

void TreeParserVisitor::addAttributes(std::shared_ptr<ClassImpl> newClass, clang::CXXRecordDecl * declaration)
{
	if (declaration->field_empty())
		return;

	for (clang::FieldDecl * attrDecl : declaration->fields())
	{
		attrDecl				= attrDecl->getCanonicalDecl();
		std::string				name(attrDecl->getNameAsString());
		UML::CommonStructure::VisibilityKind	visibility(getVisibilityFromAccessSpecifier(attrDecl->getAccess()));
		clang::QualType				fieldQualType(attrDecl->getType());
		auto [fieldType, fullTypeName, cardinality]	= buildType(fieldQualType, newClass);

		LOG4CXX_DEBUG(logger, "\t\tAdding attribute:  '" << name << "' : '" <<
		  fullTypeName << "' <" << cardinality << "> = " <<
		  fieldType.get());

		std::shared_ptr<AttributeImpl>	attribute(std::make_shared<AttributeImpl>());

		//
		// I don't think that we care about this...
		//
		// bool					isAnonymous(attrDecl->isAnonymousStructOrUnion());

		if (attrDecl->isMutable())
		{
			// TODO:  Add "mutable" to fullTypeName or class.
			// Add this as a stereotype.
		}

		if (attrDecl->isBitField())
		{
			// TODO:  Parse attrDecl->getBitWidth() expression to get bit field width.
		}

		// TODO:  Parse default value expression to assign Property's defaultValue.

		attribute->setName(name);

		if (fieldType)
		{
			attribute->setType(fieldType);
		}
		else
			attribute->setType(makeSimpleType("<anonymous_type>"));

		attribute->setVisibility(visibility);
		attribute->setClassKW(newClass);
		newClass->addOwnedAttributeRedefined(attribute);
		attribute->setLower(cardinality == "*" ? 0 : 1);
		attribute->setUpper
		  (cardinality == "*" ? std::numeric_limits<unsigned>::max() : std::atoi(cardinality.c_str()));
	}
}

void TreeParserVisitor::addOperations(std::shared_ptr<ClassImpl> newClass, clang::CXXRecordDecl * declaration)
{
	//
	// Go back to CXXRecordDecl to find constructors and destructor if not found in methods().
	// Also test defaultedDestructorIsDeleted(), etc., to add/remove defaulted constructors.
	//
	for (clang::CXXMethodDecl * methodDecl : declaration->methods())
	{
		bool	isStatic(methodDecl->isStatic());
		bool	isInstance(methodDecl->isInstance());
		bool	isConst(methodDecl->isConst());
		bool	isVolatile(methodDecl->isVolatile());
		bool	isVirtual(methodDecl->isPure());	// isPureVirtual in clang 19
		bool	isDefined(methodDecl->isDefined());

		methodDecl	= methodDecl->getCanonicalDecl();

		std::string	functionName(methodDecl->getNameInfo().getName().getAsString());
		auto [resultType, resultTypeName, resultCardinality]	= buildType(methodDecl->getReturnType(), newClass);

		std::shared_ptr<OperationImpl>	op(std::make_shared<OperationImpl>());

LOG4CXX_DEBUG(logger, "Function '" << functionName << "' returns " << resultTypeName << ".");
		op->setName(functionName);
		op->setVisibility(getVisibilityFromAccessSpecifier(methodDecl->getAccess()));
		if (resultType)
		{
			op->setType(resultType);
		}
		else
		{
			LOG4CXX_ERROR(logger, buildQualifiedName(newClass) << "::" << functionName << " has no return.");
			op->setType(makeSimpleType("<null_return>"));
		}
		op->setLower(resultCardinality == "*" ? 0 : 1);
		op->setIsAbstract(isVirtual);
		op->setUpper
		  (resultCardinality == "*" ? std::numeric_limits<unsigned>::max() : std::atoi(resultCardinality.c_str()));
		addTemplateParameters(newClass, declaration->getDescribedClassTemplate());
		op->setClassKW(newClass);
		newClass->addOwnedOperation(op);

		bool isFirstArg(true);

		for (clang::ParmVarDecl * parmDecl : methodDecl->parameters())
		{
			std::string	parmName(parmDecl->getNameAsString());
			auto [parmType, parmTypeName, parmCardinality]	= buildType(parmDecl->getType(), newClass);

			if (isFirstArg || parmTypeName != "void" || parmCardinality != "1")
			{
LOG4CXX_DEBUG(logger, "\targ type is " << parmTypeName << " " << parmName);
				std::shared_ptr<ParameterImpl>	p(std::make_shared<ParameterImpl>());

				if (parmTypeName.contains("const"))
					p->setDirection(UML::Classification::IN);
				else if (parmTypeName.contains("&"))
					p->setDirection(UML::Classification::INOUT);
				else
					p->setDirection(UML::Classification::IN);

				p->setName(parmName.empty() ? "<unnamed>" : parmName);
				p->setType(parmType);
#if (0) // When expression parsing is completed for sequence diagrams enable this processing.
				clang::Expr *	defaultValue(parmDecl->getDefaultsArg());
				p->setDefaultKW();
#endif
				p->setOperation(op);
				op->addOwnedParameterRedefined(p);
			}
			else
			{
				LOG4CXX_ERROR(logger, "Potential Error:  firstArg " << isFirstArg
				  << ", type " << parmTypeName
				  << ", cardinality " << parmCardinality);
			}
		}

#if (0) // For future sequence diagram processing.
		if (methodDecl->hasBody())
		{
			clang::Stmt *	methodDecl->getBody();
		}
		else
		{
			clang::Stmt *	methodDecl->getDefinition()->getBody();
		}
		addExpressions(methodDecl (??), std::string());
#endif
	}
}

const std::string & TreeParserVisitor::buildQualifierString(const clang::QualType & qType) const
{
	static const std::string	unqualifiedString;
	static const std::string	constString(" const ");
	static const std::string	volatileString(" volatile ");
	static const std::string	cvString(" const volatile ");

	if (qType.isConstQualified())
		if (qType.isVolatileQualified())
			return cvString;
		else
			return constString;
	else
		if (qType.isVolatileQualified())
			return volatileString;
		else
			return unqualifiedString;
}

std::shared_ptr<UML::CommonStructure::Type> TreeParserVisitor::makeSimpleType(const std::string & typeName) const
{
	std::shared_ptr<TypeImpl>	newType(std::make_shared<TypeImpl>());

	newType->setName(typeName);
	return newType;
}

std::tuple<std::shared_ptr<UML::CommonStructure::Type>, std::string /* description */, std::string /* upper cardinality */>
  TreeParserVisitor::buildType(const clang::QualType & qType, std::shared_ptr<UML::CommonStructure::Type> containerType)
{
	std::string			prefix;
	std::string			suffix;
	bool				isMaxCardinality(false);
	unsigned			upperCardinality(1);
	clang::QualType			baseType(qType);

	for (const clang::Type * pType = baseType.getTypePtr();
	  pType->isPointerType() || pType->isReferenceType() || pType->isMemberPointerType() || pType->isArrayType(); )
		if (pType->isPointerType())
		{
			prefix			+= buildQualifierString(baseType) + "*";
			isMaxCardinality	= true;

			baseType= pType->castAs<clang::PointerType>()->getPointeeType();
			pType	= baseType.getTypePtr();
			// recursively call this if-sequence with QualType pointerType->getPointeeType()
		}
		else if (pType->isReferenceType())
		{
			prefix			+= buildQualifierString(baseType) + "&";
			isMaxCardinality	= true;

			baseType= pType->castAs<clang::ReferenceType>()->getPointeeType();
			pType	= baseType.getTypePtr();
			// recursively call this if-sequence with QualType referenceType->getPointeeType()
		}
		else if (pType->isMemberPointerType())
		{
			prefix			+= buildQualifierString(baseType) + "*";
			isMaxCardinality	= true;

			baseType= pType->castAs<clang::MemberPointerType>()->getPointeeType();
			pType	= baseType.getTypePtr();
			// recursively call if-sequence with Type * memberPointerType->getClass()
			// recursively call if-sequence with Qualtype memberPointerType->getPointeeType()
		}
		else if (pType->isArrayType())
		{
			const clang::ArrayType *	arrayType(pType->castAsArrayTypeUnsafe());

			auto [arraySize, isNumeric]	= getArraySize(arrayType);

			suffix			+= "[" + arraySize + "]";
			isMaxCardinality	|= !isNumeric;
			upperCardinality	*= isNumeric ? std::atoi(arraySize.c_str()) : 1;

			baseType= arrayType->getElementType();
			pType	= baseType.getTypePtr();
			// recursively call if-sequence with QualType arrayType->getElementType()
		}

	if (baseType->getTypeClass() == clang::Type::Paren)
	{
		LOG4CXX_DEBUG(logger, "Descending paren around function pointer.");
		clang::QualType	parenType(baseType->castAs<clang::ParenType>()->getInnerType());

		return buildType(parenType, containerType);
	}
	else if (baseType->getTypeClass() == clang::Type::Typedef)
	{
		LOG4CXX_DEBUG(logger, "Descending typedef around function pointer.");
		clang::QualType	tdType(baseType->castAs<clang::TypedefType>()->getDecl()->getCanonicalDecl()->getUnderlyingType());

		return buildType(tdType, containerType);
	}

	std::string					fullyQualifiedName;
	std::shared_ptr<UML::CommonStructure::Type>	umlType;

	if (baseType->isFunctionType())
	{
		const clang::FunctionType *	functionType(baseType->castAs<clang::FunctionType>());
		clang::QualType			returnType(functionType->getReturnType());

		auto [returnUMLType, returnTypeName, returnCardinality]	= buildType(returnType, containerType);
		fullyQualifiedName					= returnTypeName;

		prefix	= std::string("(") + prefix;

		suffix	+= ")(";

		if (baseType->getTypeClass() == clang::Type::FunctionProto)
		{
			const clang::FunctionProtoType*	functionType(baseType->castAs<clang::FunctionProtoType>());
			bool				isFirstArg(true);

			for (const clang::QualType & parameter : functionType->param_types())
			{
				auto [paramType, paramTypeName, paramCardinality]	= buildType(parameter, containerType);

				if (isFirstArg || paramTypeName != "void" || paramCardinality != "1")
					suffix	+= (isFirstArg ? "" : ", ") + paramTypeName;

				isFirstArg	= false;
			}
		}
		else if (baseType->getTypeClass() != clang::Type::FunctionNoProto)
		{
			LOG4CXX_ERROR(logger, "Class " << baseType->getTypeClassName());
			assert(false && "Unknown FunctionType subclass.");
		}

		suffix	+= std::string(")") + (functionType->isConst() ? " const" : "");

		umlType	= makeSimpleType(fullyQualifiedName + prefix + suffix);

		return {umlType, fullyQualifiedName + prefix + suffix, isMaxCardinality ? "*" : std::to_string(upperCardinality)};
	}
	else if (baseType->isMemberPointerType())
	{
		const clang::MemberPointerType *	memberType(baseType->castAs<clang::MemberPointerType>());
		std::shared_ptr<ClassTuple>		parentClass(getClassFromType(memberType->getClass()));

		prefix					+= std::get<0>(*parentClass) + "::";

		if (memberType->isMemberFunctionPointer())
		{
			clang::QualType	memberPointerType(memberType->getPointeeType());

			auto [functionUMLType, functionTypeName, functionCardinality] = buildType(memberPointerType, containerType);

			umlType	= makeSimpleType(functionTypeName + prefix + suffix);

			return {functionUMLType, functionTypeName + prefix + suffix, functionCardinality};
		}
		else
		{
			clang::QualType	memberPointerType(memberType->getPointeeType());

			auto [fieldUMLType, fieldTypeName, fieldCardinality]	= buildType(memberPointerType, containerType);

			umlType	= makeSimpleType(fieldTypeName + prefix + suffix);

			return {fieldUMLType, fieldTypeName + prefix + suffix, fieldCardinality};
		}
	}
	else if (baseType->isClassType() ||
	  baseType->isRecordType() ||
	  baseType->isUnionType() ||
	  baseType->isStructureType())
	{
		const clang::CXXRecordDecl *	baseClass(baseType->getAsCXXRecordDecl());

		assert(baseClass && "Record/class/struct type has no CXXRecordDecl.");

		fullyQualifiedName	= baseClass->getQualifiedNameAsString();

		LOG4CXX_DEBUG(logger, "Descending class/record/union/struct " << fullyQualifiedName);

		const clang::TemplateSpecializationType *	tsType(baseType->getAs<clang::TemplateSpecializationType>());

		//
		// TODO:  Find a better way to deal with anonymous classes better here and in VisitCXXRecordDecl.
		// Find a way to get them to go safely through the regular logic after this block.
		//
		if (fullyQualifiedName.contains("(anonymous)"))
		{
			LOG4CXX_WARN(logger, "Found anonymous buildType Class " << fullyQualifiedName);

			std::shared_ptr<ClassTuple>	classTuple(new ClassTuple(fullyQualifiedName,
			  buildNameStringVector(fullyQualifiedName),
			  std::make_shared<ClassImpl>()));

			std::get<2>(*classTuple)->setName("(anonymous)");
			m_classList.push_back(classTuple);

			umlType	= std::get<2>(*classTuple);

			addDependencyToClass(containerType, umlType);
		}
		else if (tsType)
		{
			//
			// There used to be a call here to call buildType recursively on basetype->desugar(), but this appears
			// to take us back to the template instead of the template instantiation.
			//
			std::tie(umlType, fullyQualifiedName)	= getTemplateFromName(tsType->getTemplateName());

			LOG4CXX_DEBUG(logger, "Descending class branch Template Specialization not sugared. " << fullyQualifiedName);

			if (umlType)
				umlType				= makeTemplateInstantiation(umlType, tsType);
LOG4CXX_ERROR(logger, "Made template instantiation " << buildQualifiedName(umlType) << " " << (unsigned long long)(umlType.get()));
		}
		else
		{
			std::shared_ptr<TreeParserVisitor::ClassTuple> existingType(findClass(fullyQualifiedName));

			if (std::get<2>(*existingType))
				umlType	= std::get<2>(*existingType);
			else
				umlType	= makeSimpleType(fullyQualifiedName);

			addDependencyToClass(containerType, umlType);
		}
	}
	else if (baseType->isVoidType())
	{
		umlType	= makeSimpleType(fullyQualifiedName = "void");
	}
	else if (baseType->isUnscopedEnumerationType())
	{
		const clang::EnumType *	enumType(baseType->castAs<clang::EnumType>());
		auto [returnTypeUML, enumBaseName, baseCardinality] =
		  buildType(enumType->getDecl()->getIntegerType(), containerType);

		umlType			= returnTypeUML;
		fullyQualifiedName	= enumType->getTypeClassName();	// Or enumBaseName?
	}
	else if (baseType->isScopedEnumeralType())	// enumDecl->isScoped() is redundanat here
	{
		const clang::EnumType *	enumType(baseType->castAs<clang::EnumType>());
		// clang::EnumDecl * enumDecl(enumType->getDecl())

		// Or clang::Type * enumDecl->getTypeForDecl() ?
		auto [returnTypeUML, enumBaseName, baseCardinality] =
		  buildType(enumType->getDecl()->getPromotionType(), containerType);

		umlType			= returnTypeUML;
		fullyQualifiedName	= enumBaseName;
	}
	else if (baseType->isEnumeralType())
	{
		assert(false && "Found an enumeral type not scoped or unscoped.");
	}
	else if (baseType->isVoidPointerType())
	{
		umlType	= makeSimpleType(fullyQualifiedName = "void *"); // TODO:  How does this align with the pointer stuff above?
	}
	else if (baseType->isBuiltinType())
	{
		const clang::BuiltinType *	builtinType(baseType->castAs<clang::BuiltinType>());
		clang::LangOptions		langOptions;

		langOptions.CPlusPlus	= 1;

		clang::PrintingPolicy		printingPolicy(langOptions);
		umlType	= makeSimpleType(fullyQualifiedName = builtinType->getNameAsCString(printingPolicy));

#if (0) // Currently just for reference, these are the built-in types.
		switch(builtinType->getKind())	// Types from /usr/lib/llvm*/include/clang/AST/BuiltinTypes.def
		{
		case clang::BuiltinType::Bool:
		case clang::BuiltinType::Char_U:
		case clang::BuiltinType::UChar:
		case clang::BuiltinType::WChar_U:
		case clang::BuiltinType::Char8:
		case clang::BuiltinType::Char16:
		case clang::BuiltinType::Char32:
		case clang::BuiltinType::UShort:
		case clang::BuiltinType::UInt:
		case clang::BuiltinType::ULong:
		case clang::BuiltinType::ULongLong:
		case clang::BuiltinType::UInt128:
		case clang::BuiltinType::Char_S:
		case clang::BuiltinType::SChar:
		case clang::BuiltinType::Short:
		case clang::BuiltinType::Int:
		case clang::BuiltinType::Long:
		case clang::BuiltinType::LongLong:
		case clang::BuiltinType::Int128:
		case clang::BuiltinType::ShortAccum:
		case clang::BuiltinType::Accum:
		case clang::BuiltinType::LongAccum:
		case clang::BuiltinType::UShortAccum:
		case clang::BuiltinType::UAccum:
		case clang::BuiltinType::ULongAccum:
		case clang::BuiltinType::ShortFract:
		case clang::BuiltinType::Fract:
		case clang::BuiltinType::LongFract:
		case clang::BuiltinType::UShortFract:
		case clang::BuiltinType::UFract:
		case clang::BuiltinType::ULongFract:
		case clang::BuiltinType::SatShortAccum:
		case clang::BuiltinType::SatAccum:
		case clang::BuiltinType::SatLongAccum:
		case clang::BuiltinType::SatUShortAccum:
		case clang::BuiltinType::SatUAccum:
		case clang::BuiltinType::SatULongAccum:
		case clang::BuiltinType::SatShortFract:
		case clang::BuiltinType::SatFract:
		case clang::BuiltinType::SatLongFract:
		case clang::BuiltinType::SatUShortFract:
		case clang::BuiltinType::SatUFract:
		case clang::BuiltinType::SatULongFract:
		case clang::BuiltinType::Half:
		case clang::BuiltinType::Float:
		case clang::BuiltinType::Double:
		case clang::BuiltinType::LongDouble:
		case clang::BuiltinType::Float16:
		case clang::BuiltinType::BFloat16:
		case clang::BuiltinType::Float128:
		case clang::BuiltinType::Ibm128:
		case clang::BuiltinType::NullPtr:
		default:	// 186 other candidates...
			break;
		}
#endif
	}
	else if (baseType->isDecltypeType())
	{
		LOG4CXX_DEBUG(logger, "Descending decltype.");

		const clang::DecltypeType *	decltypeType(baseType->castAs<clang::DecltypeType>());

		//
		// TODO:  None of the Decltype or Elaborated types so far encountered in testing have been
		// wrapped in their own pointer, reference, etc., types, so it's apparently safe to discard
		// them here and just return the underlying types directly.
		//
		return buildType(decltypeType->getUnderlyingType(), containerType);
	}
	else if (baseType->getTypeClass() == clang::Type::Elaborated)
	{
		LOG4CXX_DEBUG(logger, "Descending elaborated type.");

		const clang::ElaboratedType *	elaboratedType(baseType->castAs<clang::ElaboratedType>());

		return buildType(elaboratedType->getNamedType(), containerType);
	}
	else if (baseType->isTemplateTypeParmType())
	{
		LOG4CXX_DEBUG(logger, "Descending TemplateTypeParm.");

		const clang::TemplateTypeParmType *	ttpType(baseType->castAs<clang::TemplateTypeParmType>());

		if (ttpType->getDecl())
			umlType	= makeSimpleType(fullyQualifiedName = ttpType->getDecl()->getNameAsString());
		else if (ttpType->getIdentifier())
			umlType	= makeSimpleType(fullyQualifiedName = ttpType->getIdentifier()->getNameStart());
		else if (ttpType->isParameterPack())
			umlType	= makeSimpleType(fullyQualifiedName = "...");
		else
			umlType	= makeSimpleType(fullyQualifiedName = ttpType->getTypeClassName());
	}
	else if (baseType->getTypeClass() == clang::Type::DependentName)
	{
		LOG4CXX_DEBUG(logger, "Descending DependentName.");

		const clang::DependentNameType *	ttpType(baseType->castAs<clang::DependentNameType>());

		if (ttpType->getIdentifier())
			umlType	= makeSimpleType(fullyQualifiedName = ttpType->getIdentifier()->getNameStart());
		else
			umlType	= makeSimpleType(fullyQualifiedName = ttpType->getTypeClassName());
	}
	else if (baseType->getTypeClass() == clang::Type::InjectedClassName)
	{
		LOG4CXX_DEBUG(logger, "Descending Injected class name.");

		const clang::InjectedClassNameType *	icnType(baseType->castAs<clang::InjectedClassNameType>());

		assert(icnType->getDecl() && icnType->getInjectedTST() &&
		  "Injected class name type without decl or specialization.");

		const clang::CXXRecordDecl *	baseClass(icnType->getDecl());

		fullyQualifiedName	= baseClass->getQualifiedNameAsString();

		std::shared_ptr<TreeParserVisitor::ClassTuple> existingType(findClass(fullyQualifiedName));

		if (std::get<2>(*existingType))
			umlType	= makeTemplateInstantiation(std::get<2>(*existingType), icnType->getInjectedTST());
		else
			umlType	= makeTemplateInstantiation(makeSimpleType(fullyQualifiedName), icnType->getInjectedTST());

		addDependencyToClass(containerType, umlType);
	}
	else if (baseType->getTypeClass() == clang::Type::TemplateSpecialization)
	{
		const clang::TemplateSpecializationType *	tsType(baseType->getAs<clang::TemplateSpecializationType>());

		//
		// There used to be a call here to call buildType recursively on basetype->desugar(), but this appears
		// to take us back to the template instead of the template instantiation.
		//
		LOG4CXX_DEBUG(logger, "Descending Template Specialization not sugared.");

		std::tie(umlType, fullyQualifiedName)	= getTemplateFromName(tsType->getTemplateName());

		if (umlType)
			umlType				= makeTemplateInstantiation(umlType, tsType);
	}
	else
		LOG4CXX_DEBUG(logger, "Unknown attribute type " << baseType->getTypeClassName());

LOG4CXX_ERROR(logger, "Built type is " << fullyQualifiedName);
	return {umlType, prefix + fullyQualifiedName + suffix, isMaxCardinality ? "*" : std::to_string(upperCardinality)};
} // buildType

std::tuple<std::string /* size */, bool /* isNumeric */> TreeParserVisitor::getArraySize(const clang::ArrayType * arrayType) const
{
	if (arrayType->isConstantArrayType())
	{
		const clang::Expr *	expr(static_cast<const clang::ConstantArrayType *>(arrayType)->getSizeExpr());

		if (expr)
		{
			clang::CharSourceRange	range(clang::Lexer::getAsCharRange(expr->getSourceRange(),
			  m_context->getSourceManager(),
			  clang::LangOptions()));
			const std::string	text(clang::Lexer::getSourceText(range,
			  m_context->getSourceManager(),
			  clang::LangOptions()).str());

			return std::make_tuple(text, false);
		}
		else
			return std::make_tuple("", false);
	}
	else if (arrayType->isVariableArrayType())
	{
		const clang::Expr *	expr(static_cast<const clang::VariableArrayType *>(arrayType)->getSizeExpr());

		if (expr)
		{
			clang::CharSourceRange	range(clang::Lexer::getAsCharRange(expr->getSourceRange(),
			  m_context->getSourceManager(),
			  clang::LangOptions()));
			const std::string	text(clang::Lexer::getSourceText(range,
			  m_context->getSourceManager(),
			  clang::LangOptions()).str());

			return std::make_tuple(text, false);
		}
		else
			return std::make_tuple("", false);
	}
	else if (arrayType->isDependentSizedArrayType())
	{
		const clang::Expr *	expr(static_cast<const clang::DependentSizedArrayType *>(arrayType)->getSizeExpr());

		if (expr)
		{
			clang::CharSourceRange	range(clang::Lexer::getAsCharRange(expr->getSourceRange(),
			  m_context->getSourceManager(),
			  clang::LangOptions()));
			const std::string	text(clang::Lexer::getSourceText(range,
			  m_context->getSourceManager(),
			  clang::LangOptions()).str());

			return std::make_tuple(text, false);
		}
		else
			return std::make_tuple("", false);
	}
	else // isIncompleteArrayType
	{
		return std::make_tuple("", false);
	}
}

std::tuple<std::shared_ptr<UML::CommonStructure::Type>, std::string>
  TreeParserVisitor::getTemplateFromName(const clang::TemplateName & templateName)
{
	switch(templateName.getKind())
	{
	case clang::TemplateName::Template:
	{
		const clang::TemplateDecl *	templateDecl(templateName.getAsTemplateDecl());
		const clang::ClassTemplateDecl *templateClassDecl(dynamic_cast<const clang::ClassTemplateDecl *>(templateDecl));
		const clang::CXXRecordDecl *	templateClass(templateClassDecl ? templateClassDecl->getTemplatedDecl() : nullptr);
		const std::string
		  fullyQualifiedName(templateClass ? templateClass->getQualifiedNameAsString() : "UNNAMED");
		std::shared_ptr<ClassTuple>	rootClass(findClass(fullyQualifiedName));

		//
		// If we've found a template instantiation with this name get the reference to the bound template instead.
		//
		if (std::get<2>(*rootClass) &&
		  !std::get<2>(*rootClass)->getTemplateBinding().empty() &&
		  std::dynamic_pointer_cast<ClassImpl>(std::get<2>(*rootClass)->getTemplateBinding()[0]->getBoundElement()))
			std::get<2>(*rootClass)	=
			  std::dynamic_pointer_cast<ClassImpl>(std::get<2>(*rootClass)->getTemplateBinding()[0]->getBoundElement());

		LOG4CXX_DEBUG(logger, "\t\t\t\tTemplate from name " << fullyQualifiedName);

		return std::make_tuple(std::get<2>(*rootClass), fullyQualifiedName);
	}
	case clang::TemplateName::QualifiedTemplate:
	{
#if (0) // Do this in clang 19
		const clang::QualifiedTemplateName *	qualifiedTemplate(templateName.getAsQualifiedTemplateName());

		LOG4CXX_DEBUG(logger, "\t\t\t\tOverloaded template name");

		return getTemplateFromName(qualifiedTemplate->getUnderlyingTemplate());
#else
		const clang::QualifiedTemplateName *	qualifiedTemplate(templateName.getAsQualifiedTemplateName());
		const clang::TemplateDecl *	templateDecl(qualifiedTemplate->getTemplateDecl());
		const clang::ClassTemplateDecl *templateClassDecl(dynamic_cast<const clang::ClassTemplateDecl *>(templateDecl));
		const clang::CXXRecordDecl *	templateClass(templateClassDecl ? templateClassDecl->getTemplatedDecl() : nullptr);
		const std::string		fullyQualifiedName(templateClass->getQualifiedNameAsString());
		std::shared_ptr<ClassTuple>	rootClass(findClass(fullyQualifiedName));

		//
		// If we've found a template instantiation with this name get the reference to the bound template instead.
		//
		if (std::get<2>(*rootClass) &&
		  !std::get<2>(*rootClass)->getTemplateBinding().empty() &&
		  std::dynamic_pointer_cast<ClassImpl>(std::get<2>(*rootClass)->getTemplateBinding()[0]->getBoundElement()))
			std::get<2>(*rootClass)	=
			  std::dynamic_pointer_cast<ClassImpl>(std::get<2>(*rootClass)->getTemplateBinding()[0]->getBoundElement());

		LOG4CXX_DEBUG(logger, "\t\t\t\tTemplate from name " << fullyQualifiedName);

		return std::make_tuple(std::get<2>(*rootClass), fullyQualifiedName);
#endif
	}
	case clang::TemplateName::OverloadedTemplate:
	case clang::TemplateName::AssumedTemplate:
	case clang::TemplateName::DependentTemplate:
	case clang::TemplateName::SubstTemplateTemplateParm:
	case clang::TemplateName::SubstTemplateTemplateParmPack:
		//
		// These won't occur for classes, just function templates.
		//
		LOG4CXX_DEBUG(logger, "\t\t\t\tOther template name");

		return std::make_tuple(std::shared_ptr<UML::CommonStructure::Type>(), "");
#if (0) // Do this in clang 19
	case clang::TemplateName::UsingTemplate:
		const clang::UsingShadowDecl *	usingDecl(templateName.getAsUsingShadowDecl()->getCanonicalDecl());
		const clang::TemplateDecl *	templateDecl(dynamic_cast<clang::TemplateDecl *>(usingDecl->getTargetDecl()));

		if (templateDecl)
		{
			const clang::ClassTemplateDecl *
			  templateClassDecl(dynamic_cast<const clang::ClassTemplateDecl *>(templateDecl));
			const clang::CXXRecordDecl *
			 templateClass(templateClassDecl ? templateClassDecl->getTemplatedDecl() : nullptr);
			const std::string		fullyQualifiedName(templateClass->getQualifiednameAsString());
			std::shared_ptr<ClassTuple>	rootClass(findClass(fullyQualifiedName));

			LOG4CXX_DEBUG(logger, "\t\t\t\tTemplate from name " << fullyQualifiedName);

			return std::make_tuple(rootClass, fullyQualifiedName);
		}

		LOG4CXX_DEBUG(logger, "\t\t\t\tIncomplete using template name");

		return std::make_tuple(std::shared_ptr<UML::CommonStructure::Type>(), "");
#endif
	}
}

std::shared_ptr<UML::CommonStructure::Type>
  TreeParserVisitor::makeTemplateInstantiation(std::shared_ptr<UML::CommonStructure::Type> baseTemplate,
  const clang::TemplateSpecializationType * tsType)
{
	auto	baseTemplateClassifier(std::dynamic_pointer_cast<UML::Classification::Classifier>(baseTemplate));
	assert(baseTemplateClassifier &&
	  baseTemplateClassifier->getOwnedTemplateSignature() &&
	  "Attempted to instantiate template with no TemplateSignature.");

	std::shared_ptr<ClassImpl>		instantiation(new ClassImpl);
	std::shared_ptr<TemplateBindingImpl>	binding(new TemplateBindingImpl);

	instantiation->setName(baseTemplateClassifier->getName());
	instantiation->setOwner(baseTemplateClassifier->getOwner());	// Add the instantiation to the template's class/package.
	instantiation->setNamespaceKW(baseTemplateClassifier->getNamespaceKW());
	if (tsType->getAsCXXRecordDecl())
		appendLocationComment(instantiation, m_context->getFullLoc(tsType->getAsCXXRecordDecl()->getBeginLoc()));
LOG4CXX_ERROR(logger, "makeTemplateInstantiation for " << buildQualifiedName(instantiation) << " from " << buildQualifiedName(baseTemplateClassifier));
	instantiation->addTemplateBinding(binding);
	binding->setBoundElement(baseTemplateClassifier);
	binding->setSignature(baseTemplateClassifier->getOwnedTemplateSignature());

	unpackTemplateArguments(baseTemplateClassifier, binding, tsType->template_arguments());

	return instantiation;
}

void TreeParserVisitor::unpackTemplateArguments(std::shared_ptr<UML::Classification::Classifier> baseTemplate,
  std::shared_ptr<TemplateBindingImpl> binding,
  const clang::ArrayRef<clang::TemplateArgument> & args)
{
int argcount(0);
	for (const clang::TemplateArgument & arg : args)
	{
LOG4CXX_ERROR(logger, "\targ " << argcount++ << " of " << args.size());
		std::shared_ptr<TemplateParameterSubstitutionImpl>	parameter(new TemplateParameterSubstitutionImpl);
		std::string						parameterName;
		std::shared_ptr<UML::CommonStructure::Type>		parameterType;

		switch(arg.getKind())
		{
		case clang::TemplateArgument::Null:
			assert(false && "Unexpected TemplateArgument of type Null");
			break;
		case clang::TemplateArgument::Type:
			if (arg.getAsType()->getTypeClass() == clang::Type::TemplateTypeParm)
			{
				auto	ttpt(static_cast<const clang::TemplateTypeParmType *>(arg.getAsType().getTypePtr()));
				const clang::TemplateTypeParmDecl *	parmDecl(ttpt->getDecl());

				parameterName	= parmDecl->getQualifiedNameAsString();

LOG4CXX_ERROR(logger, "TemplateArgument from parameter type " << parameterName);
				break;
			}
			else
			{
				auto [paramType, paramTypeName, paramCardinality]	=
				  buildType(arg.getAsType(), makeSimpleType("__DummyType__"));

				parameterName	= paramTypeName;
LOG4CXX_ERROR(logger, "TemplateArgument from type " << parameterName);
				break;
			}
		case clang::TemplateArgument::Template:
			std::tie(parameterType, parameterName)	= getTemplateFromName(arg.getAsTemplate());
LOG4CXX_ERROR(logger, "TemplateArgument from Template " << parameterName);
			break;
		case clang::TemplateArgument::Expression:
			parameterName	= "TBD_Expression";
			break;
		case clang::TemplateArgument::Declaration:
			LOG4CXX_ERROR(logger, "A " << __FUNCTION__);
			break;
		case clang::TemplateArgument::NullPtr:
			LOG4CXX_ERROR(logger, "B " << __FUNCTION__);
			break;
		case clang::TemplateArgument::Integral:
			LOG4CXX_ERROR(logger, "C " << __FUNCTION__);
			break;
#if (0) // Do this in clang 19
		case clang::TemplateArgument::StructuralValue:
#endif
		case clang::TemplateArgument::TemplateExpansion:
			LOG4CXX_ERROR(logger, "D " << __FUNCTION__);
			break;
		case clang::TemplateArgument::Pack:
			// None of these types appeared in a reasonably complex test.
			assert(false && "Unexpected TemplateArgument type when unpacking TemplateArguments.");
		}

		binding->addParameterSubstitution(parameter);
		parameter->setTemplateBinding(binding);

		std::shared_ptr<UML::CommonStructure::TemplateParameter>
		  signatureParameter(findTemplateParameter(baseTemplate->getOwnedTemplateSignature(), parameterName));

//		assert(signatureParameter && "No match for template parameter.");
		parameter->setFormal(signatureParameter);

		setTemplateArgument(baseTemplate, binding, parameter, arg);
	}
}


void TreeParserVisitor::setTemplateArgument(std::shared_ptr<UML::Classification::Classifier> baseTemplate,
  std::shared_ptr<TemplateBindingImpl> binding,
  std::shared_ptr<TemplateParameterSubstitutionImpl> parameter,
  const clang::TemplateArgument & arg)
{
	switch(arg.getKind())
	{
	case clang::TemplateArgument::Null:
	{
LOG4CXX_ERROR(logger, "\t\tTemplateArgument Kind Null");
		std::shared_ptr<TypeImpl>	nullType(std::dynamic_pointer_cast<TypeImpl>(makeSimpleType("NullArgument")));

		nullType->setTemplateParameter(parameter->getFormal());
		parameter->setOwnedActual(nullType);
		break;
	}
	case clang::TemplateArgument::Type:
	{
LOG4CXX_ERROR(logger, "\t\tTemplateArgument Kind Type");
		auto [returnUMLType, returnTypeName, returnCardinality]	=
		  buildType(arg.getAsType(), std::shared_ptr<UML::CommonStructure::Type>());

		returnUMLType->setTemplateParameter(parameter->getFormal());
		parameter->setOwnedActual(returnUMLType);
		break;
	}
	case clang::TemplateArgument::Declaration:
	{
LOG4CXX_ERROR(logger, "\t\tTemplateArgument Kind Declaration");
		clang::ValueDecl *	declaration(arg.getAsDecl());

		if (declaration)
		{
			auto [returnUMLType, returnTypeName, returnCardinality]	=
			  buildType(declaration->getType(), std::shared_ptr<UML::CommonStructure::Type>());

			returnUMLType->setTemplateParameter(parameter->getFormal());
			parameter->setOwnedActual(returnUMLType);
		}
		else
		{
			std::shared_ptr<TypeImpl> nullType(std::dynamic_pointer_cast<TypeImpl>(makeSimpleType("NullArgument")));

			nullType->setTemplateParameter(parameter->getFormal());
			parameter->setOwnedActual(nullType);
		}
	}
	case clang::TemplateArgument::NullPtr:
	{
LOG4CXX_ERROR(logger, "\t\tTemplateArgument Kind NullPtr");
		auto [returnUMLType, returnTypeName, returnCardinality]	=
		  buildType(arg.getNullPtrType(), std::shared_ptr<UML::CommonStructure::Type>());

		returnUMLType->setTemplateParameter(parameter->getFormal());
		parameter->setOwnedActual(returnUMLType);
		break;
	}
	case clang::TemplateArgument::Integral:
	{
LOG4CXX_ERROR(logger, "\t\tTemplateArgument Kind Integral");
		// Make string with number of decimal digits given the number of bits.
		llvm::SmallVector<char>	llvmString(1 + arg.getAsIntegral().getBitWidth() *3 / 10);
		arg.getAsIntegral().toString(llvmString);
		std::string	cString(llvmString.begin(), llvmString.end());

		std::shared_ptr<DataTypeImpl>	dt(new DataTypeImpl);

		dt->setName(cString);
		dt->setTemplateParameter(parameter->getFormal());
		parameter->setOwnedActual(dt);
	}
#if (0) // Do this in clang 19
	case clang::TemplateArgument::StructuralValue:
	{
		auto [returnUMLType, returnTypeName, returnCardinality] =
		  buildType(arg.getStructuralValueType(), std::shared_ptr<UML::CommonStructure::Type>());

		returnUMLType->setTemplateParameter(parameter->getFormal());
		parameter->setOwnedActual(returnUMLType);
		break;
	}
#endif
	case clang::TemplateArgument::Template:
	{
LOG4CXX_ERROR(logger, "\t\tTemplateArgument Kind Template");
		auto [returnTemplateType, returnTypeName]	= getTemplateFromName(arg.getAsTemplate());

		returnTemplateType->setTemplateParameter(parameter->getFormal());
		parameter->setOwnedActual(returnTemplateType);
		break;
	}
	case clang::TemplateArgument::TemplateExpansion:
LOG4CXX_ERROR(logger, "\t\tTemplateArgument Kind TemplateExpansion");
		setTemplateArgument(baseTemplate,binding, parameter, arg.getPackExpansionPattern());
		break;
	case clang::TemplateArgument::Expression:
	{
LOG4CXX_ERROR(logger, "\t\tTemplateArgument Kind Expression");
		std::shared_ptr<TypeImpl>	nullType(std::dynamic_pointer_cast<TypeImpl>(makeSimpleType("TBDExpression")));

		nullType->setTemplateParameter(parameter->getFormal());
		parameter->setOwnedActual(nullType);
		break;
	}
	case clang::TemplateArgument::Pack:
LOG4CXX_ERROR(logger, "\t\tTemplateArgument Kind Pack");
		unpackTemplateArguments(baseTemplate, binding, arg.getPackAsArray());
		break;
	}
}

std::shared_ptr<UML::CommonStructure::TemplateParameter>
  TreeParserVisitor::findTemplateParameter(std::shared_ptr<UML::CommonStructure::TemplateSignature> signature,
  const std::string & parameterName)
{
	for (const std::shared_ptr<UML::CommonStructure::TemplateParameter> sigParam : signature->getOwnedParameter())
	{
		std::shared_ptr<UML::CommonStructure::ParameterableElement>
		  parameteredElement(sigParam->getParameteredElement());
		std::shared_ptr<UML::Classification::Property>
		  property(std::dynamic_pointer_cast<UML::Classification::Property>(parameteredElement));

		if (property && property->getName() == parameterName)
			return sigParam;
	}

	return std::shared_ptr<UML::CommonStructure::TemplateParameter>();
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Class Parsing
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Type Parsing
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

std::shared_ptr<TreeParserVisitor::ClassTuple> TreeParserVisitor::getClassFromType(const clang::QualType & type)
{
	const clang::CXXRecordDecl *	baseClass(type->getAsCXXRecordDecl());

	if (baseClass)
	{
		//
		// The type classes reported by type->getTypeClassName() here are:  Elaborated, Record,
		// TemplateSpecialization, and Typedef, but they all have valid CXXRecordDecls that point to the
		// definition of interest.
		//
		LOG4CXX_DEBUG(logger, "\t\t\tPlain base type Qualified name [" << type->getTypeClassName() << "]:  " <<
		  baseClass->getQualifiedNameAsString());

		return findClass(baseClass->getQualifiedNameAsString());
	}
	else if (type.getTypePtr())
	{
		return getClassFromType(type.getTypePtr());
	}
	else
	{
		static std::shared_ptr<ClassTuple> emptyTuple(new ClassTuple);
		if (type->getTypeClass() == clang::Type::Typedef ||
		  type->getTypeClass() == clang::Type::DependentName ||
		  type->getTypeClass() == clang::Type::Elaborated ||
		  type->getTypeClass() == clang::Type::TemplateTypeParm)
			return emptyTuple;
	}

	static std::shared_ptr<ClassTuple> emptyTuple(new ClassTuple);
	return emptyTuple;
//	assert(false && "Encountered QualType with no CXXRecordDecl or Type pointer.");
}

std::shared_ptr<TreeParserVisitor::ClassTuple> TreeParserVisitor::getClassFromType(const clang::Type * type)
{
	//
	// Might need to call getTemplatedDecl()->getUnderlyingDecl() at some point.
	// This is not the way to reesolve typedefs.
	//

	//
	// This set of tests is determined experimentally.  It's not clear which of them is determinant,
	// why they have meaning for whether the result of getTypePtr can be safely converted to
	// TemplateSpecializationType or not, or why one template instantiation base class passes this test
	// and another seemingly identical does not.
	//
	if (type->getTypeClass() == clang::Type::TemplateSpecialization)
	{
		auto			tst(static_cast<const clang::TemplateSpecializationType *>(type));
		const std::string	fullyQualifiedName(getTypeQualifiedName(tst));

		LOG4CXX_DEBUG(logger, "\t\t\tTemplate base type [" << type->getTypeClassName() << "] " << fullyQualifiedName);

		std::shared_ptr<ClassTuple>	rootClass(findClass(fullyQualifiedName));

		if (!std::get<2>(*rootClass))
			(void )VisitCXXRecordDecl(getTypeDeclaration(tst));

		return rootClass;
	}
	else if (type->getTypeClass() == clang::Type::Typedef)
	{
		//
		// The name logged here is the one to use if we want to add an annotation for the
		// typedef-ed name of the base.
		//
		LOG4CXX_DEBUG(logger, "\t\t\tTypedef from " <<
		  static_cast<const clang::TypedefType *>(type)->getDecl()->getQualifiedNameAsString());

		// This seems like it shouldn't be necessary, but I'm not entirely confident of that.
		assert((static_cast<const clang::TypedefType *>(type)->isSugared()) && "No sugar on typedef????");
		return getClassFromType(static_cast<const clang::TypedefType *>(type)->desugar());
	}
	else if (type->getTypeClass() == clang::Type::DependentName)
	{
		auto				dnt(static_cast<const clang::DependentNameType *>(type));
		std::string			name(dnt->getIdentifier()->getNameStart());
		auto [rootName, rootDecl]	= decipherNestedNameSpecifier(dnt->getQualifier());

		LOG4CXX_DEBUG(logger, "\t\t\tDependent Name " <<
		  static_cast<const clang::DependentNameType *>(type)->getIdentifier()->getNameStart() << " " << rootName);

		assert(rootDecl && "No Dependent Name declaration found.");

		std::shared_ptr<ClassTuple>	rootClass(findClass(rootName));

		if (!std::get<2>(*rootClass))
			(void )VisitCXXRecordDecl(rootDecl);

		//
		// Make "artificial" class from identifier name contained in rootClass.
		//
		std::shared_ptr<ClassTuple>	dependentClass(findClass(rootName + "::" + name));

		if (!std::get<2>(*dependentClass))
			imagineClass(dependentClass);

		return dependentClass;
	}
	else if (type->getTypeClass() == clang::Type::Elaborated)
	{
		LOG4CXX_DEBUG(logger, "\t\t\tElaborated type...");
		return getClassFromType(static_cast<const clang::ElaboratedType *>(type)->getNamedType());
	}
	else if (type->getTypeClass() == clang::Type::TemplateTypeParm)
	{
		auto					ttpt(static_cast<const clang::TemplateTypeParmType *>(type));
		const clang::TemplateTypeParmDecl *	parmDecl(ttpt->getDecl());
		std::string				fullyQualifiedName(parmDecl->getQualifiedNameAsString());

		LOG4CXX_DEBUG(logger, "\t\t\tTemplateTypeParm is " << fullyQualifiedName);

		//
		// This is an artificial class that represents the template parameter used as a base class.
		//
		std::shared_ptr<ClassTuple>	parameterClass(findClass(fullyQualifiedName));

		if (!std::get<2>(*parameterClass))
			imagineClass(parameterClass);

		return parameterClass;
	}

	LOG4CXX_DEBUG(logger, "Unexpected clang Type " << type->getTypeClassName() << " encountered parsing base classes.");
	assert(false);
}

void TreeParserVisitor::imagineClass(std::shared_ptr<ClassTuple> imaginedClass)
{
	std::shared_ptr<ClassImpl>	newClass(new ClassImpl);
	std::get<2>(*imaginedClass)	= newClass;
	newClass->setName(std::get<1>(*imaginedClass).back());

	std::shared_ptr<PackageImpl>	containingNS
	  (std::dynamic_pointer_cast<PackageImpl>(findContainingNamespace(std::get<0>(*imaginedClass))));

	if (containingNS)
	{
		newClass->setOwner(containingNS);
		newClass->setNamespaceKW(containingNS);
		containingNS->addOwnedType(newClass);

		std::shared_ptr<UML::CommonStructure::Comment>	ownerComment(getLocationComment(containingNS));
		ownerComment->addAnnotatedElement(newClass);
	}
	else
	{
		std::shared_ptr<ClassImpl>	containingClass
		  (std::dynamic_pointer_cast<ClassImpl>(findContainingClass(std::get<0>(*imaginedClass))));

		if (containingClass)
		{
			newClass->setOwner(containingClass);
			newClass->setNamespaceKW(containingClass);
			containingClass->addNestedClassifier(newClass);

			std::shared_ptr<UML::CommonStructure::Comment>	ownerComment(getLocationComment(containingClass));
			ownerComment->addAnnotatedElement(newClass);
		}
	}
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Type Parsing
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Comment Management
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void TreeParserVisitor::appendLocationComment(std::shared_ptr<UML::CommonStructure::Element> element,
  const clang::FullSourceLoc & fullLocation)
{
	std::shared_ptr<CommentImpl>	locationComment;

	locationComment	= dynamic_pointer_cast<CommentImpl>(getLocationComment(element));

	if (locationComment)
	{
		std::stringstream		ss;

// TODO:  Add configuration to control which of this goes in the location comment.
		ss << locationComment->getBody() << "\n  " <<
//		  ((fullLocation.getFileEntry() && fullLocation.getFileEntry()->getDir()) ? 
//		    fullLocation.getFileEntry()->getDir()->getName() : "<unspecified>").str() << "/" <<
		  (fullLocation.getFileEntry() ? fullLocation.getFileEntry()->getName() : "<unspecified>").str() << ":" <<
		  fullLocation.getSpellingLineNumber() << ":" <<
		  fullLocation.getSpellingColumnNumber();

		locationComment->setBody(ss.str());
	}
	else
	{
		locationComment	= std::make_shared<CommentImpl>();

		std::stringstream		ss;

		ss << COMMENT_START << "\n  " <<
//		  ((fullLocation.getFileEntry() && fullLocation.getFileEntry()->getDir()) ? 
//		    fullLocation.getFileEntry()->getDir()->getName() : "<unspecified>").str() << "/" <<
		  (fullLocation.getFileEntry() ? fullLocation.getFileEntry()->getName() : "<unspecified>").str() << ":" <<
		  fullLocation.getSpellingLineNumber() << ":" <<
		  fullLocation.getSpellingColumnNumber();

		locationComment->setBody(ss.str());
		element->addOwnedComment(locationComment);
		locationComment->addAnnotatedElement(element);
	}
}

void TreeParserVisitor::addHeaderComment(std::shared_ptr<UML::CommonStructure::Element> element,
  const clang::FullSourceLoc & fullLocation)
{
	std::string		filename(fullLocation.getFileEntry() ?
				  fullLocation.getFileEntry()->getName().str() :
				  "<unspecified>");
	unsigned		lineNumber(fullLocation.getLineNumber());
	std::stringstream	headerComment;
	bool			firstComment(true);

	for (const std::pair<std::tuple<std::string, unsigned, unsigned, unsigned, unsigned>, std::string> comment : m_comments)
		if (std::get<0>(comment.first) == filename &&
		  (std::get<3>(comment.first) == lineNumber || std::get<3>(comment.first) == (lineNumber + 1)))
		{
			headerComment << (firstComment ? "" : "\n---- Next Comment ----\n") << comment.second;
			firstComment	= false;
		}

	if (!headerComment.str().empty())
	{
		std::shared_ptr<CommentImpl>	locationComment(std::make_shared<CommentImpl>());

		locationComment->setBody(headerComment.str());
		element->addOwnedComment(locationComment);
		locationComment->addAnnotatedElement(element);
	}
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Comment Management
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
