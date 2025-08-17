// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 
// Program:  PlantUML-Generation Plugin
// File:     Parser for gcc tree objects
// Date:     20 July 2023
// Author:   J. S. Lindberg
// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 

#include "TreeParser.h"
#include "UMLConfig.h"
#include "UtilityFunctions.h"
#include "CPPStereotypes.h"

#include <Package.h>
#include <Namespace.h>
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
#include <StringExpression.h>
#include <CombinedFragment.h>
#include <Interaction.h>
#include <Lifeline.h>
#include <BehaviorExecutionSpecification.h>
#include <ExecutionOccurrenceSpecification.h>
#include <MessageOccurrenceSpecification.h>
#include <DestructionOccurrenceSpecification.h>
#include <InteractionConstraint.h>
#include <Message.h>
#include <GeneralOrdering.h>
#include <InteractionOperand.h>
#include <ValueSpecification.h>
#include <Substitution.h>


#include <log4cxx/logger.h>
#include <log4cxx/basicconfigurator.h>
#include <log4cxx/logmanager.h>

#include <clang/AST/Comment.h>
#include <clang/AST/RawCommentList.h>
#include <clang/AST/RawCommentList.h>
#include <clang/Basic/SourceManager.h>
#include <clang/Lex/Preprocessor.h>
#include <clang/AST/ASTContext.h>
#include <clang/AST/Stmt.h>
#include <clang/AST/StmtCXX.h>

#include <iostream>
#include <sstream>
#include <algorithm>
#include <iterator>
#include <cstdlib>
#include <limits>
#include <cassert>
#include <cstring>
#include <tuple>
#include <filesystem>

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

	virtual std::vector<std::shared_ptr<UML::Classification::Operation>> & getOwnedOperationMutable(void) const
	{
		return _ownedOperation;
	}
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
class ClassifierImpl : public virtual UML::Classification::Classifier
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
	using UML::CommonStructure::Element::setOwner;
	using UML::Classification::Operation::setType;
	using UML::Classification::Operation::setLower;
	using UML::Classification::Operation::clearLower;
	using UML::Classification::Operation::setUpper;
	using UML::Classification::Operation::clearUpper;
};
class ParameterImpl : public virtual UML::Classification::Parameter
{
public:
	using UML::Classification::Parameter::setDefaultKW;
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

class InteractionImpl : public virtual UML::Interactions::Interaction
{
public:
	using UML::CommonStructure::Element::setOwner;
	using UML::CommonStructure::NamedElement::setNamespaceKW;
	using UML::CommonStructure::NamedElement::addClientDependency;
	using UML::StructuredClassifiers::Class::addOwnedOperation;
	using UML::CommonBehavior::Behavior::setContext;
};
class MessageImpl : public virtual UML::Interactions::Message
{
public:
	using UML::Interactions::Message::setMessageKind;
};

class MasterTypedefStringExpression : public virtual UML::Values::StringExpression
{
public:
	virtual std::string	stringValue(void)
	{
		std::stringstream	ss;
		std::string		separator;

		for (std::shared_ptr<UML::Values::StringExpression> subE : _subExpression)
		{
			ss << separator << subE->stringValue();
			separator = "\n";
		}

		return ss.str();
	}
};
class TypedefStringExpression : public virtual UML::Values::StringExpression
{
private:
	std::string	m_typedef;
public:
	TypedefStringExpression(const std::string & alias) : m_typedef(alias)	{}

	virtual std::string	stringValue(void)				{ return m_typedef; }
};
class StringValueSpecification : public virtual UML::Values::ValueSpecification
{
private:
	std::string	m_value;
public:
	StringValueSpecification(const std::string & value) : m_value(value)	{}

	virtual std::string	stringValue(void)				{ return m_value; }
};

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

void TreeParserVisitor::setPreprocessor(clang::Preprocessor * preprocessor)
{
	m_preprocessor	= preprocessor;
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
std::shared_ptr<UML::CommonStructure::Namespace>
  TreeParserVisitor::findContainingNamespace(const std::vector<std::string> & fullyQualifiedName)
{
	std::shared_ptr<PackageImpl>	parentNamespace(std::dynamic_pointer_cast<PackageImpl>(getGlobalNamespace()));

	for (std::vector<std::string>::size_type namePartIndex = 0; namePartIndex < (fullyQualifiedName.size()-1); namePartIndex++)
	{
		const std::string &		namePart(fullyQualifiedName[namePartIndex]);
		std::shared_ptr<PackageImpl>	nextPart;

		for (const std::shared_ptr<UML::Packages::Package> & package : parentNamespace->getNestedPackage())
			if (package->getName() == namePart)
			{
				nextPart	= std::dynamic_pointer_cast<PackageImpl>(package);
				break;
			}

		if (nextPart)
			parentNamespace	= nextPart;
		else if (namePart.find("()") != std::string::npos)
		{
			std::stringstream		intermediateName;
			std::string			separator;

			for (std::vector<std::string>::size_type i = 0; i <= namePartIndex; i++)
			{
				intermediateName << separator << fullyQualifiedName[i];
				separator	= "::";
			}

			std::shared_ptr<PackageImpl>	newPackage(std::make_shared<PackageImpl>());
			std::vector<std::string>
			  nameParts(fullyQualifiedName.begin(), fullyQualifiedName.begin() + (namePartIndex + 1));
			std::shared_ptr<NamespaceTuple>
			  namespaceTuple(new NamespaceTuple(intermediateName.str(), nameParts, newPackage));

			m_namespaces.push_back(namespaceTuple);
			newPackage->setName(namePart);
			newPackage->setNestingPackage(parentNamespace);
			newPackage->setOwner(parentNamespace);
			parentNamespace->addNestedPackage(newPackage);

			parentNamespace	= newPackage;
		}
		else
		{
			return std::shared_ptr<UML::CommonStructure::Namespace>();	// Must be a containing class
		}
	}

	return parentNamespace;
}

std::shared_ptr<UML::StructuredClassifiers::Class>
  TreeParserVisitor::findContainingClass(const std::vector<std::string> & fullyQualifiedName)
{
	if (fullyQualifiedName.size() == 1)
	{
		assert((false && "Attempted to find class in global namespace without first checking findContainingNamespace."));
	}

	std::shared_ptr<UML::Packages::Package>			parentNamespace(getGlobalNamespace());
	std::shared_ptr<UML::StructuredClassifiers::Class>	parentClass;
	std::vector<std::string>::size_type			namePartIndex(0);

	for (namePartIndex = 0; namePartIndex < (fullyQualifiedName.size()-1); namePartIndex++)
	{
		const std::string &			namePart(fullyQualifiedName[namePartIndex]);
		std::shared_ptr<UML::Packages::Package>	nextPart;

		for (const std::shared_ptr<UML::Packages::Package> & package : parentNamespace->getNestedPackage())
			if (package->getName() == namePart)
			{
				nextPart	= package;
				break;
			}

		if (nextPart)
			parentNamespace	= nextPart;
		else
		{
			for (const std::shared_ptr<UML::CommonStructure::Type> & type : parentNamespace->getOwnedType())
				if (type->getName() == namePart)
				{
					parentClass	= std::dynamic_pointer_cast<UML::StructuredClassifiers::Class>(type);
					break;
				}

			break;
		}
	}

	//
	// It's not clear why this should be necessary since the first time it was encountered was in parsing
	// a typedef within a class definition that could only be encountered after that class has been
	// processed...but it wasn't encountered.  This was std::queue::value_type being encountered before
	// std::queue was processed.
	//
	if (!parentClass)
	{
		std::stringstream	intermediateFQN;
		std::string		separator;

		for (std::vector<std::string>::size_type npi = 0; npi <= namePartIndex; npi++)
		{
			intermediateFQN << separator << fullyQualifiedName[npi];
			separator	= "::";
		}

		std::shared_ptr<ClassTuple>	intermediateType(findClass(intermediateFQN.str()));

		assert(!std::get<2>(*intermediateType) &&
		  "Class was not found in its namespace, but was found in the total class list.");

		std::shared_ptr<ClassImpl>	newClass(std::make_shared<ClassImpl>());
		std::get<2>(*intermediateType)	= newClass;
		parentClass			= newClass;
		newClass->setName(std::get<1>(*intermediateType).back());

		std::shared_ptr<PackageImpl>
		  containingNS(std::dynamic_pointer_cast<PackageImpl>(findContainingNamespace(std::get<1>(*intermediateType))));

		
		assert(containingNS && "Unable to find namespace for despite having just done that.");

		newClass->setOwner(containingNS);
		newClass->setNamespaceKW(containingNS);
		containingNS->addOwnedType(newClass);
	}

	for (++namePartIndex; namePartIndex < (fullyQualifiedName.size()-1); namePartIndex++)
	{
		const std::string &					namePart(fullyQualifiedName[namePartIndex]);
		std::shared_ptr<UML::Classification::Classifier>	nextPart;

		for (const std::shared_ptr<UML::Classification::Classifier> & nestedClass : parentClass->getNestedClassifier())
			if (nestedClass->getName() == namePart)
			{
				nextPart	= nestedClass;
				break;
			}

		if (nextPart)
			parentClass	= std::dynamic_pointer_cast<UML::StructuredClassifiers::Class>(nextPart);
		else
			assert(parentClass && "Containing class not found.");
	}

	assert(parentClass && "Containing class not found.  Is namespace instead of class.");

	return parentClass;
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

std::shared_ptr<UML::CommonStructure::Comment>
  TreeParserVisitor::getTypedefComment(const std::shared_ptr<UML::CommonStructure::Element> element)
{
	for (const std::shared_ptr<UML::CommonStructure::Comment> c : element->getOwnedComment())
		if (c->getBody().starts_with(TYPEDEF_COMMENT_START))
			return c;

	return std::shared_ptr<UML::CommonStructure::Comment>();
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Utilities
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Comment Parsing
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void TreeParserVisitor::extractConfigurationFromComments(clang::Decl * declaration)
{
	if (m_commentedFiles.find(m_context->getFullLoc(declaration->getBeginLoc()).getFileID()) != m_commentedFiles.end())
		return;

	clang::ASTContext &	localContext(declaration->getASTContext());

	if (const std::map<unsigned, clang::RawComment *> * rcl =
	  localContext.Comments.getCommentsInFile(m_context->getFullLoc(declaration->getBeginLoc()).getFileID()))
	{
		UMLConfig	config;

		m_commentedFiles.insert(m_context->getFullLoc(declaration->getBeginLoc()).getFileID());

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
				LOG4CXX_TRACE(logger, "\tRaw Comment A (" << comment.first << " = " <<
				  // This is just the relative directory.
				  // ((fullLocation.getFileEntry() && fullLocation.getFileEntry()->getDir()) ? 
				  //   fullLocation.getFileEntry()->getDir()->getName().str() : "<unspecified>") << "/" <<
				  // This is the relative directory with the filename.
				  (fullLocation.getFileEntryRef() ?
				    fullLocation.getFileEntryRef()->getName().str() :
				    "<unspecified>") <<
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
				  (fullLocation.getFileEntryRef() ? fullLocation.getFileEntryRef()->getName().str():"<unspecified>",
				  fullLocation.getLineNumber(),
				  fullLocation.getColumnNumber(),
				  endLocation.getLineNumber(),
				  endLocation.getColumnNumber(),
				  rc->getRawText(localContext.getSourceManager()).str());
				config.extractLocalFlags
				  (fullLocation.getFileEntryRef() ? fullLocation.getFileEntryRef()->getName().str():"<unspecified>",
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

	if (!config.getElisionFlag() && !cleanComment.str().empty())
	{
		m_comments[std::make_tuple(filename, startLineNumber, startColumnNumber, endLineNumber, endColumnNumber)] =
		  cleanComment.str();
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
	std::string	fullyQualifiedName(getPseudoQualifiedName(declaration));	// in place of getQualifiedNameAsString

	LOG4CXX_TRACE(logger, "Namespace " << name << " is " << fullyQualifiedName);

	std::shared_ptr<PackageImpl> existingPackage(dynamic_pointer_cast<PackageImpl>(findNamespace(fullyQualifiedName)));

	if (existingPackage)
	{
		(void )appendLocationCommentOnce(existingPackage, m_context->getFullLoc(declaration->getBeginLoc()), "");
		return true;
	}

	//
	// Use this to flag the original in the location comment: declaration->isOriginalNamespace())
	//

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
	  containingNS(std::dynamic_pointer_cast<PackageImpl>(findContainingNamespace(nameParts)));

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

	(void )appendLocationCommentOnce(newPackage, m_context->getFullLoc(declaration->getBeginLoc()), "");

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

		LOG4CXX_TRACE(logger, "Namespace:  " << std::get<2>(*p)->getName() << "\n" <<
		  (comment ? comment->getBody() : ""));
	}

	LOG4CXX_TRACE(logger, "");

	listNamespaces(std::get<2>(*m_namespaces[0]), 0);
}

void TreeParserVisitor::listNamespaces(std::shared_ptr<const UML::CommonStructure::Namespace> package, unsigned indents) const
{
	std::stringstream	indentation;

	for (int i = 0; i < indents; i++)
		indentation << "\t";

	std::shared_ptr<UML::CommonStructure::Comment>	comment(getLocationComment(package));

	LOG4CXX_TRACE(logger, indentation.str() << "Namespace:  " << package->getName() << "\n" <<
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
			LOG4CXX_ERROR(logger, "NULL CLASS FOUND:  " << std::get<0>(*c));
			continue;
		}
		classes.emplace_back(std::get<2>(*c));
	}

	return classes;
}

//
// This function is necessary to consistently develop reference qualified names for "normal" class definitions
// and also class definitions that appear inside of function definitions.  The latter are not referencible outside
// of those functions, but need to be consistently managed in this documentary context.
//
std::string TreeParserVisitor::getPseudoQualifiedName(const clang::NamedDecl * decl) const
{
	std::vector<std::string> parts;

	const clang::DeclContext *	ctx = decl->getDeclContext();

	while (ctx)
	{
		if (const auto * named = dyn_cast<clang::NamedDecl>(ctx))
		{
			std::string name = named->getNameAsString();

			if (!name.empty())
			{
				if (const auto * function = dyn_cast<clang::FunctionDecl>(ctx))
					parts.push_back(name + "()");
				else
					parts.push_back(name);

			}
			else if (isa<clang::FunctionDecl>(named))
			{
				// Anonymous or unnamed function context
				parts.push_back("<anonymous func>");
			}
		}

		ctx = ctx->getParent();
	}

	std::reverse(parts.begin(), parts.end());

	std::string	fullName;

	for (const auto & p : parts)
	{
		fullName	+= p + "::";
	}

	fullName	+= decl->getNameAsString();

	return fullName;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Namespace Parsing
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Class Parsing
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

bool TreeParserVisitor::VisitCXXRecordDecl(clang::CXXRecordDecl * declaration)
{
	extractConfigurationFromComments(declaration);

	std::string	name(declaration->getNameAsString());
	std::string			fullyQualifiedName(getPseudoQualifiedName(declaration));

	if (name.empty())
	{
		if (declaration->isAnonymousStructOrUnion() && declaration->getTypedefNameForAnonDecl())
		{
			name	= declaration->getTypedefNameForAnonDecl()->getNameAsString();
		}
		else
		{
			name	= declaration->getQualifiedNameAsString();
		}

		std::size_t qLoc(name.rfind("::"));

		if (qLoc != std::string::npos)
			name	= name.substr(qLoc + 2);

		if (name.starts_with("(anonymous ") || name.starts_with("(unnamed "))
			name	= "<anonymous_" + std::to_string(anonymousClassCount++) + ">";

		if (fullyQualifiedName.empty() || fullyQualifiedName.back() == ':')
			fullyQualifiedName.append(name);
	}

	std::shared_ptr<ClassTuple>	classTuple(findClass(fullyQualifiedName));

	LOG4CXX_TRACE(logger, "Class " << name << " is " << fullyQualifiedName);

#if (0)	// Full Location Example
	clang::FullSourceLoc		fullLocation(m_context->getFullLoc(declaration->getBeginLoc()));

	if (fullLocation.isValid())
//		llvm::outs() << "Found declaration of " << getPseudoQualifiedName(declaration) << " at " <<
		LOG4CXX_ERROR(logger, "Found declaration of " << getPseudoQualifiedName(declaration).data() << " at " <<
		  ((fullLocation.getFileEntry() && fullLocation.getFileEntry()->getDir()) ? 
		    fullLocation.getFileEntry()->getDir()->getName().data() : "<unspecified>") << "/" <<
		  (fullLocation.getFileEntry() ? fullLocation.getFileEntry()->getName().data() : "<unspecified>") << ":" <<
		  fullLocation.getSpellingLineNumber() << ":" <<
		  fullLocation.getSpellingColumnNumber() << " (" <<
		  fullLocation.getLineNumber() << ":" <<
		  fullLocation.getColumnNumber() << ")\n");
#endif

	const clang::FullSourceLoc &	beginLocation(m_context->getFullLoc(declaration->getBeginLoc()));
	const clang::FullSourceLoc &	endLocation(m_context->getFullLoc(declaration->getEndLoc()));
	std::shared_ptr<ClassImpl>	newClass;

	if (!std::get<2>(*classTuple))
	{
		newClass			= std::make_shared<ClassImpl>();
		std::get<2>(*classTuple)	= newClass;
		newClass->setName(name);

		//
		// Record the first location that we find in case all that we encounter for a class are forward
		// declarations.  Reset this location in the full initialization below if we do find the full
		// definition.
		//
		if (std::get<0>(UMLConfig().getLocation(newClass)).empty())
			UMLConfig().recordLocation(newClass, beginLocation, endLocation);
	}
	else
		newClass	= std::get<2>(*classTuple);

	if (!appendLocationCommentOnce(newClass, m_context->getFullLoc(declaration->getBeginLoc()),
	  declaration->isCompleteDefinition() ? " [Full]" : ""))
		return true;

	addHeaderComment(newClass, m_context->getFullLoc(declaration->getBeginLoc()));

	if (!declaration->isCompleteDefinition())
		return true;

	initializeClassOwnership(newClass, std::get<1>(*classTuple));

	if (declaration->isUnion())
		newClass->addStereotype(std::make_shared<StereotypeUnion>());

	UMLConfig().recordLocation(newClass, beginLocation, endLocation);
	addGeneralizations(newClass, declaration);
	addTemplateParameters(newClass, declaration->getDescribedClassTemplate());
	addPendingFriends(classTuple);
	addFriends(newClass, declaration);
	addAttributes(newClass, declaration);
	addOperations(newClass, declaration);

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

	LOG4CXX_TRACE(logger, "\t\t" << declaration->getNumBases() << " base classes");

	for (const clang::CXXBaseSpecifier & base : declaration->bases())
	{
		auto [baseClass, baseClassName]		= getClassFromType(base.getType());
		UML::CommonStructure::VisibilityKind	visibility(getVisibilityFromAccessSpecifier(base.getAccessSpecifier()));
		bool					isVirtual(base.isVirtual());

		makeGeneralization(newClass, std::dynamic_pointer_cast<ClassImpl>(baseClass), visibility, isVirtual);

		if (!baseClass)
			m_unresolvedGeneralizations.emplace_back(baseClassName,
			  std::dynamic_pointer_cast<GeneralizationImpl>(newClass->getGeneralization().back()));
	}
}

void TreeParserVisitor::initializeClassOwnership(std::shared_ptr<ClassImpl> newClass, const std::vector<std::string> & fqn,
  bool imagineLocation)
{
	std::shared_ptr<PackageImpl>	containingNS(std::dynamic_pointer_cast<PackageImpl>(findContainingNamespace(fqn)));

	if (containingNS)
	{
		newClass->setOwner(containingNS);
		newClass->setNamespaceKW(containingNS);
		containingNS->addOwnedType(newClass);

		//
		// The imagineLocation blocks are for use of this function in imagineClass, which has an integrated
		// and abbreviated form of location comment initialization from the more complete class creators.
		//
		if (imagineLocation)
		{
			std::shared_ptr<UML::CommonStructure::Comment>	ownerComment(getLocationComment(containingNS));
			ownerComment->addAnnotatedElement(newClass);
		}
	}
	else
	{
		std::shared_ptr<ClassImpl>	containingClass(std::dynamic_pointer_cast<ClassImpl>(findContainingClass(fqn)));

		if (containingClass)
		{
			newClass->setOwner(containingClass);
			newClass->setNamespaceKW(containingClass);
			containingClass->addNestedClassifier(newClass);

			if (imagineLocation)
			{
				std::shared_ptr<UML::CommonStructure::Comment>	ownerComment(getLocationComment(containingClass));
				ownerComment->addAnnotatedElement(newClass);
			}
		}
	}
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
		case clang::Type::Typedef:
		{
			clang::QualType		canonicalType
			  (nnSpec->getAsType()->getAs<clang::TypedefType>()->getDecl()->getUnderlyingType().getCanonicalType());

			if (canonicalType->isClassType() ||
			  canonicalType->isRecordType() ||
			  canonicalType->isUnionType() ||
			  canonicalType->isStructureType())
			{
				clang::CXXRecordDecl *	decl(canonicalType->getAsCXXRecordDecl());
				return std::make_tuple(getPseudoQualifiedName(decl), decl);
			}
			else if (canonicalType->getTypeClass() == clang::Type::TemplateSpecialization)
			{
				const clang::TemplateSpecializationType *
				  tsType(canonicalType->getAs<clang::TemplateSpecializationType>());
				clang::TemplateDecl *		templateDecl(tsType->getTemplateName().getAsTemplateDecl());
				clang::ClassTemplateDecl *
				  templateClassDecl(dynamic_cast<clang::ClassTemplateDecl *>(templateDecl));
				clang::CXXRecordDecl *	templateClass(templateClassDecl ?
				  templateClassDecl->getTemplatedDecl() : nullptr);

				return std::make_tuple(getPseudoQualifiedName(templateClass), templateClass);
			}
			else
				return std::make_tuple(std::string("Undeclared typedef ") + nnSpec->getAsType()->getTypeClassName(),
				  nullptr);
		}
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
				LOG4CXX_TRACE(logger, "C1 Elaborated " << "<unknown>" << " contains " <<
				  elaboratedType->getNamedType()->getTypeClassName());
				assert(false && "Unexpected elaborated type in qualified name search.");
			}
		}
		default:
			return "UnknownTemplateSpecialization";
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
		return getPseudoQualifiedName(templateClass);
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
				assert(false && "Unexpected elaborated type in type declaration search.");
			}
		}
		default:
			return nullptr;
		}
	}
	else
	{
		const clang::TemplateDecl *	templateDecl(type->getTemplateName().getAsTemplateDecl());
		const clang::ClassTemplateDecl *templateClassDecl(dynamic_cast<const clang::ClassTemplateDecl *>(templateDecl));

		return templateClassDecl ? templateClassDecl->getTemplatedDecl() : nullptr;
	}
}

void TreeParserVisitor::addTemplateParameters(std::shared_ptr<UML::StructuredClassifiers::Class> newClass,
  clang::ClassTemplateDecl * declaration) const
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

		LOG4CXX_TRACE(logger, "\t\tTemplate Parameter:  " << name << " in " << newClass->getName());

		std::shared_ptr<TemplateParameterImpl>	umlTemplateParameter(std::make_shared<TemplateParameterImpl>());
		std::shared_ptr<PropertyImpl>		parameteredElement(std::make_shared<PropertyImpl>());

		parameteredElement->setName(!name.empty() ? name : "<anonymous>");
		umlTemplateParameter->setSignature(templateSignature);
		umlTemplateParameter->setOwnedParameteredElement(parameteredElement);
		templateSignature->addOwnedParameter(umlTemplateParameter);
	}
}

//
// Get the class template parameters for the method by querying its base class.
//
void TreeParserVisitor::addTemplateParameters(std::shared_ptr<OperationImpl> op, clang::FunctionTemplateDecl * declaration)
  const
{
	if (!declaration || !(declaration = declaration->getCanonicalDecl()))
		return;

	clang::TemplateParameterList *	parameterList(declaration->getTemplateParameters());

	if (!parameterList)
		return;

	std::shared_ptr<TemplateSignatureImpl>	templateSignature(std::make_shared<TemplateSignatureImpl>());

	op->setOwnedTemplateSignature(templateSignature);
	templateSignature->setTemplateKW(op);

	for (clang::NamedDecl * parameter : parameterList->asArray())
	{
		std::string				name(parameter->getNameAsString());

		LOG4CXX_TRACE(logger, "\t\tTemplate Parameter:  " << name << " in " << op->getName());

		std::shared_ptr<TemplateParameterImpl>	umlTemplateParameter(std::make_shared<TemplateParameterImpl>());
		std::shared_ptr<PropertyImpl>		parameteredElement(std::make_shared<PropertyImpl>());

		parameteredElement->setName(!name.empty() ? name : "<anonymous>");
		umlTemplateParameter->setSignature(templateSignature);
		umlTemplateParameter->setOwnedParameteredElement(parameteredElement);
		templateSignature->addOwnedParameter(umlTemplateParameter);
	}
}

void TreeParserVisitor::addTemplateArguments(std::shared_ptr<OperationImpl> op, const clang::TemplateArgumentList * arguments)
{
	if (!arguments || !op->getOwnedTemplateSignature() || !arguments)
		return;

	std::shared_ptr<TemplateBindingImpl>	binding(new TemplateBindingImpl);

	op->addTemplateBinding(binding);
	binding->setBoundElement(op);
	binding->setSignature(op->getOwnedTemplateSignature());

	unpackTemplateArguments(op, binding, arguments->asArray());
}

void TreeParserVisitor::addTemplateArguments(std::shared_ptr<UML::Interactions::Interaction> interaction,
  const clang::TemplateArgumentList * arguments)
{
	if (!arguments || !interaction->getOwnedTemplateSignature() || !arguments)
		return;

	std::shared_ptr<TemplateBindingImpl>	binding(new TemplateBindingImpl);

	interaction->addTemplateBinding(binding);
	binding->setBoundElement(interaction);
	binding->setSignature(interaction->getOwnedTemplateSignature());

	unpackTemplateArguments(interaction, binding, arguments->asArray());
}

const clang::TemplateArgumentList * TreeParserVisitor::getClassTemplateArguments(const clang::CXXRecordDecl * c)
{
	switch(c->getTemplateSpecializationKind())
	{
	case clang::TSK_Undeclared:
		return nullptr;
	case clang::TSK_ImplicitInstantiation:
	case clang::TSK_ExplicitInstantiationDeclaration:
	case clang::TSK_ExplicitInstantiationDefinition:
		if (const clang::ClassTemplateSpecializationDecl * specialization =
		  clang::dyn_cast<clang::ClassTemplateSpecializationDecl>(c))
			return &specialization->getTemplateInstantiationArgs();
		else
			return nullptr;
	case clang::TSK_ExplicitSpecialization:
		if (const clang::ClassTemplateSpecializationDecl * specialization =
		  clang::dyn_cast<clang::ClassTemplateSpecializationDecl>(c))
			return &specialization->getTemplateArgs();
		else
			return nullptr;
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
			auto [friendClass, friendClassName]	= getClassFromType(friendType->getType());

			LOG4CXX_TRACE(logger, __FUNCTION__ << ":  Friend declaration with type " << friendClassName);

			if (friendClass)
				addDependencyToClass(newClass, friendClass, std::make_shared<StereotypeFriend>());
			else
				m_pendingFriends.insert( { friendClassName, { newClass, std::make_shared<StereotypeFriend>() } } );
		}
		else if (clang::NamedDecl * friendDecl = frnd->getFriendDecl())
		{
#if (0)  // Uncomment this in the future for parsing out function friends, but not now since there isn't a ready way to show this in PlantUML.
			if (clang::CXXMethodDecl * funcDecl = dyn_cast<clang::CXXMethodDecl>(friendDecl))
			{
			}
			else if (clang::FunctionDecl * funcDecl = dyn_cast<clang::FunctionDecl>(friendDecl))
			{
			}
			else if (clang::FunctionTemplateDecl * funcDecl = dyn_cast<clang::FunctionTemplateDecl>(friendDecl))
			{
				// Use addTemplateParameters here.
				clang::FunctionDecl *	templateDecl(funcDecl->getTemplatedDecl());
				clang::FunctionDecl *	specialization(funcDecl->findSpecialization());
			}
			else
				LOG4CXX_TRACE(logger, __FUNCTION__ << ":  Unknown friend declaration " << friendDecl->getNameAsString());
#endif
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
  std::shared_ptr<UML::CommonStructure::Type> dependentType,
  std::shared_ptr<UML::Packages::Stereotype> stereotype)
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

	if (stereotype)
		dependency->addStereotype(stereotype);

	if (std::shared_ptr<ClassImpl> c = std::dynamic_pointer_cast<ClassImpl>(containerType))
		c->addClientDependency(dependency);
	else if (std::shared_ptr<ClassifierImpl> c = std::dynamic_pointer_cast<ClassifierImpl>(containerType))
		c->addClientDependency(dependency);
}

void TreeParserVisitor::addPendingFriends(std::shared_ptr<ClassTuple> oldFriend)
{
	auto	multimapRange(m_pendingFriends.equal_range(std::get<0>(*oldFriend)));

	for (std::multimap<std::string, std::pair<std::shared_ptr<ClassImpl>, std::shared_ptr<UML::Packages::Stereotype>>>::iterator
	  i=multimapRange.first;
	  i!=multimapRange.second;
	  i++)
	{
		LOG4CXX_TRACE(logger, "\t\tRestoring " << std::get<0>(*oldFriend) << " as friend to " <<i->second.first->getName());
		addDependencyToClass(i->second.first, std::get<2>(*oldFriend), i->second.second);
	}

	m_pendingFriends.erase(multimapRange.first, multimapRange.second);
}

void TreeParserVisitor::addAttributes(std::shared_ptr<ClassImpl> newClass, clang::CXXRecordDecl * declaration)
{
	if (declaration->field_empty())
		return;

	for (clang::FieldDecl * attrDecl : declaration->fields())
	{
		attrDecl				= attrDecl->getCanonicalDecl();
		std::string				name((attrDecl->isBitField() && attrDecl->isUnnamedBitfield()) ?
							  "<unnamed>" : attrDecl->getNameAsString());
		UML::CommonStructure::VisibilityKind	visibility(getVisibilityFromAccessSpecifier(attrDecl->getAccess()));
		clang::QualType				fieldQualType(attrDecl->getType());
		auto [fieldType, fullTypeName, cardinality]	= buildType(fieldQualType, newClass);

		LOG4CXX_TRACE(logger, "\t\tAdding attribute:  '" << name << "' : '" <<
		  fullTypeName << "' <" << cardinality << "> = " <<
		  fieldType.get());

		std::shared_ptr<AttributeImpl>	attribute(std::make_shared<AttributeImpl>());

		//
		// I don't think that we care about this...
		//
		// bool					isAnonymous(attrDecl->isAnonymousStructOrUnion());

		if (attrDecl->isMutable())
		{
			attribute->addStereotype(std::make_shared<StereotypeMutable>());
		}

		if (attrDecl->isBitField())
		{
			std::stringstream	expression;

			expression << " : ";
			buildExpression(newClass, expression, attrDecl->getBitWidth());

			fieldType->setName(fieldType->getName() + expression.str());
		}

		attribute->setName(name);

		if (fieldType)
		{
			attribute->setType(fieldType);
		}
		else
			attribute->setType(makeSimpleType("<anonymous_type>"));

		if (attrDecl->hasInClassInitializer())
		{
			std::stringstream	expression;

			buildExpression(newClass, expression, attrDecl->getInClassInitializer());
			attribute->setDefaultValue(std::make_shared<StringValueSpecification>(expression.str()));
		}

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
		bool	isVirtual(methodDecl->isPureVirtual());
		bool	isDefined(methodDecl->isDefined());

		methodDecl	= methodDecl->getCanonicalDecl();

		extractConfigurationFromComments(methodDecl);

		std::string	functionName(methodDecl->getNameAsString());
		size_t		templateStart(functionName.find('<'));

		//
		// [Some?] templated methods ALWAYS have their template parameters appended to the name string.  Remove that.
		//
		if (templateStart != std::string::npos)
			functionName	= functionName.substr(0, templateStart);

		auto [resultType, resultTypeName, resultCardinality]	= buildType(methodDecl->getReturnType(), newClass);

		std::shared_ptr<OperationImpl>	op(buildOperation(functionName, resultType, newClass, methodDecl));

		op->setVisibility(getVisibilityFromAccessSpecifier(methodDecl->getAccess()));
		op->setLower(resultCardinality == "*" ? 0 : 1);
		op->setIsAbstract(isVirtual);
		op->setUpper
		  (resultCardinality == "*" ? std::numeric_limits<unsigned>::max() : std::atoi(resultCardinality.c_str()));

		//
		// Someday if there are more stereotypes than this, modify UMLExporter::addStereotypeComments to
		// examine all of them and tell them apart and generate a single, more complex comment for all of them.
		//
		if (declaration->isImplicit())
			op->addStereotype(std::make_shared<StereotypeImplicit>());

//		buildFunctionBody(newClass, op, methodDecl);
//		addExpressions(methodDecl (??), std::string());
	}
}

std::shared_ptr<OperationImpl> TreeParserVisitor::buildOperation(const std::string & functionName,
  std::shared_ptr<UML::CommonStructure::Type> resultType,
  std::shared_ptr<UML::StructuredClassifiers::Class> parentClass,
  const clang::FunctionDecl * functionDecl)
{
	std::shared_ptr<OperationImpl>	op(std::make_shared<OperationImpl>());

	op->setName(functionName);

	if (resultType)
	{
		op->setType(resultType);
	}
	else
	{
		// Presumably a constructor
		op->setType(makeSimpleType("void"));
	}

	addTemplateParameters(op, functionDecl->getPrimaryTemplate());
	addTemplateArguments(op, functionDecl->getTemplateSpecializationArgs());
	if (functionDecl->getTemplateSpecializationInfo())
		addTemplateArguments(op, functionDecl->getTemplateSpecializationInfo()->TemplateArguments);

	op->setOwner(parentClass);
	op->setClassKW(parentClass);
	parentClass->addOwnedOperation(op);

	bool isFirstArg(true);

	for (clang::ParmVarDecl * parmDecl : functionDecl->parameters())
	{
		std::string	parmName(parmDecl->getNameAsString());
		auto [parmType, parmTypeName, parmCardinality]	= buildType(parmDecl->getType(), parentClass);

		if (isFirstArg || parmTypeName != "void" || parmCardinality != "1")
		{
			std::shared_ptr<ParameterImpl>	p(std::make_shared<ParameterImpl>());

			if (parmTypeName.contains("const"))
				p->setDirection(UML::Classification::IN);
			else if (parmTypeName.contains("&"))
				p->setDirection(UML::Classification::INOUT);
			else
				p->setDirection(UML::Classification::IN);

			p->setName(parmName.empty() ? "_" : parmName);
			p->setType(parmType);

			clang::Expr *	defaultValue(parmDecl->getDefaultArg());

			if (defaultValue)
			{
				std::stringstream	valueStream;

				buildExpression(parentClass, valueStream, defaultValue);
				p->setDefaultKW(valueStream.str());
			}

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

	return op;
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
	std::shared_ptr<ClassifierImpl>	newType(std::make_shared<ClassifierImpl>());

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
			//
			// Uncomment this to assume that pointers are pointing to C-style arrays with '*' cardinality.
			//
			// isMaxCardinality	= true;

			baseType= pType->castAs<clang::PointerType>()->getPointeeType();
			pType	= baseType.getTypePtr();
			// recursively call this if-sequence with QualType pointerType->getPointeeType()
		}
		else if (pType->isReferenceType())
		{
			prefix			+= buildQualifierString(baseType) + "&";

			baseType= pType->castAs<clang::ReferenceType>()->getPointeeType();
			pType	= baseType.getTypePtr();
			// recursively call this if-sequence with QualType referenceType->getPointeeType()
		}
		else if (pType->isMemberPointerType())
		{
			prefix			+= buildQualifierString(baseType) + "*";
			//
			// Uncomment this to assume that pointers are pointing to C-style arrays with '*' cardinality.
			//
			// isMaxCardinality	= true;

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
		LOG4CXX_TRACE(logger, "Descending paren around function pointer.");
		clang::QualType	parenType(baseType->castAs<clang::ParenType>()->getInnerType());

		return buildType(parenType, containerType);
	}
	else if (baseType->getTypeClass() == clang::Type::Typedef)
	{
		LOG4CXX_TRACE(logger, "Descending typedef around because of getTypeClass.");
		clang::QualType	tdType(baseType->castAs<clang::TypedefType>()->getDecl()->getCanonicalDecl()->getUnderlyingType());
		auto		tdTuple(buildType(tdType, containerType));
		std::string	alias(getPseudoQualifiedName(baseType->castAs<clang::TypedefType>()->getDecl()));

		std::shared_ptr<ClassTuple>	aliasTuple(mergeAliasIntoType(alias, std::get<0>(tdTuple),
						  baseType->castAs<clang::TypedefType>()->getDecl()));

		std::get<0>(tdTuple)	= std::get<2>(*aliasTuple);
		std::get<1>(tdTuple)	= std::get<0>(*aliasTuple);

		return tdTuple;
	}
	else if (const clang::TypedefType * tdt = baseType->getAs<clang::TypedefType>())
	{
		LOG4CXX_TRACE(logger, "Descending typedef around because of dyn_cast<TypedefType>.");
		clang::QualType	tdType(tdt->getDecl()->getUnderlyingType());
		auto		tdTuple(buildType(tdType, containerType));
		std::string	alias(getPseudoQualifiedName(tdt->getDecl()));

		if (!std::get<0>(tdTuple))
		{
			std::get<0>(tdTuple)	= std::make_shared<ClassImpl>();
			std::get<0>(tdTuple)->setName("(anonymous)");
		}

		std::shared_ptr<ClassTuple>	aliasTuple(mergeAliasIntoType(alias, std::get<0>(tdTuple), tdt->getDecl()));

		std::get<0>(tdTuple)	= std::get<2>(*aliasTuple);
		std::get<1>(tdTuple)	= std::get<0>(*aliasTuple);

		return tdTuple;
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
		else if (baseType->getTypeClass() == clang::Type::Elaborated)
		{
			const clang::ElaboratedType *	elaboratedType(baseType->castAs<clang::ElaboratedType>());

			return buildType(elaboratedType->getNamedType(), containerType);
		}
		else if (baseType->getTypeClass() != clang::Type::FunctionNoProto)
		{
			// TODO:  This TypeClass might be AttributedType, but something else TBD, also.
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
		auto [membersClass, membersClassName]	= getClassFromType(memberType->getCanonicalTypeInternal());

		prefix					+= membersClassName + "::";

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

		fullyQualifiedName	= getPseudoQualifiedName(baseClass);

		LOG4CXX_TRACE(logger, "Descending class/record/union/struct " << fullyQualifiedName);

		const clang::TemplateSpecializationType *	tsType(baseType->getAs<clang::TemplateSpecializationType>());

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

			LOG4CXX_TRACE(logger, "Descending class branch Template Specialization not sugared. " << fullyQualifiedName);

			if (umlType)
			{
				auto	baseTemplateClassifier(std::dynamic_pointer_cast<UML::Classification::Classifier>(umlType));

				if (baseTemplateClassifier && baseTemplateClassifier->getOwnedTemplateSignature())
					umlType				= makeTemplateInstantiation(umlType, tsType);
				else
				{
					LOG4CXX_TRACE(logger,
					  "Class Template Specialization without parameters???  " << fullyQualifiedName);
				}
			}
			else
			{
				LOG4CXX_TRACE(logger, "Unknown template specialization " << baseType->getTypeClassName());

				fullyQualifiedName	= baseType->getTypeClassName();
				umlType			= makeSimpleType(fullyQualifiedName);
			}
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
		umlType	= makeSimpleType(fullyQualifiedName = "void *");
	}
	else if (baseType->isBuiltinType())
	{
		const clang::BuiltinType *	builtinType(baseType->castAs<clang::BuiltinType>());

		fullyQualifiedName	= computeBuiltinTypeName(builtinType);
		umlType			= makeSimpleType(fullyQualifiedName);
	}
	else if (baseType->isDecltypeType())
	{
		LOG4CXX_TRACE(logger, "Descending decltype.");

		const clang::DecltypeType *	decltypeType(baseType->castAs<clang::DecltypeType>());

		//
		// None of the Decltype or Elaborated types so far encountered in testing have been
		// wrapped in their own pointer, reference, etc., types, so it's apparently safe to discard
		// them here and just return the underlying types directly.
		//
		return buildType(decltypeType->getUnderlyingType(), containerType);
	}
	else if (baseType->getTypeClass() == clang::Type::Elaborated)
	{
		LOG4CXX_TRACE(logger, "Descending elaborated type.");

		const clang::ElaboratedType *	elaboratedType(baseType->castAs<clang::ElaboratedType>());

		return buildType(elaboratedType->getNamedType(), containerType);
	}
	else if (baseType->isTemplateTypeParmType())
	{
		LOG4CXX_TRACE(logger, "Descending TemplateTypeParm.");

		const clang::TemplateTypeParmType *	ttpType(baseType->castAs<clang::TemplateTypeParmType>());

		if (ttpType->getDecl())
			umlType	= makeSimpleType(fullyQualifiedName = ttpType->getDecl()->getNameAsString());
		else if (ttpType->isParameterPack())
			umlType	= makeSimpleType(fullyQualifiedName = "...");
		else
			umlType	= makeSimpleType(fullyQualifiedName = "<unspecified>");
	}
	else if (baseType->getTypeClass() == clang::Type::DependentName)
	{
		LOG4CXX_TRACE(logger, "Descending DependentName.");

		const clang::DependentNameType *	ttpType(baseType->castAs<clang::DependentNameType>());

		if (ttpType->getIdentifier())
			umlType	= makeSimpleType(fullyQualifiedName = ttpType->getIdentifier()->getNameStart());
		else
			umlType	= makeSimpleType(fullyQualifiedName = ttpType->getTypeClassName());
	}
	else if (baseType->getTypeClass() == clang::Type::InjectedClassName)
	{
		LOG4CXX_TRACE(logger, "Descending Injected class name.");

		const clang::InjectedClassNameType *	icnType(baseType->castAs<clang::InjectedClassNameType>());

		assert(icnType->getDecl() && icnType->getInjectedTST() &&
		  "Injected class name type without decl or specialization.");

		const clang::CXXRecordDecl *	baseClass(icnType->getDecl());

		fullyQualifiedName	= getPseudoQualifiedName(baseClass);

		std::shared_ptr<TreeParserVisitor::ClassTuple> existingType(findClass(fullyQualifiedName));

		auto	baseTemplateClassifier
		  (std::dynamic_pointer_cast<UML::Classification::Classifier>(std::get<2>(*existingType)));

		if (baseTemplateClassifier && baseTemplateClassifier->getOwnedTemplateSignature())
		{
			umlType	= makeTemplateInstantiation(std::get<2>(*existingType), icnType->getInjectedTST());
		}
		else
		{
			if (std::get<2>(*existingType))
			{
				LOG4CXX_TRACE(logger,
				  "Partially instantiated template without its parameters???  " << fullyQualifiedName);
				umlType	= std::get<2>(*existingType);
			}
			else
				umlType	= makeSimpleType(fullyQualifiedName);
//			umlType	= makeTemplateInstantiation(makeSimpleType(fullyQualifiedName), icnType->getInjectedTST());
		}

		addDependencyToClass(containerType, umlType);
	}
	else if (baseType->getTypeClass() == clang::Type::TemplateSpecialization)
	{
		const clang::TemplateSpecializationType *	tsType(baseType->getAs<clang::TemplateSpecializationType>());

		//
		// There used to be a call here to call buildType recursively on basetype->desugar(), but this appears
		// to take us back to the template instead of the template instantiation.
		//
		LOG4CXX_TRACE(logger, "Descending Template Specialization not sugared.");

		std::tie(umlType, fullyQualifiedName)	= getTemplateFromName(tsType->getTemplateName());

		if (umlType)
		{
			auto	baseTemplateClassifier(std::dynamic_pointer_cast<UML::Classification::Classifier>(umlType));

			if (baseTemplateClassifier && baseTemplateClassifier->getOwnedTemplateSignature())
				umlType				= makeTemplateInstantiation(umlType, tsType);
			else
				LOG4CXX_TRACE(logger, "Template Specialization without parameters???  " << fullyQualifiedName);
		}
		else
		{
			LOG4CXX_TRACE(logger, "Unknown template specialization " << baseType->getTypeClassName());

			fullyQualifiedName	= baseType->getTypeClassName();
			umlType			= makeSimpleType(fullyQualifiedName);
		}
	}
	else
	{
		LOG4CXX_TRACE(logger, "Unknown attribute type " << baseType->getTypeClassName());

		fullyQualifiedName	= baseType->getTypeClassName();
		umlType			= makeSimpleType(fullyQualifiedName);
	}

	return {umlType, prefix + fullyQualifiedName + suffix, isMaxCardinality ? "*" : std::to_string(upperCardinality)};
} // buildType

std::shared_ptr<TreeParserVisitor::ClassTuple> TreeParserVisitor::mergeAliasIntoType(std::string alias,
  std::shared_ptr<UML::CommonStructure::Type> type,
  clang::TypedefNameDecl * declaration)
{
	std::shared_ptr<ClassTuple>	aliasType(findClass(alias));

	if (!std::get<2>(*aliasType))
	{
		std::shared_ptr<ClassImpl>	newClass(std::make_shared<ClassImpl>());
		std::get<2>(*aliasType)		= newClass;
		newClass->setName(std::get<1>(*aliasType).back());

		std::shared_ptr<UML::Classification::Substitution>
		  substitution(std::make_shared<UML::Classification::Substitution>());

		substitution->setContract(std::dynamic_pointer_cast<UML::Classification::Classifier>(type));
		substitution->setSubstitutingClassifier(newClass);
		newClass->addSubstitution(substitution);
		initializeClassOwnership(newClass, std::get<1>(*aliasType));
		appendLocationCommentOnce(newClass, m_context->getFullLoc(declaration->getBeginLoc()), "");
	}

	mergeTypedefComment(aliasType, declaration);

	return aliasType;
}

std::string TreeParserVisitor::computeBuiltinTypeName(const clang::BuiltinType * builtinType) const
{
	//
	// Need to do this switch because simply using getNameAsCString returns names like "_Bool" instead of "bool" for
	// some types..
	//
	switch(builtinType->getKind())	// Types from /usr/lib/llvm*/include/clang/AST/BuiltinTypes.def
	{
	case clang::BuiltinType::Bool:
		return "bool";
	case clang::BuiltinType::Char_U:
	case clang::BuiltinType::UChar:
		return "unsigned char";
	case clang::BuiltinType::WChar_U:
		return "unsigned wchar_t";
	case clang::BuiltinType::WChar_S:
		return "signed wchar_t";
	case clang::BuiltinType::Char8:
		return "char8_t";
	case clang::BuiltinType::Char16:
		return "char16_t";
	case clang::BuiltinType::Char32:
		return "char32_t";
	case clang::BuiltinType::UShort:
		return "unsigned short";
	case clang::BuiltinType::UInt:
		return "unsigned int";
	case clang::BuiltinType::ULong:
		return "unsigned long";
	case clang::BuiltinType::UInt128:
		return "unsigned long long int";
	case clang::BuiltinType::ULongLong:
		return "unsigned long long";
	case clang::BuiltinType::Char_S:
		return "signed char";
	case clang::BuiltinType::SChar:
		return "char";
	case clang::BuiltinType::Short:
		return "short";
	case clang::BuiltinType::Int:
		return "int";
	case clang::BuiltinType::Long:
		return "long";
	case clang::BuiltinType::LongLong:
		return "long long";
	case clang::BuiltinType::Int128:
		return "long long int";
	case clang::BuiltinType::Float:
		return "float";
	case clang::BuiltinType::Double:
		return "double";
	case clang::BuiltinType::LongDouble:
		return "long double";
	case clang::BuiltinType::NullPtr:
		return "std::nullptr_t";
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
	case clang::BuiltinType::Float16:
	case clang::BuiltinType::BFloat16:
	case clang::BuiltinType::Float128:
	case clang::BuiltinType::Ibm128:
	default:	// 186 other candidates...
	{
		clang::LangOptions		langOptions;

		langOptions.CPlusPlus	= 1;

		clang::PrintingPolicy		printingPolicy(langOptions);

		return builtinType->getNameAsCString(printingPolicy);
	}
	}
}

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
		  fullyQualifiedName(templateClass ? getPseudoQualifiedName(templateClass) : "UNNAMED");
		std::shared_ptr<ClassTuple>	rootClass(findClass(fullyQualifiedName));

		//
		// If we've found a template instantiation with this name get the reference to the bound template instead.
		//
		if (std::get<2>(*rootClass) &&
		  !std::get<2>(*rootClass)->getTemplateBinding().empty() &&
		  std::dynamic_pointer_cast<ClassImpl>(std::get<2>(*rootClass)->getTemplateBinding()[0]->getBoundElement()))
			std::get<2>(*rootClass)	=
			  std::dynamic_pointer_cast<ClassImpl>(std::get<2>(*rootClass)->getTemplateBinding()[0]->getBoundElement());

		LOG4CXX_TRACE(logger, "\t\t\t\tTemplate from name " << fullyQualifiedName);

		return std::make_tuple(std::get<2>(*rootClass), fullyQualifiedName);
	}
	case clang::TemplateName::QualifiedTemplate:
	{
		const clang::QualifiedTemplateName *	qualifiedTemplate(templateName.getAsQualifiedTemplateName());

		LOG4CXX_TRACE(logger, "\t\t\t\tOverloaded template name");

		return getTemplateFromName(qualifiedTemplate->getUnderlyingTemplate());
	}
	case clang::TemplateName::OverloadedTemplate:
	case clang::TemplateName::AssumedTemplate:
	case clang::TemplateName::DependentTemplate:
	case clang::TemplateName::SubstTemplateTemplateParm:
	case clang::TemplateName::SubstTemplateTemplateParmPack:
		//
		// These won't occur for classes, just function templates.
		//
		LOG4CXX_TRACE(logger, "\t\t\t\tOther template name");

		return std::make_tuple(std::shared_ptr<UML::CommonStructure::Type>(), "");
	case clang::TemplateName::UsingTemplate:
		const clang::UsingShadowDecl *	usingDecl(templateName.getAsUsingShadowDecl()->getCanonicalDecl());
		const clang::TemplateDecl *	templateDecl(dynamic_cast<clang::TemplateDecl *>(usingDecl->getTargetDecl()));

		if (templateDecl)
		{
			const clang::ClassTemplateDecl *
			  templateClassDecl(dynamic_cast<const clang::ClassTemplateDecl *>(templateDecl));
			const clang::CXXRecordDecl *
			 templateClass(templateClassDecl ? templateClassDecl->getTemplatedDecl() : nullptr);
			const std::string		fullyQualifiedName(getPseudoQualifiedName(templateClass));
			std::shared_ptr<ClassTuple>	rootClass(findClass(fullyQualifiedName));

			LOG4CXX_TRACE(logger, "\t\t\t\tTemplate from name " << fullyQualifiedName);

			return std::make_tuple(std::get<2>(*rootClass), fullyQualifiedName);
		}

		LOG4CXX_TRACE(logger, "\t\t\t\tIncomplete using template name");

		return std::make_tuple(std::shared_ptr<UML::CommonStructure::Type>(), "");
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
	instantiation->addTemplateBinding(binding);
	binding->setBoundElement(baseTemplateClassifier);
	binding->setSignature(baseTemplateClassifier->getOwnedTemplateSignature());

	if (tsType->getAsCXXRecordDecl())
	{
		(void )appendLocationCommentOnce(instantiation,
		  m_context->getFullLoc(tsType->getAsCXXRecordDecl()->getBeginLoc()),
		  " [Realization]");

		if (clang::isa<clang::ClassTemplateSpecializationDecl>(tsType->getAsCXXRecordDecl()))
		{
			auto	ctsd(llvm::cast<clang::ClassTemplateSpecializationDecl>(tsType->getAsCXXRecordDecl()));

			//
			// getTemplateArgs contains the "as written" args, but getTemplateInstantiationArgs includes
			// the "as used" args after application of defaults and de-aliasing.
			//
			unpackTemplateArguments(baseTemplateClassifier, binding, ctsd->getTemplateInstantiationArgs().asArray());
		}
		else if (clang::isa<clang::ClassTemplatePartialSpecializationDecl>(tsType->getAsCXXRecordDecl()))
		{
			auto	ctpsd(llvm::cast<clang::ClassTemplatePartialSpecializationDecl>(tsType->getAsCXXRecordDecl()));

			unpackTemplateArguments(baseTemplateClassifier, binding, ctpsd->getTemplateInstantiationArgs().asArray());
		}
		else
			unpackTemplateArguments(baseTemplateClassifier, binding, tsType->template_arguments());
	}
	else
		unpackTemplateArguments(baseTemplateClassifier, binding, tsType->template_arguments());

	std::shared_ptr<GeneralizationImpl>	newGeneralization(std::make_shared<GeneralizationImpl>());

	newGeneralization->setGeneral(baseTemplateClassifier);
	newGeneralization->setSpecific(instantiation);
	newGeneralization->setIsSubstitutable(true);
	instantiation->addGeneralization(newGeneralization);

	return instantiation;
}

void TreeParserVisitor::unpackTemplateArguments(std::shared_ptr<UML::CommonStructure::TemplateableElement> baseTemplate,
  std::shared_ptr<TemplateBindingImpl> binding,
  const clang::ArrayRef<clang::TemplateArgument> & args)
{
	if (!binding->getParameterSubstitution().empty())
	{
		LOG4CXX_WARN(logger, "TreeParserVisitor::" << __FUNCTION__ <<
		  ":  Skipping binding template arguments for template that is already bound.");
		return;
	}

	for (const clang::TemplateArgument & arg : args)
	{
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

				if (!parmDecl)
					continue;	// Unbound parameter in partial specialization

				parameterName	= parmDecl->getNameAsString();

				break;
			}
			else
			{
				auto [paramType, paramTypeName, paramCardinality]	=
				  buildType(arg.getAsType(), makeSimpleType("__DummyType__"));

				parameterName	= paramTypeName;
				break;
			}
		case clang::TemplateArgument::Template:
			std::tie(parameterType, parameterName)	= getTemplateFromName(arg.getAsTemplate());
			break;
		case clang::TemplateArgument::Expression:
		case clang::TemplateArgument::StructuralValue:
		{
			std::stringstream	paramStream;

			(void )buildExpression(std::dynamic_pointer_cast<UML::StructuredClassifiers::Class>(baseTemplate),
			  paramStream,
			  arg.getAsExpr());

			parameterName	= paramStream.str();
			break;
		}
		case clang::TemplateArgument::Declaration:
			LOG4CXX_ERROR(logger, "A " << __FUNCTION__);
			break;
		case clang::TemplateArgument::NullPtr:
			LOG4CXX_ERROR(logger, "B " << __FUNCTION__);
			break;
		case clang::TemplateArgument::Integral:
			parameterName = "TBD_Integer";
			break;
		case clang::TemplateArgument::TemplateExpansion:
			LOG4CXX_ERROR(logger, "D " << __FUNCTION__);
			break;
		case clang::TemplateArgument::Pack:
			LOG4CXX_ERROR(logger, "E " << __FUNCTION__);
			break;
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


void TreeParserVisitor::setTemplateArgument(std::shared_ptr<UML::CommonStructure::TemplateableElement> baseTemplate,
  std::shared_ptr<TemplateBindingImpl> binding,
  std::shared_ptr<TemplateParameterSubstitutionImpl> parameter,
  const clang::TemplateArgument & arg)
{
	switch(arg.getKind())
	{
	case clang::TemplateArgument::Null:
	{
		std::shared_ptr<ClassifierImpl>	nullType(std::dynamic_pointer_cast<ClassifierImpl>(makeSimpleType("NullArgument")));

		nullType->setTemplateParameter(parameter->getFormal());
		parameter->setOwnedActual(nullType);
		break;
	}
	case clang::TemplateArgument::Type:
	{
		auto [returnUMLType, returnTypeName, returnCardinality]	=
		  buildType(arg.getAsType(), std::shared_ptr<UML::CommonStructure::Type>());

		if (returnUMLType)
		{
			returnUMLType->setTemplateParameter(parameter->getFormal());
			parameter->setOwnedActual(returnUMLType);
		}
		else
		{
			LOG4CXX_WARN(logger, "Unable to find parameter type for template argument " << returnTypeName << ".");
			std::shared_ptr<ClassifierImpl>
			  nullType(std::dynamic_pointer_cast<ClassifierImpl>(makeSimpleType("UnknownArgument_" + returnTypeName)));

			nullType->setTemplateParameter(parameter->getFormal());
			parameter->setOwnedActual(nullType);
		}
		break;
	}
	case clang::TemplateArgument::Declaration:
	{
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
			std::shared_ptr<ClassifierImpl>
			  nullType(std::dynamic_pointer_cast<ClassifierImpl>(makeSimpleType("NullArgument")));

			nullType->setTemplateParameter(parameter->getFormal());
			parameter->setOwnedActual(nullType);
		}
	}
	case clang::TemplateArgument::NullPtr:
	{
		//
		// Ideally you should call arg.getAsNullPtr(), but there are indetereminate circumstances where this
		// function will raise an assertion, and there is no way to test for this so just skip it entirely.
		//
		std::shared_ptr<ClassifierImpl> nullType(std::dynamic_pointer_cast<ClassifierImpl>(makeSimpleType("NullArgument")));

		nullType->setTemplateParameter(parameter->getFormal());
		parameter->setOwnedActual(nullType);
		break;
	}
	case clang::TemplateArgument::Integral:
	{
		// Make string with number of decimal digits given the number of bits.
		llvm::SmallVector<char>	llvmString(1 + arg.getAsIntegral().getBitWidth() *3 / 10);
		arg.getAsIntegral().toString(llvmString);
		std::string	cString(llvmString.begin(), llvmString.end());

		std::shared_ptr<DataTypeImpl>	dt(new DataTypeImpl);

		dt->setName(cString);
		dt->setTemplateParameter(parameter->getFormal());
		parameter->setOwnedActual(dt);
	}
	case clang::TemplateArgument::StructuralValue:
	{
		auto [returnUMLType, returnTypeName, returnCardinality] =
		  buildType(arg.getStructuralValueType(), std::shared_ptr<UML::CommonStructure::Type>());

		returnUMLType->setTemplateParameter(parameter->getFormal());
		parameter->setOwnedActual(returnUMLType);
		break;
	}
	case clang::TemplateArgument::Template:
	{
		std::shared_ptr<ClassifierImpl>
		  nullType(std::dynamic_pointer_cast<ClassifierImpl>(makeSimpleType("TBDTemplateTemplateArgument")));

		nullType->setTemplateParameter(parameter->getFormal());
		parameter->setOwnedActual(nullType);
#if (0)
		auto [returnTemplateType, returnTypeName]	= getTemplateFromName(arg.getAsTemplate());

		returnTemplateType->setTemplateParameter(parameter->getFormal());
		parameter->setOwnedActual(returnTemplateType);
#endif
		break;
	}
	case clang::TemplateArgument::TemplateExpansion:
		setTemplateArgument(baseTemplate,binding, parameter, arg.getPackExpansionPattern());
		break;
	case clang::TemplateArgument::Expression:
	{
		std::shared_ptr<ClassifierImpl>	nullType(std::dynamic_pointer_cast<ClassifierImpl>(makeSimpleType("TBDExpression")));

		nullType->setTemplateParameter(parameter->getFormal());
		parameter->setOwnedActual(nullType);
		break;
	}
	case clang::TemplateArgument::Pack:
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

std::tuple<std::shared_ptr<ClassImpl>, std::string> TreeParserVisitor::getClassFromType(const clang::QualType & type)
{
	auto [returnType, description, cardinality]	= buildType(type, std::shared_ptr<UML::CommonStructure::Type>());

	if (!returnType)
	{
		LOG4CXX_WARN(logger, __FUNCTION__ << " found no type for description " << description);
	}

	return std::make_tuple(std::dynamic_pointer_cast<ClassImpl>(returnType), description);
}

void TreeParserVisitor::imagineClass(std::shared_ptr<ClassTuple> imaginedClass)
{
	std::shared_ptr<ClassImpl>	newClass(new ClassImpl);
	std::get<2>(*imaginedClass)	= newClass;
	newClass->setName(std::get<1>(*imaginedClass).back());
	initializeClassOwnership(newClass, std::get<1>(*imaginedClass));
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Type Parsing
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Comment Management
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

bool TreeParserVisitor::appendLocationCommentOnce(std::shared_ptr<UML::CommonStructure::Element> element,
  const clang::FullSourceLoc & fullLocation,
  const std::string & label)
{
	std::shared_ptr<CommentImpl>	locationComment(dynamic_pointer_cast<CommentImpl>(getLocationComment(element)));
	std::string			filepath;

#if (0)
//
// Something like this _should_ just block non-complete definitions from being included in the locations, but
// it causes unlikely side-effects in the type definitions perhaps related to the way that the return value is
// used by VisitCXXRecordDecl.
//
	if (UMLConfig().isFullDefinitionLocation() && label.empty()) // i.e., if only including full definition and this is not...
		return !locationComment; // i.e., return true if we have not previously encountered this element's definition.
#endif

	if (fullLocation.getFileEntryRef())
	{
		if (UMLConfig().isCanonicalLocations())
			filepath = std::filesystem::canonical(fullLocation.getFileEntryRef()->getName().str()).string();
		else if (UMLConfig().isFileOnlyLocations())
			filepath = std::filesystem::path(fullLocation.getFileEntryRef()->getName().str()).filename().string();
		else
			filepath = fullLocation.getFileEntryRef()->getName().str();
	}
	else
		filepath	= "<unspecified>";

	if (locationComment)
	{
		std::stringstream		ss;
		std::stringstream		newComment;

		newComment << filepath;

		if (!UMLConfig().isOmitLocationLine())
			newComment << ":" << fullLocation.getSpellingLineNumber() << ":" << fullLocation.getSpellingColumnNumber();

		if (locationComment->getBody().contains(newComment.str()))
			return false;

		ss << locationComment->getBody() << "\n  " << newComment.str() << label;

		locationComment->setBody(ss.str());
	}
	else
	{
		locationComment	= std::make_shared<CommentImpl>();

		std::stringstream		ss;

		ss << COMMENT_START << "\n  " << filepath;

		if (!UMLConfig().isOmitLocationLine())
			ss << ":" << fullLocation.getSpellingLineNumber() << ":" << fullLocation.getSpellingColumnNumber() << label;

		locationComment->setBody(ss.str());
		element->addOwnedComment(locationComment);
		locationComment->addAnnotatedElement(element);
	}

	return true;	// Comment added, i.e., the first time we've passed this location.
}

void TreeParserVisitor::mergeTypedefComment(std::shared_ptr<ClassTuple> tdClass, clang::TypedefNameDecl * declaration)
{
	std::stringstream		tdEntry;
	std::shared_ptr<ClassImpl>	c(std::get<2>(*tdClass));

	tdEntry << std::get<0>(*tdClass);

	const clang::FullSourceLoc &	fullLocation(m_context->getFullLoc(declaration->getBeginLoc()));
	std::string			filepath;

	if (fullLocation.getFileEntryRef())
	{
		if (UMLConfig().isCanonicalLocations())
			filepath = std::filesystem::canonical(fullLocation.getFileEntryRef()->getName().str()).string();
		else if (UMLConfig().isFileOnlyLocations())
			filepath = std::filesystem::path(fullLocation.getFileEntryRef()->getName().str()).filename().string();
		else
			filepath = fullLocation.getFileEntryRef()->getName().str();
	}

	if (UMLConfig().isOmitLocationLine())
	{
		if (!filepath.empty())
			tdEntry << " - " << filepath;
	}
	else
	{
		if (filepath.empty())
			tdEntry << " - " <<
			  fullLocation.getSpellingLineNumber() << ":" << fullLocation.getSpellingColumnNumber();
		else
			tdEntry << " - " <<
			  filepath << ":" << fullLocation.getSpellingLineNumber() << ":" << fullLocation.getSpellingColumnNumber();
	}

	mergeTypedefComment(c, tdEntry.str(), true);
}

void TreeParserVisitor::mergeTypedefComment(std::shared_ptr<UML::Classification::Classifier> c, const std::string & tdString,
  bool isDirect)
{
	if (c->getSubstitution().empty())
		return;

	for (std::shared_ptr<UML::Classification::Substitution> substitution = c->getSubstitution()[0];
	  substitution;
	  substitution = substitution->getContract()->getSubstitution().empty() ?
	    std::shared_ptr<UML::Classification::Substitution>() : substitution->getContract()->getSubstitution()[0])
	{
		std::shared_ptr<UML::Classification::Classifier>
		  contract(std::dynamic_pointer_cast<UML::Classification::Classifier>(substitution->getContract()));
		std::shared_ptr<CommentImpl>	typedefComment(dynamic_pointer_cast<CommentImpl>(getTypedefComment(c)));

		if (!typedefComment)
		{
			typedefComment	= std::make_shared<CommentImpl>();
			contract->addOwnedComment(typedefComment);
			typedefComment->setBody(TYPEDEF_COMMENT_START + "\n" + tdString + (isDirect ? "" : " (indirect)"));
		}
		else if (!typedefComment->getBody().contains(tdString))
			typedefComment->setBody(typedefComment->getBody() + "\n" + tdString + (isDirect ? "" : " (indirect)"));

		mergeTypedefComment(contract, tdString, false);
	}
}

void TreeParserVisitor::addHeaderComment(std::shared_ptr<UML::CommonStructure::Element> element,
  const clang::FullSourceLoc & fullLocation)
{
	std::string		filename(fullLocation.getFileEntryRef() ?
				  fullLocation.getFileEntryRef()->getName().str() :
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

void TreeParserVisitor::addLabelComment(std::shared_ptr<UML::CommonStructure::Element> element,
  const char * name)
{
	std::shared_ptr<CommentImpl>	labelComment(std::make_shared<CommentImpl>());

	labelComment->setBody(std::string("Label:  ") + name);
	element->addOwnedComment(labelComment);
	labelComment->addAnnotatedElement(element);
}

void TreeParserVisitor::addGotoComment(std::shared_ptr<UML::CommonStructure::Element> element,
  const char * name)
{
	std::shared_ptr<CommentImpl>	labelComment(std::make_shared<CommentImpl>());

	labelComment->setBody(std::string("Goto:  ") + name);
	element->addOwnedComment(labelComment);
	labelComment->addAnnotatedElement(element);
}

void TreeParserVisitor::addAttributeComment(std::shared_ptr<UML::CommonStructure::Element> element,
  llvm::ArrayRef<const clang::Attr *> attributes)
{
	std::shared_ptr<CommentImpl>	attributeComment(std::make_shared<CommentImpl>());
	std::stringstream		comment;

	comment << "Attributes:";

	for (const clang::Attr * attribute : attributes)
	{
		comment << "\n  ";

		switch(attribute->getKind())
		{
		case clang::attr::Kind::AddressSpace:
			comment << "AddressSpace";
			break;
		case clang::attr::Kind::ArmMveStrictPolymorphism:
			comment << "ArmMveStrictPolymorphism";
			break;
		case clang::attr::Kind::BTFTypeTag:
			comment << "BTFTypeTag";
			break;
		case clang::attr::Kind::CmseNSCall:
			comment << "CmseNSCall";
			break;
		case clang::attr::Kind::NoDeref:
			comment << "NoDeref";
			break;
		case clang::attr::Kind::ObjCGC:
			comment << "ObjCGC";
			break;
		case clang::attr::Kind::ObjCInertUnsafeUnretained:
			comment << "ObjCInertUnsafeUnretained";
			break;
		case clang::attr::Kind::ObjCKindOf:
			comment << "ObjCKindOf";
			break;
		case clang::attr::Kind::OpenCLConstantAddressSpace:
			comment << "OpenCLConstantAddressSpace";
			break;
		case clang::attr::Kind::OpenCLGenericAddressSpace:
			comment << "OpenCLGenericAddressSpace";
			break;
		case clang::attr::Kind::OpenCLGlobalAddressSpace:
			comment << "OpenCLGlobalAddressSpace";
			break;
		case clang::attr::Kind::OpenCLGlobalDeviceAddressSpace:
			comment << "OpenCLGlobalDeviceAddressSpace";
			break;
		case clang::attr::Kind::OpenCLGlobalHostAddressSpace:
			comment << "OpenCLGlobalHostAddressSpace";
			break;
		case clang::attr::Kind::OpenCLLocalAddressSpace:
			comment << "OpenCLLocalAddressSpace";
			break;
		case clang::attr::Kind::OpenCLPrivateAddressSpace:
			comment << "OpenCLPrivateAddressSpace";
			break;
		case clang::attr::Kind::Ptr32:
			comment << "Ptr32";
			break;
		case clang::attr::Kind::Ptr64:
			comment << "Ptr64";
			break;
		case clang::attr::Kind::SPtr:
			comment << "SPtr";
			break;
		case clang::attr::Kind::TypeNonNull:
			comment << "TypeNonNull";
			break;
		case clang::attr::Kind::TypeNullUnspecified:
			comment << "TypeNullUnspecified";
			break;
		case clang::attr::Kind::TypeNullable:
			comment << "TypeNullable";
			break;
		case clang::attr::Kind::TypeNullableResult:
			comment << "TypeNullableResult";
			break;
		case clang::attr::Kind::UPtr:
			comment << "UPtr";
			break;
		case clang::attr::Kind::FallThrough:
			comment << "FallThrough";
			break;
		case clang::attr::Kind::Likely:
			comment << "Likely";
			break;
		case clang::attr::Kind::MustTail:
			comment << "MustTail";
			break;
		case clang::attr::Kind::OpenCLUnrollHint:
			comment << "OpenCLUnrollHint";
			break;
		case clang::attr::Kind::Suppress:
			comment << "Suppress";
			break;
		case clang::attr::Kind::Unlikely:
			comment << "Unlikely";
			break;
		case clang::attr::Kind::NoMerge:
			comment << "NoMerge";
			break;
		case clang::attr::Kind::AArch64VectorPcs:
			comment << "AArch64VectorPcs";
			break;
		case clang::attr::Kind::AcquireHandle:
			comment << "AcquireHandle";
			break;
		case clang::attr::Kind::AnyX86NoCfCheck:
			comment << "AnyX86NoCfCheck";
			break;
		case clang::attr::Kind::CDecl:
			comment << "CDecl";
			break;
		case clang::attr::Kind::FastCall:
			comment << "FastCall";
			break;
		case clang::attr::Kind::IntelOclBicc:
			comment << "IntelOclBicc";
			break;
		case clang::attr::Kind::LifetimeBound:
			comment << "LifetimeBound";
			break;
		case clang::attr::Kind::MSABI:
			comment << "MSABI";
			break;
		case clang::attr::Kind::NSReturnsRetained:
			comment << "NSReturnsRetained";
			break;
		case clang::attr::Kind::ObjCOwnership:
			comment << "ObjCOwnership";
			break;
		case clang::attr::Kind::Pascal:
			comment << "Pascal";
			break;
		case clang::attr::Kind::Pcs:
			comment << "Pcs";
			break;
		case clang::attr::Kind::PreserveAll:
			comment << "PreserveAll";
			break;
		case clang::attr::Kind::PreserveMost:
			comment << "PreserveMost";
			break;
		case clang::attr::Kind::RegCall:
			comment << "RegCall";
			break;
		case clang::attr::Kind::StdCall:
			comment << "StdCall";
			break;
		case clang::attr::Kind::SwiftAsyncCall:
			comment << "SwiftAsyncCall";
			break;
		case clang::attr::Kind::SwiftCall:
			comment << "SwiftCall";
			break;
		case clang::attr::Kind::SysVABI:
			comment << "SysVABI";
			break;
		case clang::attr::Kind::ThisCall:
			comment << "ThisCall";
			break;
		case clang::attr::Kind::VectorCall:
			comment << "VectorCall";
			break;
		case clang::attr::Kind::SwiftAsyncContext:
			comment << "SwiftAsyncContext";
			break;
		case clang::attr::Kind::SwiftContext:
			comment << "SwiftContext";
			break;
		case clang::attr::Kind::SwiftErrorResult:
			comment << "SwiftErrorResult";
			break;
		case clang::attr::Kind::SwiftIndirectResult:
			comment << "SwiftIndirectResult";
			break;
		case clang::attr::Kind::Annotate:
			comment << "Annotate";
			break;
		case clang::attr::Kind::CFConsumed:
			comment << "CFConsumed";
			break;
		case clang::attr::Kind::CarriesDependency:
			comment << "CarriesDependency";
			break;
		case clang::attr::Kind::NSConsumed:
			comment << "NSConsumed";
			break;
		case clang::attr::Kind::NonNull:
			comment << "NonNull";
			break;
		case clang::attr::Kind::OSConsumed:
			comment << "OSConsumed";
			break;
		case clang::attr::Kind::PassObjectSize:
			comment << "PassObjectSize";
			break;
		case clang::attr::Kind::ReleaseHandle:
			comment << "ReleaseHandle";
			break;
		case clang::attr::Kind::UseHandle:
			comment << "UseHandle";
			break;
		case clang::attr::Kind::AMDGPUFlatWorkGroupSize:
			comment << "AMDGPUFlatWorkGroupSize";
			break;
		case clang::attr::Kind::AMDGPUNumSGPR:
			comment << "AMDGPUNumSGPR";
			break;
		case clang::attr::Kind::AMDGPUNumVGPR:
			comment << "AMDGPUNumVGPR";
			break;
		case clang::attr::Kind::AMDGPUWavesPerEU:
			comment << "AMDGPUWavesPerEU";
			break;
		case clang::attr::Kind::ARMInterrupt:
			comment << "ARMInterrupt";
			break;
		case clang::attr::Kind::AVRInterrupt:
			comment << "AVRInterrupt";
			break;
		case clang::attr::Kind::AVRSignal:
			comment << "AVRSignal";
			break;
		case clang::attr::Kind::AcquireCapability:
			comment << "AcquireCapability";
			break;
		case clang::attr::Kind::AcquiredAfter:
			comment << "AcquiredAfter";
			break;
		case clang::attr::Kind::AcquiredBefore:
			comment << "AcquiredBefore";
			break;
		case clang::attr::Kind::AlignMac68k:
			comment << "AlignMac68k";
			break;
		case clang::attr::Kind::AlignNatural:
			comment << "AlignNatural";
			break;
		case clang::attr::Kind::Aligned:
			comment << "Aligned";
			break;
		case clang::attr::Kind::AllocAlign:
			comment << "AllocAlign";
			break;
		case clang::attr::Kind::AllocSize:
			comment << "AllocSize";
			break;
		case clang::attr::Kind::AlwaysDestroy:
			comment << "AlwaysDestroy";
			break;
		case clang::attr::Kind::AlwaysInline:
			comment << "AlwaysInline";
			break;
		case clang::attr::Kind::AnalyzerNoReturn:
			comment << "AnalyzerNoReturn";
			break;
		case clang::attr::Kind::AnyX86Interrupt:
			comment << "AnyX86Interrupt";
			break;
		case clang::attr::Kind::AnyX86NoCallerSavedRegisters:
			comment << "AnyX86NoCallerSavedRegisters";
			break;
		case clang::attr::Kind::ArcWeakrefUnavailable:
			comment << "ArcWeakrefUnavailable";
			break;
		case clang::attr::Kind::ArgumentWithTypeTag:
			comment << "ArgumentWithTypeTag";
			break;
		case clang::attr::Kind::ArmBuiltinAlias:
			comment << "ArmBuiltinAlias";
			break;
		case clang::attr::Kind::Artificial:
			comment << "Artificial";
			break;
		case clang::attr::Kind::AsmLabel:
			comment << "AsmLabel";
			break;
		case clang::attr::Kind::AssertCapability:
			comment << "AssertCapability";
			break;
		case clang::attr::Kind::AssertExclusiveLock:
			comment << "AssertExclusiveLock";
			break;
		case clang::attr::Kind::AssertSharedLock:
			comment << "AssertSharedLock";
			break;
		case clang::attr::Kind::AssumeAligned:
			comment << "AssumeAligned";
			break;
		case clang::attr::Kind::Assumption:
			comment << "Assumption";
			break;
		case clang::attr::Kind::Availability:
			comment << "Availability";
			break;
		case clang::attr::Kind::BPFPreserveAccessIndex:
			comment << "BPFPreserveAccessIndex";
			break;
		case clang::attr::Kind::BTFDeclTag:
			comment << "BTFDeclTag";
			break;
		case clang::attr::Kind::Blocks:
			comment << "Blocks";
			break;
		case clang::attr::Kind::Builtin:
			comment << "Builtin";
			break;
		case clang::attr::Kind::C11NoReturn:
			comment << "C11NoReturn";
			break;
		case clang::attr::Kind::CFAuditedTransfer:
			comment << "CFAuditedTransfer";
			break;
		case clang::attr::Kind::CFGuard:
			comment << "CFGuard";
			break;
		case clang::attr::Kind::CFICanonicalJumpTable:
			comment << "CFICanonicalJumpTable";
			break;
		case clang::attr::Kind::CFReturnsNotRetained:
			comment << "CFReturnsNotRetained";
			break;
		case clang::attr::Kind::CFReturnsRetained:
			comment << "CFReturnsRetained";
			break;
		case clang::attr::Kind::CFUnknownTransfer:
			comment << "CFUnknownTransfer";
			break;
		case clang::attr::Kind::CPUDispatch:
			comment << "CPUDispatch";
			break;
		case clang::attr::Kind::CPUSpecific:
			comment << "CPUSpecific";
			break;
		case clang::attr::Kind::CUDAConstant:
			comment << "CUDAConstant";
			break;
		case clang::attr::Kind::CUDADevice:
			comment << "CUDADevice";
			break;
		case clang::attr::Kind::CUDADeviceBuiltinSurfaceType:
			comment << "CUDADeviceBuiltinSurfaceType";
			break;
		case clang::attr::Kind::CUDADeviceBuiltinTextureType:
			comment << "CUDADeviceBuiltinTextureType";
			break;
		case clang::attr::Kind::CUDAGlobal:
			comment << "CUDAGlobal";
			break;
		case clang::attr::Kind::CUDAHost:
			comment << "CUDAHost";
			break;
		case clang::attr::Kind::CUDAInvalidTarget:
			comment << "CUDAInvalidTarget";
			break;
		case clang::attr::Kind::CUDALaunchBounds:
			comment << "CUDALaunchBounds";
			break;
		case clang::attr::Kind::CUDAShared:
			comment << "CUDAShared";
			break;
		case clang::attr::Kind::CXX11NoReturn:
			comment << "CXX11NoReturn";
			break;
		case clang::attr::Kind::CallableWhen:
			comment << "CallableWhen";
			break;
		case clang::attr::Kind::Callback:
			comment << "Callback";
			break;
		case clang::attr::Kind::Capability:
			comment << "Capability";
			break;
		case clang::attr::Kind::CapturedRecord:
			comment << "CapturedRecord";
			break;
		case clang::attr::Kind::Cleanup:
			comment << "Cleanup";
			break;
		case clang::attr::Kind::CmseNSEntry:
			comment << "CmseNSEntry";
			break;
		case clang::attr::Kind::CodeSeg:
			comment << "CodeSeg";
			break;
		case clang::attr::Kind::Cold:
			comment << "Cold";
			break;
		case clang::attr::Kind::Common:
			comment << "Common";
			break;
		case clang::attr::Kind::Const:
			comment << "Const";
			break;
		case clang::attr::Kind::ConstInit:
			comment << "ConstInit";
			break;
		case clang::attr::Kind::Constructor:
			comment << "Constructor";
			break;
		case clang::attr::Kind::Consumable:
			comment << "Consumable";
			break;
		case clang::attr::Kind::ConsumableAutoCast:
			comment << "ConsumableAutoCast";
			break;
		case clang::attr::Kind::ConsumableSetOnRead:
			comment << "ConsumableSetOnRead";
			break;
		case clang::attr::Kind::Convergent:
			comment << "Convergent";
			break;
		case clang::attr::Kind::DLLExport:
			comment << "DLLExport";
			break;
		case clang::attr::Kind::DLLExportStaticLocal:
			comment << "DLLExportStaticLocal";
			break;
		case clang::attr::Kind::DLLImport:
			comment << "DLLImport";
			break;
		case clang::attr::Kind::DLLImportStaticLocal:
			comment << "DLLImportStaticLocal";
			break;
		case clang::attr::Kind::Deprecated:
			comment << "Deprecated";
			break;
		case clang::attr::Kind::Destructor:
			comment << "Destructor";
			break;
		case clang::attr::Kind::DiagnoseAsBuiltin:
			comment << "DiagnoseAsBuiltin";
			break;
		case clang::attr::Kind::DiagnoseIf:
			comment << "DiagnoseIf";
			break;
		case clang::attr::Kind::DisableSanitizerInstrumentation:
			comment << "DisableSanitizerInstrumentation";
			break;
		case clang::attr::Kind::DisableTailCalls:
			comment << "DisableTailCalls";
			break;
		case clang::attr::Kind::EmptyBases:
			comment << "EmptyBases";
			break;
		case clang::attr::Kind::EnableIf:
			comment << "EnableIf";
			break;
		case clang::attr::Kind::EnforceTCB:
			comment << "EnforceTCB";
			break;
		case clang::attr::Kind::EnforceTCBLeaf:
			comment << "EnforceTCBLeaf";
			break;
		case clang::attr::Kind::EnumExtensibility:
			comment << "EnumExtensibility";
			break;
		case clang::attr::Kind::Error:
			comment << "Error";
			break;
		case clang::attr::Kind::ExcludeFromExplicitInstantiation:
			comment << "ExcludeFromExplicitInstantiation";
			break;
		case clang::attr::Kind::ExclusiveTrylockFunction:
			comment << "ExclusiveTrylockFunction";
			break;
		case clang::attr::Kind::ExternalSourceSymbol:
			comment << "ExternalSourceSymbol";
			break;
		case clang::attr::Kind::Final:
			comment << "Final";
			break;
		case clang::attr::Kind::FlagEnum:
			comment << "FlagEnum";
			break;
		case clang::attr::Kind::Flatten:
			comment << "Flatten";
			break;
		case clang::attr::Kind::Format:
			comment << "Format";
			break;
		case clang::attr::Kind::FormatArg:
			comment << "FormatArg";
			break;
		case clang::attr::Kind::GNUInline:
			comment << "GNUInline";
			break;
		case clang::attr::Kind::GuardedBy:
			comment << "GuardedBy";
			break;
		case clang::attr::Kind::GuardedVar:
			comment << "GuardedVar";
			break;
		case clang::attr::Kind::HIPManaged:
			comment << "HIPManaged";
			break;
		case clang::attr::Kind::Hot:
			comment << "Hot";
			break;
		case clang::attr::Kind::IBAction:
			comment << "IBAction";
			break;
		case clang::attr::Kind::IBOutlet:
			comment << "IBOutlet";
			break;
		case clang::attr::Kind::IBOutletCollection:
			comment << "IBOutletCollection";
			break;
		case clang::attr::Kind::InitPriority:
			comment << "InitPriority";
			break;
		case clang::attr::Kind::InternalLinkage:
			comment << "InternalLinkage";
			break;
		case clang::attr::Kind::LTOVisibilityPublic:
			comment << "LTOVisibilityPublic";
			break;
		case clang::attr::Kind::LayoutVersion:
			comment << "LayoutVersion";
			break;
		case clang::attr::Kind::Leaf:
			comment << "Leaf";
			break;
		case clang::attr::Kind::LockReturned:
			comment << "LockReturned";
			break;
		case clang::attr::Kind::LocksExcluded:
			comment << "LocksExcluded";
			break;
		case clang::attr::Kind::M68kInterrupt:
			comment << "M68kInterrupt";
			break;
		case clang::attr::Kind::MIGServerRoutine:
			comment << "MIGServerRoutine";
			break;
		case clang::attr::Kind::MSAllocator:
			comment << "MSAllocator";
			break;
		case clang::attr::Kind::MSInheritance:
			comment << "MSInheritance";
			break;
		case clang::attr::Kind::MSNoVTable:
			comment << "MSNoVTable";
			break;
		case clang::attr::Kind::MSP430Interrupt:
			comment << "MSP430Interrupt";
			break;
		case clang::attr::Kind::MSStruct:
			comment << "MSStruct";
			break;
		case clang::attr::Kind::MSVtorDisp:
			comment << "MSVtorDisp";
			break;
		case clang::attr::Kind::MaxFieldAlignment:
			comment << "MaxFieldAlignment";
			break;
		case clang::attr::Kind::MayAlias:
			comment << "MayAlias";
			break;
		case clang::attr::Kind::MicroMips:
			comment << "MicroMips";
			break;
		case clang::attr::Kind::MinSize:
			comment << "MinSize";
			break;
		case clang::attr::Kind::MinVectorWidth:
			comment << "MinVectorWidth";
			break;
		case clang::attr::Kind::Mips16:
			comment << "Mips16";
			break;
		case clang::attr::Kind::MipsInterrupt:
			comment << "MipsInterrupt";
			break;
		case clang::attr::Kind::MipsLongCall:
			comment << "MipsLongCall";
			break;
		case clang::attr::Kind::MipsShortCall:
			comment << "MipsShortCall";
			break;
		case clang::attr::Kind::NSConsumesSelf:
			comment << "NSConsumesSelf";
			break;
		case clang::attr::Kind::NSErrorDomain:
			comment << "NSErrorDomain";
			break;
		case clang::attr::Kind::NSReturnsAutoreleased:
			comment << "NSReturnsAutoreleased";
			break;
		case clang::attr::Kind::NSReturnsNotRetained:
			comment << "NSReturnsNotRetained";
			break;
		case clang::attr::Kind::Naked:
			comment << "Naked";
			break;
		case clang::attr::Kind::NoAlias:
			comment << "NoAlias";
			break;
		case clang::attr::Kind::NoCommon:
			comment << "NoCommon";
			break;
		case clang::attr::Kind::NoDebug:
			comment << "NoDebug";
			break;
		case clang::attr::Kind::NoDestroy:
			comment << "NoDestroy";
			break;
		case clang::attr::Kind::NoDuplicate:
			comment << "NoDuplicate";
			break;
		case clang::attr::Kind::NoInline:
			comment << "NoInline";
			break;
		case clang::attr::Kind::NoInstrumentFunction:
			comment << "NoInstrumentFunction";
			break;
		case clang::attr::Kind::NoMicroMips:
			comment << "NoMicroMips";
			break;
		case clang::attr::Kind::NoMips16:
			comment << "NoMips16";
			break;
		case clang::attr::Kind::NoProfileFunction:
			comment << "NoProfileFunction";
			break;
		case clang::attr::Kind::NoReturn:
			comment << "NoReturn";
			break;
		case clang::attr::Kind::NoSanitize:
			comment << "NoSanitize";
			break;
		case clang::attr::Kind::NoSpeculativeLoadHardening:
			comment << "NoSpeculativeLoadHardening";
			break;
		case clang::attr::Kind::NoSplitStack:
			comment << "NoSplitStack";
			break;
		case clang::attr::Kind::NoStackProtector:
			comment << "NoStackProtector";
			break;
		case clang::attr::Kind::NoThreadSafetyAnalysis:
			comment << "NoThreadSafetyAnalysis";
			break;
		case clang::attr::Kind::NoThrow:
			comment << "NoThrow";
			break;
		case clang::attr::Kind::NoUniqueAddress:
			comment << "NoUniqueAddress";
			break;
		case clang::attr::Kind::NotTailCalled:
			comment << "NotTailCalled";
			break;
		case clang::attr::Kind::OMPAllocateDecl:
			comment << "OMPAllocateDecl";
			break;
		case clang::attr::Kind::OMPCaptureNoInit:
			comment << "OMPCaptureNoInit";
			break;
		case clang::attr::Kind::OMPDeclareTargetDecl:
			comment << "OMPDeclareTargetDecl";
			break;
		case clang::attr::Kind::OMPDeclareVariant:
			comment << "OMPDeclareVariant";
			break;
		case clang::attr::Kind::OMPThreadPrivateDecl:
			comment << "OMPThreadPrivateDecl";
			break;
		case clang::attr::Kind::OSConsumesThis:
			comment << "OSConsumesThis";
			break;
		case clang::attr::Kind::OSReturnsNotRetained:
			comment << "OSReturnsNotRetained";
			break;
		case clang::attr::Kind::OSReturnsRetained:
			comment << "OSReturnsRetained";
			break;
		case clang::attr::Kind::OSReturnsRetainedOnNonZero:
			comment << "OSReturnsRetainedOnNonZero";
			break;
		case clang::attr::Kind::OSReturnsRetainedOnZero:
			comment << "OSReturnsRetainedOnZero";
			break;
		case clang::attr::Kind::ObjCBridge:
			comment << "ObjCBridge";
			break;
		case clang::attr::Kind::ObjCBridgeMutable:
			comment << "ObjCBridgeMutable";
			break;
		case clang::attr::Kind::ObjCBridgeRelated:
			comment << "ObjCBridgeRelated";
			break;
		case clang::attr::Kind::ObjCException:
			comment << "ObjCException";
			break;
		case clang::attr::Kind::ObjCExplicitProtocolImpl:
			comment << "ObjCExplicitProtocolImpl";
			break;
		case clang::attr::Kind::ObjCExternallyRetained:
			comment << "ObjCExternallyRetained";
			break;
		case clang::attr::Kind::ObjCIndependentClass:
			comment << "ObjCIndependentClass";
			break;
		case clang::attr::Kind::ObjCMethodFamily:
			comment << "ObjCMethodFamily";
			break;
		case clang::attr::Kind::ObjCNSObject:
			comment << "ObjCNSObject";
			break;
		case clang::attr::Kind::ObjCPreciseLifetime:
			comment << "ObjCPreciseLifetime";
			break;
		case clang::attr::Kind::ObjCRequiresPropertyDefs:
			comment << "ObjCRequiresPropertyDefs";
			break;
		case clang::attr::Kind::ObjCRequiresSuper:
			comment << "ObjCRequiresSuper";
			break;
		case clang::attr::Kind::ObjCReturnsInnerPointer:
			comment << "ObjCReturnsInnerPointer";
			break;
		case clang::attr::Kind::ObjCRootClass:
			comment << "ObjCRootClass";
			break;
		case clang::attr::Kind::ObjCSubclassingRestricted:
			comment << "ObjCSubclassingRestricted";
			break;
		case clang::attr::Kind::OpenCLIntelReqdSubGroupSize:
			comment << "OpenCLIntelReqdSubGroupSize";
			break;
		case clang::attr::Kind::OpenCLKernel:
			comment << "OpenCLKernel";
			break;
		case clang::attr::Kind::OptimizeNone:
			comment << "OptimizeNone";
			break;
		case clang::attr::Kind::Override:
			comment << "Override";
			break;
		case clang::attr::Kind::Owner:
			comment << "Owner";
			break;
		case clang::attr::Kind::Ownership:
			comment << "Ownership";
			break;
		case clang::attr::Kind::Packed:
			comment << "Packed";
			break;
		case clang::attr::Kind::ParamTypestate:
			comment << "ParamTypestate";
			break;
		case clang::attr::Kind::PatchableFunctionEntry:
			comment << "PatchableFunctionEntry";
			break;
		case clang::attr::Kind::Pointer:
			comment << "Pointer";
			break;
		case clang::attr::Kind::PragmaClangBSSSection:
			comment << "PragmaClangBSSSection";
			break;
		case clang::attr::Kind::PragmaClangDataSection:
			comment << "PragmaClangDataSection";
			break;
		case clang::attr::Kind::PragmaClangRelroSection:
			comment << "PragmaClangRelroSection";
			break;
		case clang::attr::Kind::PragmaClangRodataSection:
			comment << "PragmaClangRodataSection";
			break;
		case clang::attr::Kind::PragmaClangTextSection:
			comment << "PragmaClangTextSection";
			break;
		case clang::attr::Kind::PreferredName:
			comment << "PreferredName";
			break;
		case clang::attr::Kind::PtGuardedBy:
			comment << "PtGuardedBy";
			break;
		case clang::attr::Kind::PtGuardedVar:
			comment << "PtGuardedVar";
			break;
		case clang::attr::Kind::Pure:
			comment << "Pure";
			break;
		case clang::attr::Kind::RISCVInterrupt:
			comment << "RISCVInterrupt";
			break;
		case clang::attr::Kind::Reinitializes:
			comment << "Reinitializes";
			break;
		case clang::attr::Kind::ReleaseCapability:
			comment << "ReleaseCapability";
			break;
		case clang::attr::Kind::ReqdWorkGroupSize:
			comment << "ReqdWorkGroupSize";
			break;
		case clang::attr::Kind::RequiresCapability:
			comment << "RequiresCapability";
			break;
		case clang::attr::Kind::Restrict:
			comment << "Restrict";
			break;
		case clang::attr::Kind::Retain:
			comment << "Retain";
			break;
		case clang::attr::Kind::ReturnTypestate:
			comment << "ReturnTypestate";
			break;
		case clang::attr::Kind::ReturnsNonNull:
			comment << "ReturnsNonNull";
			break;
		case clang::attr::Kind::ReturnsTwice:
			comment << "ReturnsTwice";
			break;
		case clang::attr::Kind::SYCLKernel:
			comment << "SYCLKernel";
			break;
		case clang::attr::Kind::SYCLSpecialClass:
			comment << "SYCLSpecialClass";
			break;
		case clang::attr::Kind::ScopedLockable:
			comment << "ScopedLockable";
			break;
		case clang::attr::Kind::Section:
			comment << "Section";
			break;
		case clang::attr::Kind::SelectAny:
			comment << "SelectAny";
			break;
		case clang::attr::Kind::Sentinel:
			comment << "Sentinel";
			break;
		case clang::attr::Kind::SetTypestate:
			comment << "SetTypestate";
			break;
		case clang::attr::Kind::SharedTrylockFunction:
			comment << "SharedTrylockFunction";
			break;
		case clang::attr::Kind::SpeculativeLoadHardening:
			comment << "SpeculativeLoadHardening";
			break;
		case clang::attr::Kind::StandaloneDebug:
			comment << "StandaloneDebug";
			break;
		case clang::attr::Kind::StrictFP:
			comment << "StrictFP";
			break;
		case clang::attr::Kind::SwiftAsync:
			comment << "SwiftAsync";
			break;
		case clang::attr::Kind::SwiftAsyncError:
			comment << "SwiftAsyncError";
			break;
		case clang::attr::Kind::SwiftAsyncName:
			comment << "SwiftAsyncName";
			break;
		case clang::attr::Kind::SwiftAttr:
			comment << "SwiftAttr";
			break;
		case clang::attr::Kind::SwiftBridge:
			comment << "SwiftBridge";
			break;
		case clang::attr::Kind::SwiftBridgedTypedef:
			comment << "SwiftBridgedTypedef";
			break;
		case clang::attr::Kind::SwiftError:
			comment << "SwiftError";
			break;
		case clang::attr::Kind::SwiftName:
			comment << "SwiftName";
			break;
		case clang::attr::Kind::SwiftNewType:
			comment << "SwiftNewType";
			break;
		case clang::attr::Kind::SwiftPrivate:
			comment << "SwiftPrivate";
			break;
		case clang::attr::Kind::TLSModel:
			comment << "TLSModel";
			break;
		case clang::attr::Kind::Target:
			comment << "Target";
			break;
		case clang::attr::Kind::TargetClones:
			comment << "TargetClones";
			break;
		case clang::attr::Kind::TestTypestate:
			comment << "TestTypestate";
			break;
		case clang::attr::Kind::TransparentUnion:
			comment << "TransparentUnion";
			break;
		case clang::attr::Kind::TrivialABI:
			comment << "TrivialABI";
			break;
		case clang::attr::Kind::TryAcquireCapability:
			comment << "TryAcquireCapability";
			break;
		case clang::attr::Kind::TypeTagForDatatype:
			comment << "TypeTagForDatatype";
			break;
		case clang::attr::Kind::TypeVisibility:
			comment << "TypeVisibility";
			break;
		case clang::attr::Kind::Unavailable:
			comment << "Unavailable";
			break;
		case clang::attr::Kind::Uninitialized:
			comment << "Uninitialized";
			break;
		case clang::attr::Kind::Unused:
			comment << "Unused";
			break;
		case clang::attr::Kind::Used:
			comment << "Used";
			break;
		case clang::attr::Kind::UsingIfExists:
			comment << "UsingIfExists";
			break;
		case clang::attr::Kind::Uuid:
			comment << "Uuid";
			break;
		case clang::attr::Kind::VecReturn:
			comment << "VecReturn";
			break;
		case clang::attr::Kind::VecTypeHint:
			comment << "VecTypeHint";
			break;
		case clang::attr::Kind::Visibility:
			comment << "Visibility";
			break;
		case clang::attr::Kind::WarnUnused:
			comment << "WarnUnused";
			break;
		case clang::attr::Kind::WarnUnusedResult:
			comment << "WarnUnusedResult";
			break;
		case clang::attr::Kind::Weak:
			comment << "Weak";
			break;
		case clang::attr::Kind::WeakImport:
			comment << "WeakImport";
			break;
		case clang::attr::Kind::WeakRef:
			comment << "WeakRef";
			break;
		case clang::attr::Kind::WebAssemblyExportName:
			comment << "WebAssemblyExportName";
			break;
		case clang::attr::Kind::WebAssemblyImportModule:
			comment << "WebAssemblyImportModule";
			break;
		case clang::attr::Kind::WebAssemblyImportName:
			comment << "WebAssemblyImportName";
			break;
		case clang::attr::Kind::WorkGroupSizeHint:
			comment << "WorkGroupSizeHint";
			break;
		case clang::attr::Kind::X86ForceAlignArgPointer:
			comment << "X86ForceAlignArgPointer";
			break;
		case clang::attr::Kind::XRayInstrument:
			comment << "XRayInstrument";
			break;
		case clang::attr::Kind::XRayLogArgs:
			comment << "XRayLogArgs";
			break;
		case clang::attr::Kind::AbiTag:
			comment << "AbiTag";
			break;
		case clang::attr::Kind::Alias:
			comment << "Alias";
			break;
		case clang::attr::Kind::AlignValue:
			comment << "AlignValue";
			break;
		case clang::attr::Kind::BuiltinAlias:
			comment << "BuiltinAlias";
			break;
		case clang::attr::Kind::CalledOnce:
			comment << "CalledOnce";
			break;
		case clang::attr::Kind::IFunc:
			comment << "IFunc";
			break;
		case clang::attr::Kind::InitSeg:
			comment << "InitSeg";
			break;
		case clang::attr::Kind::LoaderUninitialized:
			comment << "LoaderUninitialized";
			break;
		case clang::attr::Kind::LoopHint:
			comment << "LoopHint";
			break;
		case clang::attr::Kind::Mode:
			comment << "Mode";
			break;
		case clang::attr::Kind::NoBuiltin:
			comment << "NoBuiltin";
			break;
		case clang::attr::Kind::NoEscape:
			comment << "NoEscape";
			break;
		case clang::attr::Kind::OMPCaptureKind:
			comment << "OMPCaptureKind";
			break;
		case clang::attr::Kind::OMPDeclareSimdDecl:
			comment << "OMPDeclareSimdDecl";
			break;
		case clang::attr::Kind::OMPReferencedVar:
			comment << "OMPReferencedVar";
			break;
		case clang::attr::Kind::ObjCBoxable:
			comment << "ObjCBoxable";
			break;
		case clang::attr::Kind::ObjCClassStub:
			comment << "ObjCClassStub";
			break;
		case clang::attr::Kind::ObjCDesignatedInitializer:
			comment << "ObjCDesignatedInitializer";
			break;
		case clang::attr::Kind::ObjCDirect:
			comment << "ObjCDirect";
			break;
		case clang::attr::Kind::ObjCDirectMembers:
			comment << "ObjCDirectMembers";
			break;
		case clang::attr::Kind::ObjCNonLazyClass:
			comment << "ObjCNonLazyClass";
			break;
		case clang::attr::Kind::ObjCNonRuntimeProtocol:
			comment << "ObjCNonRuntimeProtocol";
			break;
		case clang::attr::Kind::ObjCRuntimeName:
			comment << "ObjCRuntimeName";
			break;
		case clang::attr::Kind::ObjCRuntimeVisible:
			comment << "ObjCRuntimeVisible";
			break;
		case clang::attr::Kind::OpenCLAccess:
			comment << "OpenCLAccess";
			break;
		case clang::attr::Kind::Overloadable:
			comment << "Overloadable";
			break;
		case clang::attr::Kind::RenderScriptKernel:
			comment << "RenderScriptKernel";
			break;
		case clang::attr::Kind::SwiftObjCMembers:
			comment << "SwiftObjCMembers";
			break;
		case clang::attr::Kind::Thread:
			comment << "Thread";
			break;
		default:
			comment << "Unknown attribute";
			break;
		}
	}

	attributeComment->setBody(comment.str());
	element->addOwnedComment(attributeComment);
	attributeComment->addAnnotatedElement(element);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Comment Management
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Function Parsiong
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

bool TreeParserVisitor::VisitFunctionDecl(clang::FunctionDecl * functionDecl)
{
	std::shared_ptr<ClassImpl>						methodClass;
	std::shared_ptr<OperationImpl>						op;

	if (clang::CXXMethodDecl * methodDecl = clang::dyn_cast<clang::CXXMethodDecl>(functionDecl))
	{
		clang::CXXRecordDecl *	parentClassDecl(methodDecl->getParent());
		std::string		fullyQualifiedName(getPseudoQualifiedName(parentClassDecl));
		ClassList::iterator	parentClass(std::find_if(m_classList.begin(), m_classList.end(),
					  [ & fullyQualifiedName ] (auto & c) { return std::get<0>(*c) == fullyQualifiedName; }));

		assert(parentClass != m_classList.end() && "Class not found when visiting function decl.");

		methodClass	= std::get<2>(**parentClass);

		std::vector<std::shared_ptr<UML::Classification::Operation>>::iterator
		  opIter(std::find_if(methodClass->getOwnedOperationMutable().begin(), methodClass->getOwnedOperationMutable().end(),
		  [ & functionDecl ] ( auto & o ) { return o->getName() == functionDecl->getNameAsString(); }));

		if (opIter == methodClass->getOwnedOperationMutable().end())
		{
			LOG4CXX_WARN(logger, __FUNCTION__ << ":  " <<
			  "No function definition found for " << methodClass->getName() << "::" << functionDecl->getNameAsString());

			return true;
		}
		else
			op	= std::dynamic_pointer_cast<OperationImpl>(*opIter);
	}
	else
	{
		std::shared_ptr<ClassTuple>		classTuple(findClass(UTILITY_CLASS_LABEL));

		if (!std::get<2>(*classTuple))
		{
			std::get<2>(*classTuple)	= std::make_shared<ClassImpl>();
			std::get<2>(*classTuple)->setName(UTILITY_CLASS_LABEL);
		}

		methodClass	= std::get<2>(*classTuple);

		std::vector<std::shared_ptr<UML::Classification::Operation>>::iterator
		  opIter(std::find_if(methodClass->getOwnedOperationMutable().begin(), methodClass->getOwnedOperationMutable().end(),
		  [ & functionDecl ] ( auto & o ) { return o->getName() == functionDecl->getNameAsString(); }));

		if (opIter == methodClass->getOwnedOperationMutable().end())
		{
			extractConfigurationFromComments(functionDecl);

			std::string	functionName(functionDecl->getNameAsString());
			size_t		templateStart(functionName.find('<'));

			if (templateStart != std::string::npos)
				functionName	= functionName.substr(0, templateStart);

			auto [resultType, resultTypeName, resultCardinality]=buildType(functionDecl->getReturnType(), methodClass);

			op	= buildOperation(functionName, resultType, methodClass, functionDecl);

			op->setVisibility(UML::CommonStructure::PUBLIC);
			op->setLower(resultCardinality == "*" ? 0 : 1);
			op->setIsAbstract(false);
			op->setUpper
			  (resultCardinality == "*" ? std::numeric_limits<unsigned>::max() : std::atoi(resultCardinality.c_str()));
		}
		else
			op	= std::dynamic_pointer_cast<OperationImpl>(*opIter);
	}

	buildFunctionBody(methodClass, op, functionDecl);

	return true;
}

void TreeParserVisitor::buildFunctionBody(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  const clang::FunctionDecl * functionDecl)
{
	if (!function->getMethod().empty())
	{
		LOG4CXX_TRACE(logger, __FUNCTION__ <<
		  ":  Skipping already implemented function " << owningClass->getName() << "::" << function->getName());

		return;
	}

	if (functionDecl->hasBody())
	{
		buildStatement(owningClass,
		  function,
		  buildFunctionFoundation(owningClass, function),
		  functionDecl->getBody());
	}
	else if (functionDecl->isDefined() && functionDecl->getDefinition()->getBody())
	{
		buildStatement(owningClass,
		  function,
		  buildFunctionFoundation(owningClass, function),
		  functionDecl->getDefinition()->getBody());
	}
	else
		LOG4CXX_TRACE(logger, __FUNCTION__ <<
		  ":  No function definition found for " << owningClass->getName() << "::" << function->getName());
}

std::shared_ptr<UML::Interactions::Interaction>
  TreeParserVisitor::buildFunctionFoundation(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function)
{
	std::shared_ptr<InteractionImpl>			interaction(new InteractionImpl); // Also Behavior
	std::shared_ptr<UML::Interactions::Lifeline>		lifeline(new UML::Interactions::Lifeline);

	//
	// owningClass->(interaction, function)
	// function->interaction->beSpec->(start, finish)
	//                              ->order
	//                              ->lifeline
	//                      ->lifeline
	// (start, finish)->lifeline->interaction
	//

	owningClass->addOwnedBehavior(interaction);
	interaction->setContext(owningClass);
	interaction->setOwner(owningClass);
	interaction->setName(owningClass->getName() + "_Behaviors");

	interaction->setSpecification(function);
	function->addMethod(interaction);

	initializeInteraction(interaction, lifeline);

	return interaction;
}

void TreeParserVisitor::initializeInteraction(std::shared_ptr<UML::Interactions::Interaction> interaction,
  std::shared_ptr<UML::Interactions::Lifeline> lifeline)
{
	std::shared_ptr<UML::Interactions::BehaviorExecutionSpecification>
								beSpec(new UML::Interactions::BehaviorExecutionSpecification);
	std::shared_ptr<UML::Interactions::ExecutionOccurrenceSpecification>
								start(new UML::Interactions::ExecutionOccurrenceSpecification);
	std::shared_ptr<UML::Interactions::ExecutionOccurrenceSpecification>
								finish(new UML::Interactions::ExecutionOccurrenceSpecification);
	std::shared_ptr<UML::Interactions::GeneralOrdering>	order(new UML::Interactions::GeneralOrdering);

	beSpec->setBehavior(interaction);
	beSpec->setEnclosingInteraction(interaction);
	interaction->addFragment(beSpec);

	interaction->addLifeline(lifeline);
	interaction->addCovered(lifeline);
	lifeline->setInteraction(interaction);
	lifeline->addCoveredBy(beSpec);
	lifeline->addCoveredBy(interaction);

	start->setExecution(beSpec);
	finish->setExecution(beSpec);
	start->setCoveredRedefined(lifeline);
	finish->setCoveredRedefined(lifeline);
	beSpec->setStart(start);
	beSpec->setFinish(finish);
	interaction->addGeneralOrdering(order);
	order->setBefore(start);
	order->setAfter(finish);
	start->addToBefore(order);
	finish->addToAfter(order);
}

void TreeParserVisitor::initializeOperand(std::shared_ptr<UML::Interactions::CombinedFragment> cf,
  std::shared_ptr<UML::Interactions::InteractionOperand> operand,
  std::shared_ptr<InteractionImpl> interaction,
  std::shared_ptr<InteractionImpl> interactionBody,
  std::shared_ptr<UML::Interactions::Interaction> fragment)
{
	cf->addOperand(operand);
	operand->setEnclosingInteraction(interaction);
	operand->addFragment(interactionBody);
	interactionBody->setEnclosingInteraction(interaction);
	operand->addCovered(fragment->getLifeline()[0]);	// So far there's always exactly 1.
	fragment->getLifeline()[0]->addCoveredBy(operand);	// So far there's always exactly 1.
}

void TreeParserVisitor::appendFragment(std::shared_ptr<UML::Interactions::Interaction> compoundStmt,
  std::shared_ptr<UML::Interactions::Interaction> newStmt,
  std::shared_ptr<UML::Interactions::CombinedFragment> cf)
{
	//
	// Insert newStmt into compoundStmt's order.
	//
	// compoundStmt-(A)->newStmt
	//             -(D)->existingOrder-(B)->messageOccurrenceSpecification/after-(C)->existingOrder/toAfter
	//             -(E)->newOrder-(F)->messageOccurrenceSpecification/before-(H)->message-(I)->newStmt-(J)->cf
	//                                                                      -(G)->newOrder/toBefore
	//                           -(K)->existingFinish/after-(L)->newOrder/toAfter
	// newStmt-(M)->compoundStmt's lifeline
	//
	std::shared_ptr<UML::Interactions::BehaviorExecutionSpecification>
	  existingBeSpec(getBehaviorSpecification(compoundStmt));
	std::shared_ptr<UML::Interactions::ExecutionOccurrenceSpecification>
	  existingFinish
	    (std::dynamic_pointer_cast<UML::Interactions::ExecutionOccurrenceSpecification>(existingBeSpec->getFinish()));
	std::shared_ptr<UML::Interactions::GeneralOrdering>
	  existingOrder(existingFinish->getToAfter()[0]);
	std::shared_ptr<UML::Interactions::MessageOccurrenceSpecification>
	  messageOccurrenceSpecification(new UML::Interactions::MessageOccurrenceSpecification);
	std::shared_ptr<UML::Interactions::GeneralOrdering>
	  newOrder(new UML::Interactions::GeneralOrdering);
	std::shared_ptr<MessageImpl>
	  message(new MessageImpl);

	message->setMessageSort(UML::Interactions::SYNCHCALL);
	message->setMessageKind(UML::Interactions::COMPLETE);

	compoundStmt->addFragment(newStmt);				// (A)
	compoundStmt->addGeneralOrdering(newOrder);			// (E)  (D) is already set on entering this function.
	newOrder->setBefore(messageOccurrenceSpecification);		// (F)
	newOrder->setAfter(existingFinish);				// (K)
	messageOccurrenceSpecification->addToBefore(newOrder);		// (G)
	existingFinish->removeToAfter(existingOrder);			// (L) Breaks the old connection before making the new one.
	existingFinish->addToAfter(newOrder);				// (L)
	existingOrder->setAfter(messageOccurrenceSpecification);	// (B)
	messageOccurrenceSpecification->addToAfter(existingOrder);	// (C)
	messageOccurrenceSpecification->setMessage(message);		// (H)
	message->setSendEvent(messageOccurrenceSpecification);		// (H)
	message->setInteraction(newStmt);				// (I)
	newStmt->addFragment(cf);					// (J)
	cf->setEnclosingInteraction(newStmt);				// (J)

	std::shared_ptr<UML::Interactions::Lifeline>	newLifeline(new UML::Interactions::Lifeline);

	initializeInteraction(newStmt, newLifeline);

	for (std::shared_ptr<UML::Interactions::Lifeline> otherLifeline : compoundStmt->getLifeline())
	{
		newStmt->addLifeline(otherLifeline);			// (M)
		newStmt->addCovered(otherLifeline);			// (M)
		otherLifeline->addCoveredBy(newStmt);			// (M)
	}

#if (0)	// This part goes in the InteractionOperands' Interactions.
	//
	// Move this to the SwitchCase for inside of the InteractionOperand.
	//
	std::shared_ptr<UML::Interactions::BehaviorExecutionSpecification>
								beSpec(new UML::Interactions::BehaviorExecutionSpecification);
	std::shared_ptr<UML::Interactions::GeneralOrdering>	order(new UML::Interactions::GeneralOrdering);
	std::shared_ptr<UML::Interactions::ExecutionOccurrenceSpecification>
								start(new UML::Interactions::ExecutionOccurrenceSpecification);
	std::shared_ptr<UML::Interactions::ExecutionOccurrenceSpecification>
								finish(new UML::Interactions::ExecutionOccurrenceSpecification);

	//
	// newStmt->beSpec->(start, finish)
	//                ->order
	//                ->lifeline
	//        ->compoundStmt's lifeline
	// (start, finish)->compoundStms's lifeline->original function's interaction
	//
	newStmt->setLifeline(compoundStmt->getLifeline());
	newStmt->getLifeline()->addCoveredBy(beSpec);
	beSpec->setBehavior(newStmt);
	beSpec->setEnclosingInteraction(newStmt);
	newStmt->addFragment(beSpec);

	start->setExecution(beSpec);
	finish->setExecution(beSpec);
	start->setCoveredRedefined(compoundStmt->getLifeline());
	finish->setCoveredRedefined(compoundStmt->getLifeline());
	beSpec->setStart(start);
	beSpec->setFinish(finish);
	beSpec->addGeneralOrdering(order);
	order->setBefore(start);
	order->setAfter(finish);
	start->addToAfter(order);
	finish->addToBefore(order);
#endif
}

void TreeParserVisitor::appendFunctionCall(std::shared_ptr<UML::Interactions::Interaction> compoundStmt,
  std::shared_ptr<OperationImpl> operation,
  std::shared_ptr<UML::Interactions::Lifeline> otherLifeline,
  const clang::FullSourceLoc & callLocation,
  UML::Interactions::MessageSort callType)
{
	//
	// Insert Message to otherLifeline into compoundStmt's order.
	//
	// compoundStmt-(D)->existingOrder-(B)->messageOccurrenceSpecification/after-(C)->existingOrder/toAfter
	//             -(E)->newOrder-(F)->messageOccurrenceSpecification/before-(H)->message-(I)
	//                                                                      -(G)->newOrder/toBefore
	//                           -(K)->existingFinish/after-(L)->newOrder/toAfter
	//
	std::shared_ptr<UML::Interactions::BehaviorExecutionSpecification>
	  existingBeSpec(getBehaviorSpecification(compoundStmt));
	std::shared_ptr<UML::Interactions::ExecutionOccurrenceSpecification>
	  existingFinish
	    (std::dynamic_pointer_cast<UML::Interactions::ExecutionOccurrenceSpecification>(existingBeSpec->getFinish()));
	std::shared_ptr<UML::Interactions::GeneralOrdering>
	  existingOrder(existingFinish->getToAfter()[0]);
	std::shared_ptr<UML::Interactions::MessageOccurrenceSpecification>
	  messageOccurrenceSpecification(new UML::Interactions::MessageOccurrenceSpecification);
	std::shared_ptr<UML::Interactions::GeneralOrdering>
	  newOrder(new UML::Interactions::GeneralOrdering);
	std::shared_ptr<MessageImpl>
	  message(new MessageImpl);

	message->setMessageSort(callType);
	message->setMessageKind(UML::Interactions::COMPLETE);

	compoundStmt->addGeneralOrdering(newOrder);			// (E)  (D) is already set on entering this function.
	newOrder->setBefore(messageOccurrenceSpecification);		// (F)
	newOrder->setAfter(existingFinish);				// (K)
	messageOccurrenceSpecification->addToBefore(newOrder);		// (G)
	existingFinish->removeToAfter(existingOrder);			// (L) Breaks the old connection before making the new one.
	existingFinish->addToAfter(newOrder);				// (L)
	existingOrder->setAfter(messageOccurrenceSpecification);	// (B)
	messageOccurrenceSpecification->addToAfter(existingOrder);	// (C)
	messageOccurrenceSpecification->setMessage(message);		// (H)
	message->setSendEvent(messageOccurrenceSpecification);		// (H)

	std::shared_ptr<UML::Interactions::MessageOccurrenceSpecification>
	  receiver(new UML::Interactions::MessageOccurrenceSpecification);

	receiver->setMessage(message);
	receiver->setCoveredRedefined(otherLifeline);
	message->setReceiveEvent(receiver);
	message->setSignature(operation);

	(void )appendLocationCommentOnce(message, callLocation, "");
}

std::shared_ptr<TreeParserVisitor::DummyEndpointTuple> TreeParserVisitor::findDummyClass(const clang::CXXRecordDecl * dummyClass,
  const std::string & fullyQualifiedName)
{
	for (std::shared_ptr<DummyEndpointTuple> & endpoint : m_dummyEndpoints)
		if (fullyQualifiedName == std::get<0>(*endpoint))
			return endpoint;

	m_dummyEndpoints.emplace_back
	  (std::make_shared<DummyEndpointTuple>(fullyQualifiedName, std::make_shared<UML::Interactions::Interaction>()));

	std::shared_ptr<UML::Interactions::Interaction> &	endpoint(std::get<1>(*m_dummyEndpoints.back()));
	std::shared_ptr<UML::Interactions::Lifeline>		lifeline(new UML::Interactions::Lifeline);

	if (dummyClass)
	{
		addTemplateParameters(endpoint, dummyClass->getDescribedClassTemplate());
		addTemplateArguments(endpoint, getClassTemplateArguments(dummyClass));
	}

	endpoint->setName(fullyQualifiedName);
	//
	// This is all of the Lifeline initialization that we want to do contrary to what is done in initializeInteraction
	// to just connect the interaction and lifeline to the new class.  We need this much because a message in an
	// interaction wants to refer to the Lifeline.
	//
	endpoint->addLifeline(lifeline);
	endpoint->addCovered(lifeline);
	lifeline->setInteraction(endpoint);
	lifeline->addCoveredBy(endpoint);

	return m_dummyEndpoints.back();
}

std::shared_ptr<UML::Interactions::BehaviorExecutionSpecification>
  TreeParserVisitor::getBehaviorSpecification(std::shared_ptr<UML::Interactions::Interaction> compoundStmt)
{
	for (std::shared_ptr<UML::Interactions::InteractionFragment> fragment : compoundStmt->getFragment())
	{
		std::shared_ptr<UML::Interactions::BehaviorExecutionSpecification> beSpec
		  (std::dynamic_pointer_cast<UML::Interactions::BehaviorExecutionSpecification>(fragment));

		if (beSpec)
			return beSpec;
	}

	assert(false && "Interaction found without a BehaviorExecutionSpecification.");
}

bool TreeParserVisitor::ignoreMacroContent(clang::SourceRange sourceRange)
{
	clang::SourceLocation	loc(sourceRange.getBegin());

	if (!loc.isValid() || !loc.isMacroID())
	{
		loc	= sourceRange.getEnd();

		if (!loc.isValid() || !loc.isMacroID())
			return false;
	}

	while (loc.isValid() && loc.isMacroID())
	{
		std::string	name(clang::Lexer::getImmediateMacroName(loc, m_context->getSourceManager(), clang::LangOptions()));

		if (m_cachedIgnoredMacros.contains(name))
			return true;

		for (std::set<std::string>::const_iterator m = UMLConfig().beginIgnoredMacros();
		  m != UMLConfig().endIgnoredMacros();
		  m++)
			if (name.contains(*m))
			{
				m_cachedIgnoredMacros.insert(*m);

				return true;
			}

		loc	= m_context->getSourceManager().getImmediateMacroCallerLoc(loc);
	}

	return false;
}

void TreeParserVisitor::buildStatement(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::Stmt * compoundStatement)
{
	if (!compoundStatement)
	{
		LOG4CXX_TRACE(logger, "Skipping null statement.");
		return;
	}

	if (ignoreMacroContent(compoundStatement->getSourceRange()))
		return;

	if (clang::isa<clang::DeclStmt>(compoundStatement))
		buildDeclStmt(owningClass, function, fragment, clang::dyn_cast<clang::DeclStmt>(compoundStatement));
	else if (clang::isa<clang::NullStmt>(compoundStatement))
		buildNullStmt(owningClass, function, fragment, clang::dyn_cast<clang::NullStmt>(compoundStatement));
	else if (clang::isa<clang::CompoundStmt>(compoundStatement))
		buildCompoundStmt(owningClass, function, fragment, clang::dyn_cast<clang::CompoundStmt>(compoundStatement));
	else if (clang::isa<clang::SwitchCase>(compoundStatement))	// CaseStmt, DefaultStmt
		buildSwitchCase(owningClass, function, fragment, clang::dyn_cast<clang::SwitchCase>(compoundStatement));
	else if (clang::isa<clang::LabelStmt>(compoundStatement))	// ValueStmt is LabelStmt, AttributedStmt and ExprStmt
		buildLabelStmt(owningClass, function, fragment, clang::dyn_cast<clang::LabelStmt>(compoundStatement));
	else if (clang::isa<clang::AttributedStmt>(compoundStatement))
		buildAttributedStmt(owningClass, function, fragment, clang::dyn_cast<clang::AttributedStmt>(compoundStatement));
	else if (clang::isa<clang::IfStmt>(compoundStatement))
		buildIfStmt(owningClass, function, fragment, clang::dyn_cast<clang::IfStmt>(compoundStatement));
	else if (clang::isa<clang::SwitchStmt>(compoundStatement))
		buildSwitchStmt(owningClass, function, fragment, clang::dyn_cast<clang::SwitchStmt>(compoundStatement));
	else if (clang::isa<clang::WhileStmt>(compoundStatement))
		buildWhileStmt(owningClass, function, fragment, clang::dyn_cast<clang::WhileStmt>(compoundStatement));
	else if (clang::isa<clang::DoStmt>(compoundStatement))
		buildDoStmt(owningClass, function, fragment, clang::dyn_cast<clang::DoStmt>(compoundStatement));
	else if (clang::isa<clang::ForStmt>(compoundStatement))
		buildForStmt(owningClass, function, fragment, clang::dyn_cast<clang::ForStmt>(compoundStatement));
	else if (clang::isa<clang::CXXForRangeStmt>(compoundStatement))
		buildCXXForRangeStmt(owningClass, function, fragment, clang::dyn_cast<clang::CXXForRangeStmt>(compoundStatement));
	else if (clang::isa<clang::GotoStmt>(compoundStatement))
		buildGotoStmt(owningClass, function, fragment, clang::dyn_cast<clang::GotoStmt>(compoundStatement));
	else if (clang::isa<clang::IndirectGotoStmt>(compoundStatement))
		buildIndirectGotoStmt(owningClass, function, fragment, clang::dyn_cast<clang::IndirectGotoStmt>(compoundStatement));
	else if (clang::isa<clang::ContinueStmt>(compoundStatement))
		buildContinueStmt(owningClass, function, fragment, clang::dyn_cast<clang::ContinueStmt>(compoundStatement));
	else if (clang::isa<clang::BreakStmt>(compoundStatement))
		buildBreakStmt(owningClass, function, fragment, clang::dyn_cast<clang::BreakStmt>(compoundStatement));
	else if (clang::isa<clang::ReturnStmt>(compoundStatement))
		buildReturnStmt(owningClass, function, fragment, clang::dyn_cast<clang::ReturnStmt>(compoundStatement));
	else if (clang::isa<clang::CapturedStmt>(compoundStatement))
		buildCapturedStmt(owningClass, function, fragment, clang::dyn_cast<clang::CapturedStmt>(compoundStatement));
	else if (clang::isa<clang::CXXCatchStmt>(compoundStatement))
		buildCXXCatchStmt(owningClass, function, fragment, clang::dyn_cast<clang::CXXCatchStmt>(compoundStatement));
	else if (clang::isa<clang::CXXTryStmt>(compoundStatement))
		buildCXXTryStmt(owningClass, function, fragment, clang::dyn_cast<clang::CXXTryStmt>(compoundStatement));
	else if (clang::isa<clang::CoroutineBodyStmt>(compoundStatement))
		buildCoroutineBodyStmt(owningClass, function, fragment,
		  clang::dyn_cast<clang::CoroutineBodyStmt>(compoundStatement));
	else if (clang::isa<clang::CoreturnStmt>(compoundStatement))
		buildCoreturnStmt(owningClass, function, fragment, clang::dyn_cast<clang::CoreturnStmt>(compoundStatement));
	else if (clang::isa<clang::Expr>(compoundStatement))
		buildExpression(owningClass, function, fragment, clang::dyn_cast<clang::Expr>(compoundStatement));
	else
	{
	}

	//
	// Eventually do this loop.
	//
	for (const clang::Stmt * statment : compoundStatement->children())
	{
//		buildExpression(owningClass, function, fragment, clang::dyn_cast<clang::Expr>(compoundStatement));
	}
}

//
// This is present because there are places in the Stmt parsers that may contain an explicit Expr instead of a Stmt.
// Just call this instead of casting up to Stmt and back down and going through 20 unnecessary Stmt type tests.
//
// There are two versions of this functino and its descendants because we need two different outputs with very different
// "expressions" of the content for different purposes.  One is just looking to extract all of the Interactions, i.e.,
// function calls, from the expressions.  The other is looking for a string representation to place in the non-UML
// constraint expressions scattered around the language, particularly in InteractionOperands.
//
void TreeParserVisitor::buildExpression(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::Expr * expression)
{
	if (!expression)
	{
		LOG4CXX_TRACE(logger, "Skipping null expression.");
		return;
	}

	if (ignoreMacroContent(expression->getSourceRange()))
		return;

	if (clang::isa<clang::CXXRewrittenBinaryOperator>(expression))
		buildCXXRewrittenBinaryOperator(owningClass, function, fragment,
		  clang::dyn_cast<clang::CXXRewrittenBinaryOperator>(expression));
	else if (clang::isa<clang::CXXBoolLiteralExpr>(expression))
		buildCXXBoolLiteralExpr(owningClass, function, fragment, clang::dyn_cast<clang::CXXBoolLiteralExpr>(expression));
	else if (clang::isa<clang::CXXNullPtrLiteralExpr>(expression))
		buildCXXNullPtrLiteralExpr(owningClass, function, fragment,
		  clang::dyn_cast<clang::CXXNullPtrLiteralExpr>(expression));
	else if (clang::isa<clang::CXXStdInitializerListExpr>(expression))
		buildCXXStdInitializerListExpr(owningClass, function, fragment,
		  clang::dyn_cast<clang::CXXStdInitializerListExpr>(expression));
	else if (clang::isa<clang::CXXTypeidExpr>(expression))
		buildCXXTypeidExpr(owningClass, function, fragment, clang::dyn_cast<clang::CXXTypeidExpr>(expression));
	else if (clang::isa<clang::CXXThisExpr>(expression))
		buildCXXThisExpr(owningClass, function, fragment, clang::dyn_cast<clang::CXXThisExpr>(expression));
	else if (clang::isa<clang::CXXThrowExpr>(expression))
		buildCXXThrowExpr(owningClass, function, fragment, clang::dyn_cast<clang::CXXThrowExpr>(expression));
	else if (clang::isa<clang::CXXDefaultArgExpr>(expression))
		buildCXXDefaultArgExpr(owningClass, function, fragment, clang::dyn_cast<clang::CXXDefaultArgExpr>(expression));
	else if (clang::isa<clang::CXXDefaultInitExpr>(expression))
		buildCXXDefaultInitExpr(owningClass, function, fragment, clang::dyn_cast<clang::CXXDefaultInitExpr>(expression));
	else if (clang::isa<clang::CXXBindTemporaryExpr>(expression))
		buildCXXBindTemporaryExpr(owningClass, function, fragment, clang::dyn_cast<clang::CXXBindTemporaryExpr>(expression));
	else if (clang::isa<clang::CXXConstructExpr>(expression))
		buildCXXConstructExpr(owningClass, function, fragment, clang::dyn_cast<clang::CXXConstructExpr>(expression));
	else if (clang::isa<clang::CXXInheritedCtorInitExpr>(expression))
		buildCXXInheritedCtorInitExpr(owningClass, function, fragment,
		  clang::dyn_cast<clang::CXXInheritedCtorInitExpr>(expression));
	else if (clang::isa<clang::LambdaExpr>(expression))
		buildLambdaExpr(owningClass, function, fragment, clang::dyn_cast<clang::LambdaExpr>(expression));
	else if (clang::isa<clang::CXXScalarValueInitExpr>(expression))
		buildCXXScalarValueInitExpr(owningClass, function, fragment,
		  clang::dyn_cast<clang::CXXScalarValueInitExpr>(expression));
	else if (clang::isa<clang::CXXNewExpr   >(expression))
		buildCXXNewExpr(owningClass, function, fragment, clang::dyn_cast<clang::CXXNewExpr>(expression));
	else if (clang::isa<clang::CXXDeleteExpr>(expression))
		buildCXXDeleteExpr(owningClass, function, fragment, clang::dyn_cast<clang::CXXDeleteExpr>(expression));
	else if (clang::isa<clang::CXXPseudoDestructorExpr>(expression))
		buildCXXPseudoDestructorExpr(owningClass, function, fragment,
		  clang::dyn_cast<clang::CXXPseudoDestructorExpr>(expression));
	else if (clang::isa<clang::TypeTraitExpr   >(expression))
		buildTypeTraitExpr(owningClass, function, fragment, clang::dyn_cast<clang::TypeTraitExpr>(expression));
	else if (clang::isa<clang::ArrayTypeTraitExpr>(expression))
		buildArrayTypeTraitExpr(owningClass, function, fragment, clang::dyn_cast<clang::ArrayTypeTraitExpr>(expression));
	else if (clang::isa<clang::ExpressionTraitExpr>(expression))
		buildExpressionTraitExpr(owningClass, function, fragment, clang::dyn_cast<clang::ExpressionTraitExpr>(expression));
	else if (clang::isa<clang::OverloadExpr>(expression))
		buildOverloadExpr(owningClass, function, fragment, clang::dyn_cast<clang::OverloadExpr>(expression));
	else if (clang::isa<clang::DependentScopeDeclRefExpr   >(expression))
		buildDependentScopeDeclRefExpr(owningClass, function, fragment,
		  clang::dyn_cast<clang::DependentScopeDeclRefExpr>(expression));
	else if (clang::isa<clang::CXXUnresolvedConstructExpr   >(expression))
		buildCXXUnresolvedConstructExpr(owningClass, function, fragment,
		  clang::dyn_cast<clang::CXXUnresolvedConstructExpr>(expression));
	else if (clang::isa<clang::CXXDependentScopeMemberExpr   >(expression))
		buildCXXDependentScopeMemberExpr(owningClass, function, fragment,
		  clang::dyn_cast<clang::CXXDependentScopeMemberExpr>(expression));
	else if (clang::isa<clang::CXXNoexceptExpr>(expression))
		buildCXXNoexceptExpr(owningClass, function, fragment, clang::dyn_cast<clang::CXXNoexceptExpr>(expression));
	else if (clang::isa<clang::PackExpansionExpr>(expression))
		buildPackExpansionExpr(owningClass, function, fragment, clang::dyn_cast<clang::PackExpansionExpr>(expression));
	else if (clang::isa<clang::SizeOfPackExpr   >(expression))
		buildSizeOfPackExpr(owningClass, function, fragment, clang::dyn_cast<clang::SizeOfPackExpr>(expression));
	else if (clang::isa<clang::SubstNonTypeTemplateParmExpr>(expression))
		buildSubstNonTypeTemplateParmExpr(owningClass, function, fragment,
		  clang::dyn_cast<clang::SubstNonTypeTemplateParmExpr>(expression));
	else if (clang::isa<clang::SubstNonTypeTemplateParmPackExpr>(expression))
		buildSubstNonTypeTemplateParmPackExpr(owningClass, function, fragment,
		  clang::dyn_cast<clang::SubstNonTypeTemplateParmPackExpr>(expression));
	else if (clang::isa<clang::FunctionParmPackExpr   >(expression))
		buildFunctionParmPackExpr(owningClass, function, fragment, clang::dyn_cast<clang::FunctionParmPackExpr>(expression));
	else if (clang::isa<clang::MaterializeTemporaryExpr>(expression))
		buildMaterializeTemporaryExpr(owningClass, function, fragment,
		  clang::dyn_cast<clang::MaterializeTemporaryExpr>(expression));
	else if (clang::isa<clang::CXXFoldExpr>(expression))
		buildCXXFoldExpr(owningClass, function, fragment, clang::dyn_cast<clang::CXXFoldExpr>(expression));
	else if (clang::isa<clang::CoroutineSuspendExpr>(expression))
		buildCoroutineSuspendExpr(owningClass, function, fragment, clang::dyn_cast<clang::CoroutineSuspendExpr>(expression));
	else if (clang::isa<clang::DependentCoawaitExpr>(expression))
		buildDependentCoawaitExpr(owningClass, function, fragment, clang::dyn_cast<clang::DependentCoawaitExpr>(expression));
	else if (clang::isa<clang::FullExpr>(expression))
		buildFullExpr(owningClass, function, fragment, clang::dyn_cast<clang::FullExpr>(expression));
	else if (clang::isa<clang::OpaqueValueExpr>(expression))
		buildOpaqueValueExpr(owningClass, function, fragment, clang::dyn_cast<clang::OpaqueValueExpr>(expression));
	else if (clang::isa<clang::DeclRefExpr   >(expression))
		buildDeclRefExpr(owningClass, function, fragment, clang::dyn_cast<clang::DeclRefExpr>(expression));
	else if (clang::isa<clang::IntegerLiteral>(expression))
		buildIntegerLiteral(owningClass, function, fragment, clang::dyn_cast<clang::IntegerLiteral>(expression));
	else if (clang::isa<clang::FixedPointLiteral>(expression))
		buildFixedPointLiteral(owningClass, function, fragment, clang::dyn_cast<clang::FixedPointLiteral>(expression));
	else if (clang::isa<clang::CharacterLiteral>(expression))
		buildCharacterLiteral(owningClass, function, fragment, clang::dyn_cast<clang::CharacterLiteral>(expression));
	else if (clang::isa<clang::FloatingLiteral>(expression))
		buildFloatingLiteral(owningClass, function, fragment, clang::dyn_cast<clang::FloatingLiteral>(expression));
	else if (clang::isa<clang::ImaginaryLiteral>(expression))
		buildImaginaryLiteral(owningClass, function, fragment, clang::dyn_cast<clang::ImaginaryLiteral>(expression));
	else if (clang::isa<clang::StringLiteral   >(expression))
		buildStringLiteral(owningClass, function, fragment, clang::dyn_cast<clang::StringLiteral>(expression));
	else if (clang::isa<clang::PredefinedExpr   >(expression))
		buildPredefinedExpr(owningClass, function, fragment, clang::dyn_cast<clang::PredefinedExpr>(expression));
	else if (clang::isa<clang::ParenExpr>(expression))
		buildParenExpr(owningClass, function, fragment, clang::dyn_cast<clang::ParenExpr>(expression));
	else if (clang::isa<clang::UnaryOperator   >(expression))
		buildUnaryOperator(owningClass, function, fragment, clang::dyn_cast<clang::UnaryOperator>(expression));
	else if (clang::isa<clang::OffsetOfExpr  >(expression))
		buildOffsetOfExpr(owningClass, function, fragment, clang::dyn_cast<clang::OffsetOfExpr>(expression));
	else if (clang::isa<clang::UnaryExprOrTypeTraitExpr>(expression))
		buildUnaryExprOrTypeTraitExpr(owningClass, function, fragment,
		  clang::dyn_cast<clang::UnaryExprOrTypeTraitExpr>(expression));
	else if (clang::isa<clang::ArraySubscriptExpr>(expression))
		buildArraySubscriptExpr(owningClass, function, fragment, clang::dyn_cast<clang::ArraySubscriptExpr>(expression));
	else if (clang::isa<clang::MatrixSubscriptExpr>(expression))
		buildMatrixSubscriptExpr(owningClass, function, fragment, clang::dyn_cast<clang::MatrixSubscriptExpr>(expression));
	else if (clang::isa<clang::CallExpr>(expression))
		buildCallExpr(owningClass, function, fragment, clang::dyn_cast<clang::CallExpr>(expression));
	else if (clang::isa<clang::MemberExpr   >(expression))
		buildMemberExpr(owningClass, function, fragment, clang::dyn_cast<clang::MemberExpr>(expression));
	else if (clang::isa<clang::CompoundLiteralExpr>(expression))
		buildCompoundLiteralExpr(owningClass, function, fragment, clang::dyn_cast<clang::CompoundLiteralExpr>(expression));
	else if (clang::isa<clang::CastExpr>(expression))
		buildCastExpr(owningClass, function, fragment, clang::dyn_cast<clang::CastExpr>(expression));
	else if (clang::isa<clang::BinaryOperator>(expression))
		buildBinaryOperator(owningClass, function, fragment, clang::dyn_cast<clang::BinaryOperator>(expression));
	else if (clang::isa<clang::ConditionalOperator>(expression))
		buildConditionalOperator(owningClass, function, fragment, clang::dyn_cast<clang::ConditionalOperator>(expression));
	else if (clang::isa<clang::BinaryConditionalOperator>(expression))
		buildBinaryConditionalOperator(owningClass, function, fragment,
		  clang::dyn_cast<clang::BinaryConditionalOperator>(expression));
	else if (clang::isa<clang::AddrLabelExpr>(expression))
		buildAddrLabelExpr(owningClass, function, fragment, clang::dyn_cast<clang::AddrLabelExpr>(expression));
	else if (clang::isa<clang::StmtExpr>(expression))
		buildStmtExpr(owningClass, function, fragment, clang::dyn_cast<clang::StmtExpr>(expression));
	else if (clang::isa<clang::ShuffleVectorExpr>(expression))
		buildShuffleVectorExpr(owningClass, function, fragment, clang::dyn_cast<clang::ShuffleVectorExpr>(expression));
	else if (clang::isa<clang::ConvertVectorExpr>(expression))
		buildConvertVectorExpr(owningClass, function, fragment, clang::dyn_cast<clang::ConvertVectorExpr>(expression));
	else if (clang::isa<clang::ChooseExpr>(expression))
		buildChooseExpr(owningClass, function, fragment, clang::dyn_cast<clang::ChooseExpr>(expression));
	else if (clang::isa<clang::GNUNullExpr>(expression))
		buildGNUNullExpr(owningClass, function, fragment, clang::dyn_cast<clang::GNUNullExpr>(expression));
	else if (clang::isa<clang::VAArgExpr>(expression))
		buildVAArgExpr(owningClass, function, fragment, clang::dyn_cast<clang::VAArgExpr>(expression));
	else if (clang::isa<clang::SourceLocExpr>(expression))
		buildSourceLocExpr(owningClass, function, fragment, clang::dyn_cast<clang::SourceLocExpr>(expression));
	else if (clang::isa<clang::InitListExpr>(expression))
		buildInitListExpr(owningClass, function, fragment, clang::dyn_cast<clang::InitListExpr>(expression));
	else if (clang::isa<clang::DesignatedInitExpr   >(expression))
		buildDesignatedInitExpr(owningClass, function, fragment, clang::dyn_cast<clang::DesignatedInitExpr>(expression));
	else if (clang::isa<clang::NoInitExpr>(expression))
		buildNoInitExpr(owningClass, function, fragment, clang::dyn_cast<clang::NoInitExpr>(expression));
	else if (clang::isa<clang::DesignatedInitUpdateExpr>(expression))
		buildDesignatedInitUpdateExpr(owningClass, function, fragment,
		  clang::dyn_cast<clang::DesignatedInitUpdateExpr>(expression));
	else if (clang::isa<clang::ArrayInitLoopExpr>(expression))
		buildArrayInitLoopExpr(owningClass, function, fragment, clang::dyn_cast<clang::ArrayInitLoopExpr>(expression));
	else if (clang::isa<clang::ArrayInitIndexExpr>(expression))
		buildArrayInitIndexExpr(owningClass, function, fragment, clang::dyn_cast<clang::ArrayInitIndexExpr>(expression));
	else if (clang::isa<clang::ImplicitValueInitExpr>(expression))
		buildImplicitValueInitExpr(owningClass, function, fragment,
		  clang::dyn_cast<clang::ImplicitValueInitExpr>(expression));
	else if (clang::isa<clang::ParenListExpr   >(expression))
		buildParenListExpr(owningClass, function, fragment, clang::dyn_cast<clang::ParenListExpr>(expression));
	else if (clang::isa<clang::GenericSelectionExpr   >(expression))
		buildGenericSelectionExpr(owningClass, function, fragment, clang::dyn_cast<clang::GenericSelectionExpr>(expression));
	else if (clang::isa<clang::ExtVectorElementExpr>(expression))
		buildExtVectorElementExpr(owningClass, function, fragment, clang::dyn_cast<clang::ExtVectorElementExpr>(expression));
	else if (clang::isa<clang::BlockExpr>(expression))
		buildBlockExpr(owningClass, function, fragment, clang::dyn_cast<clang::BlockExpr>(expression));
	else if (clang::isa<clang::AsTypeExpr>(expression))
		buildAsTypeExpr(owningClass, function, fragment, clang::dyn_cast<clang::AsTypeExpr>(expression));
	else if (clang::isa<clang::PseudoObjectExpr   >(expression))
		buildPseudoObjectExpr(owningClass, function, fragment, clang::dyn_cast<clang::PseudoObjectExpr>(expression));
	else if (clang::isa<clang::AtomicExpr>(expression))
		buildAtomicExpr(owningClass, function, fragment, clang::dyn_cast<clang::AtomicExpr>(expression));
	else
	{
	}
}

//
// These functions return their stringstream argument.
//
std::stringstream & TreeParserVisitor::buildExpression(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::Expr * expression)
{
	if (!expression)
	{
		LOG4CXX_TRACE(logger, "Skipping null expression string.");
		return sstream;
	}

	if (clang::isa<clang::CXXRewrittenBinaryOperator>(expression))
		return buildCXXRewrittenBinaryOperator(owningClass, sstream,
		  clang::dyn_cast<clang::CXXRewrittenBinaryOperator>(expression));
	else if (clang::isa<clang::CXXBoolLiteralExpr>(expression))
		return buildCXXBoolLiteralExpr(owningClass, sstream, clang::dyn_cast<clang::CXXBoolLiteralExpr>(expression));
	else if (clang::isa<clang::CXXNullPtrLiteralExpr>(expression))
		return buildCXXNullPtrLiteralExpr(owningClass, sstream,
		  clang::dyn_cast<clang::CXXNullPtrLiteralExpr>(expression));
	else if (clang::isa<clang::CXXStdInitializerListExpr>(expression))
		return buildCXXStdInitializerListExpr(owningClass, sstream,
		  clang::dyn_cast<clang::CXXStdInitializerListExpr>(expression));
	else if (clang::isa<clang::CXXTypeidExpr>(expression))
		return buildCXXTypeidExpr(owningClass, sstream, clang::dyn_cast<clang::CXXTypeidExpr>(expression));
	else if (clang::isa<clang::CXXThisExpr>(expression))
		return buildCXXThisExpr(owningClass, sstream, clang::dyn_cast<clang::CXXThisExpr>(expression));
	else if (clang::isa<clang::CXXThrowExpr>(expression))
		return buildCXXThrowExpr(owningClass, sstream, clang::dyn_cast<clang::CXXThrowExpr>(expression));
	else if (clang::isa<clang::CXXDefaultArgExpr>(expression))
		return buildCXXDefaultArgExpr(owningClass, sstream, clang::dyn_cast<clang::CXXDefaultArgExpr>(expression));
	else if (clang::isa<clang::CXXDefaultInitExpr>(expression))
		return buildCXXDefaultInitExpr(owningClass, sstream, clang::dyn_cast<clang::CXXDefaultInitExpr>(expression));
	else if (clang::isa<clang::CXXBindTemporaryExpr>(expression))
		return buildCXXBindTemporaryExpr(owningClass, sstream, clang::dyn_cast<clang::CXXBindTemporaryExpr>(expression));
	else if (clang::isa<clang::CXXConstructExpr>(expression))
		return buildCXXConstructExpr(owningClass, sstream, clang::dyn_cast<clang::CXXConstructExpr>(expression));
	else if (clang::isa<clang::CXXInheritedCtorInitExpr>(expression))
		return buildCXXInheritedCtorInitExpr(owningClass, sstream,
		  clang::dyn_cast<clang::CXXInheritedCtorInitExpr>(expression));
	else if (clang::isa<clang::LambdaExpr>(expression))
		return buildLambdaExpr(owningClass, sstream, clang::dyn_cast<clang::LambdaExpr>(expression));
	else if (clang::isa<clang::CXXScalarValueInitExpr>(expression))
		return buildCXXScalarValueInitExpr(owningClass, sstream,
		  clang::dyn_cast<clang::CXXScalarValueInitExpr>(expression));
	else if (clang::isa<clang::CXXNewExpr   >(expression))
		return buildCXXNewExpr(owningClass, sstream, clang::dyn_cast<clang::CXXNewExpr>(expression));
	else if (clang::isa<clang::CXXDeleteExpr>(expression))
		return buildCXXDeleteExpr(owningClass, sstream, clang::dyn_cast<clang::CXXDeleteExpr>(expression));
	else if (clang::isa<clang::CXXPseudoDestructorExpr>(expression))
		return buildCXXPseudoDestructorExpr(owningClass, sstream,
		  clang::dyn_cast<clang::CXXPseudoDestructorExpr>(expression));
	else if (clang::isa<clang::TypeTraitExpr   >(expression))
		return buildTypeTraitExpr(owningClass, sstream, clang::dyn_cast<clang::TypeTraitExpr>(expression));
	else if (clang::isa<clang::ArrayTypeTraitExpr>(expression))
		return buildArrayTypeTraitExpr(owningClass, sstream, clang::dyn_cast<clang::ArrayTypeTraitExpr>(expression));
	else if (clang::isa<clang::ExpressionTraitExpr>(expression))
		return buildExpressionTraitExpr(owningClass, sstream, clang::dyn_cast<clang::ExpressionTraitExpr>(expression));
	else if (clang::isa<clang::OverloadExpr>(expression))
		return buildOverloadExpr(owningClass, sstream, clang::dyn_cast<clang::OverloadExpr>(expression));
	else if (clang::isa<clang::DependentScopeDeclRefExpr   >(expression))
		return buildDependentScopeDeclRefExpr(owningClass, sstream,
		  clang::dyn_cast<clang::DependentScopeDeclRefExpr>(expression));
	else if (clang::isa<clang::CXXUnresolvedConstructExpr   >(expression))
		return buildCXXUnresolvedConstructExpr(owningClass, sstream,
		  clang::dyn_cast<clang::CXXUnresolvedConstructExpr>(expression));
	else if (clang::isa<clang::CXXDependentScopeMemberExpr   >(expression))
		return buildCXXDependentScopeMemberExpr(owningClass, sstream,
		  clang::dyn_cast<clang::CXXDependentScopeMemberExpr>(expression));
	else if (clang::isa<clang::CXXNoexceptExpr>(expression))
		return buildCXXNoexceptExpr(owningClass, sstream, clang::dyn_cast<clang::CXXNoexceptExpr>(expression));
	else if (clang::isa<clang::PackExpansionExpr>(expression))
		return buildPackExpansionExpr(owningClass, sstream, clang::dyn_cast<clang::PackExpansionExpr>(expression));
	else if (clang::isa<clang::SizeOfPackExpr   >(expression))
		return buildSizeOfPackExpr(owningClass, sstream, clang::dyn_cast<clang::SizeOfPackExpr>(expression));
	else if (clang::isa<clang::SubstNonTypeTemplateParmExpr>(expression))
		return buildSubstNonTypeTemplateParmExpr(owningClass, sstream,
		  clang::dyn_cast<clang::SubstNonTypeTemplateParmExpr>(expression));
	else if (clang::isa<clang::SubstNonTypeTemplateParmPackExpr>(expression))
		return buildSubstNonTypeTemplateParmPackExpr(owningClass, sstream,
		  clang::dyn_cast<clang::SubstNonTypeTemplateParmPackExpr>(expression));
	else if (clang::isa<clang::FunctionParmPackExpr   >(expression))
		return buildFunctionParmPackExpr(owningClass, sstream, clang::dyn_cast<clang::FunctionParmPackExpr>(expression));
	else if (clang::isa<clang::MaterializeTemporaryExpr>(expression))
		return buildMaterializeTemporaryExpr(owningClass, sstream,
		  clang::dyn_cast<clang::MaterializeTemporaryExpr>(expression));
	else if (clang::isa<clang::CXXFoldExpr>(expression))
		return buildCXXFoldExpr(owningClass, sstream, clang::dyn_cast<clang::CXXFoldExpr>(expression));
	else if (clang::isa<clang::CoroutineSuspendExpr>(expression))
		return buildCoroutineSuspendExpr(owningClass, sstream, clang::dyn_cast<clang::CoroutineSuspendExpr>(expression));
	else if (clang::isa<clang::DependentCoawaitExpr>(expression))
		return buildDependentCoawaitExpr(owningClass, sstream, clang::dyn_cast<clang::DependentCoawaitExpr>(expression));
	else if (clang::isa<clang::FullExpr>(expression))
		return buildFullExpr(owningClass, sstream, clang::dyn_cast<clang::FullExpr>(expression));
	else if (clang::isa<clang::OpaqueValueExpr>(expression))
		return buildOpaqueValueExpr(owningClass, sstream, clang::dyn_cast<clang::OpaqueValueExpr>(expression));
	else if (clang::isa<clang::DeclRefExpr   >(expression))
		return buildDeclRefExpr(owningClass, sstream, clang::dyn_cast<clang::DeclRefExpr>(expression));
	else if (clang::isa<clang::IntegerLiteral>(expression))
		return buildIntegerLiteral(owningClass, sstream, clang::dyn_cast<clang::IntegerLiteral>(expression));
	else if (clang::isa<clang::FixedPointLiteral>(expression))
		return buildFixedPointLiteral(owningClass, sstream, clang::dyn_cast<clang::FixedPointLiteral>(expression));
	else if (clang::isa<clang::CharacterLiteral>(expression))
		return buildCharacterLiteral(owningClass, sstream, clang::dyn_cast<clang::CharacterLiteral>(expression));
	else if (clang::isa<clang::FloatingLiteral>(expression))
		return buildFloatingLiteral(owningClass, sstream, clang::dyn_cast<clang::FloatingLiteral>(expression));
	else if (clang::isa<clang::ImaginaryLiteral>(expression))
		return buildImaginaryLiteral(owningClass, sstream, clang::dyn_cast<clang::ImaginaryLiteral>(expression));
	else if (clang::isa<clang::StringLiteral   >(expression))
		return buildStringLiteral(owningClass, sstream, clang::dyn_cast<clang::StringLiteral>(expression));
	else if (clang::isa<clang::PredefinedExpr   >(expression))
		return buildPredefinedExpr(owningClass, sstream, clang::dyn_cast<clang::PredefinedExpr>(expression));
	else if (clang::isa<clang::ParenExpr>(expression))
		return buildParenExpr(owningClass, sstream, clang::dyn_cast<clang::ParenExpr>(expression));
	else if (clang::isa<clang::UnaryOperator   >(expression))
		return buildUnaryOperator(owningClass, sstream, clang::dyn_cast<clang::UnaryOperator>(expression));
	else if (clang::isa<clang::OffsetOfExpr  >(expression))
		return buildOffsetOfExpr(owningClass, sstream, clang::dyn_cast<clang::OffsetOfExpr>(expression));
	else if (clang::isa<clang::UnaryExprOrTypeTraitExpr>(expression))
		return buildUnaryExprOrTypeTraitExpr(owningClass, sstream,
		  clang::dyn_cast<clang::UnaryExprOrTypeTraitExpr>(expression));
	else if (clang::isa<clang::ArraySubscriptExpr>(expression))
		return buildArraySubscriptExpr(owningClass, sstream, clang::dyn_cast<clang::ArraySubscriptExpr>(expression));
	else if (clang::isa<clang::MatrixSubscriptExpr>(expression))
		return buildMatrixSubscriptExpr(owningClass, sstream, clang::dyn_cast<clang::MatrixSubscriptExpr>(expression));
	else if (clang::isa<clang::CallExpr>(expression))
		return buildCallExpr(owningClass, sstream, clang::dyn_cast<clang::CallExpr>(expression));
	else if (clang::isa<clang::MemberExpr>(expression))
		return buildMemberExpr(owningClass, sstream, clang::dyn_cast<clang::MemberExpr>(expression));
	else if (clang::isa<clang::CompoundLiteralExpr>(expression))
		return buildCompoundLiteralExpr(owningClass, sstream, clang::dyn_cast<clang::CompoundLiteralExpr>(expression));
	else if (clang::isa<clang::CastExpr>(expression))
		return buildCastExpr(owningClass, sstream, clang::dyn_cast<clang::CastExpr>(expression));
	else if (clang::isa<clang::BinaryOperator>(expression))
		return buildBinaryOperator(owningClass, sstream, clang::dyn_cast<clang::BinaryOperator>(expression));
	else if (clang::isa<clang::ConditionalOperator>(expression))
		return buildConditionalOperator(owningClass, sstream, clang::dyn_cast<clang::ConditionalOperator>(expression));
	else if (clang::isa<clang::BinaryConditionalOperator>(expression))
		return buildBinaryConditionalOperator(owningClass, sstream,
		  clang::dyn_cast<clang::BinaryConditionalOperator>(expression));
	else if (clang::isa<clang::AddrLabelExpr>(expression))
		return buildAddrLabelExpr(owningClass, sstream, clang::dyn_cast<clang::AddrLabelExpr>(expression));
	else if (clang::isa<clang::StmtExpr>(expression))
		return buildStmtExpr(owningClass, sstream, clang::dyn_cast<clang::StmtExpr>(expression));
	else if (clang::isa<clang::ShuffleVectorExpr>(expression))
		return buildShuffleVectorExpr(owningClass, sstream, clang::dyn_cast<clang::ShuffleVectorExpr>(expression));
	else if (clang::isa<clang::ConvertVectorExpr>(expression))
		return buildConvertVectorExpr(owningClass, sstream, clang::dyn_cast<clang::ConvertVectorExpr>(expression));
	else if (clang::isa<clang::ChooseExpr>(expression))
		return buildChooseExpr(owningClass, sstream, clang::dyn_cast<clang::ChooseExpr>(expression));
	else if (clang::isa<clang::GNUNullExpr>(expression))
		return buildGNUNullExpr(owningClass, sstream, clang::dyn_cast<clang::GNUNullExpr>(expression));
	else if (clang::isa<clang::VAArgExpr>(expression))
		return buildVAArgExpr(owningClass, sstream, clang::dyn_cast<clang::VAArgExpr>(expression));
	else if (clang::isa<clang::SourceLocExpr>(expression))
		return buildSourceLocExpr(owningClass, sstream, clang::dyn_cast<clang::SourceLocExpr>(expression));
	else if (clang::isa<clang::InitListExpr>(expression))
		return buildInitListExpr(owningClass, sstream, clang::dyn_cast<clang::InitListExpr>(expression));
	else if (clang::isa<clang::DesignatedInitExpr   >(expression))
		return buildDesignatedInitExpr(owningClass, sstream, clang::dyn_cast<clang::DesignatedInitExpr>(expression));
	else if (clang::isa<clang::NoInitExpr>(expression))
		return buildNoInitExpr(owningClass, sstream, clang::dyn_cast<clang::NoInitExpr>(expression));
	else if (clang::isa<clang::DesignatedInitUpdateExpr>(expression))
		return buildDesignatedInitUpdateExpr(owningClass, sstream,
		  clang::dyn_cast<clang::DesignatedInitUpdateExpr>(expression));
	else if (clang::isa<clang::ArrayInitLoopExpr>(expression))
		return buildArrayInitLoopExpr(owningClass, sstream, clang::dyn_cast<clang::ArrayInitLoopExpr>(expression));
	else if (clang::isa<clang::ArrayInitIndexExpr>(expression))
		return buildArrayInitIndexExpr(owningClass, sstream, clang::dyn_cast<clang::ArrayInitIndexExpr>(expression));
	else if (clang::isa<clang::ImplicitValueInitExpr>(expression))
		return buildImplicitValueInitExpr(owningClass, sstream,
		  clang::dyn_cast<clang::ImplicitValueInitExpr>(expression));
	else if (clang::isa<clang::ParenListExpr   >(expression))
		return buildParenListExpr(owningClass, sstream, clang::dyn_cast<clang::ParenListExpr>(expression));
	else if (clang::isa<clang::GenericSelectionExpr   >(expression))
		return buildGenericSelectionExpr(owningClass, sstream, clang::dyn_cast<clang::GenericSelectionExpr>(expression));
	else if (clang::isa<clang::ExtVectorElementExpr>(expression))
		return buildExtVectorElementExpr(owningClass, sstream, clang::dyn_cast<clang::ExtVectorElementExpr>(expression));
	else if (clang::isa<clang::BlockExpr>(expression))
		return buildBlockExpr(owningClass, sstream, clang::dyn_cast<clang::BlockExpr>(expression));
	else if (clang::isa<clang::AsTypeExpr>(expression))
		return buildAsTypeExpr(owningClass, sstream, clang::dyn_cast<clang::AsTypeExpr>(expression));
	else if (clang::isa<clang::PseudoObjectExpr   >(expression))
		return buildPseudoObjectExpr(owningClass, sstream, clang::dyn_cast<clang::PseudoObjectExpr>(expression));
	else if (clang::isa<clang::AtomicExpr>(expression))
		return buildAtomicExpr(owningClass, sstream, clang::dyn_cast<clang::AtomicExpr>(expression));
	else
	{
		return sstream;
	}
}

void TreeParserVisitor::buildDeclStmt(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::DeclStmt * declStatement)
{
	for (const clang::Decl * decl : declStatement->decls())
	{
		const clang::VarDecl *	varDecl(clang::dyn_cast<clang::VarDecl>(decl));

		if (varDecl && varDecl->isThisDeclarationADefinition() && varDecl->hasInit())
			buildExpression(owningClass, function, fragment, varDecl->getInit());
	}
}

void TreeParserVisitor::buildNullStmt(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::NullStmt * nullStatement)
{
	// Nothing to see here.
}

//
// This function differs from buildStatement by creating the nested statement instead of differentiating the statement types.
//
void TreeParserVisitor::buildCompoundStmt(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::CompoundStmt * compoundStatement)
{
	//
	// In C++ this would be a block that establishes an anonymous scope for variables, but doesn't have
	// a diagramming representation in UML.  Hopefully we can rely on other statements in the AST to
	// represent implicitly calling destructors.
	//
	// Therefore just iterate the statements into the current fragment instead of creating a new one.
	//
	for (const clang::Stmt * statement : compoundStatement->body())
		buildStatement(owningClass, function, fragment, statement);
}

void TreeParserVisitor::buildSwitchCase(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::SwitchCase * switchCaseStatement)
{
	for (const clang::Stmt * statement : switchCaseStatement->children())
		buildStatement(owningClass, function, fragment, statement);
}

void TreeParserVisitor::buildLabelStmt(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::LabelStmt * labelStatement)
{
	addLabelComment(fragment, labelStatement->getName());
	buildStatement(owningClass, function, fragment, labelStatement->getSubStmt());
}

void TreeParserVisitor::buildAttributedStmt(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::AttributedStmt * attributedStatement)
{
	addAttributeComment(fragment, attributedStatement->getAttrs());
	buildStatement(owningClass, function, fragment, attributedStatement->getSubStmt());
}

void TreeParserVisitor::buildIfStmt(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::IfStmt * ifStatement)
{
	std::stringstream					condition;
	std::shared_ptr<InteractionImpl>			interaction(new InteractionImpl);
	std::shared_ptr<UML::Interactions::CombinedFragment>	cf(new UML::Interactions::CombinedFragment);

	cf->setInteractionOperator(UML::Interactions::ALT);

	appendFragment(fragment, interaction, cf);
	//
	// We need both of these calls here, one to add any function calls to the interaction sequence,
	// and one to put the text of the expression in the ALT block in the diagram.
	//
	buildExpression(owningClass, function, interaction, ifStatement->getCond());
	(void )buildExpression(owningClass, condition, ifStatement->getCond());


	if (ifStatement->getThen())	// This will probably always be true, unless empty blocks get left out of the AST.
	{
		std::shared_ptr<UML::Interactions::InteractionConstraint>
								caseConstraint(new UML::Interactions::InteractionConstraint);
		std::shared_ptr<StringValueSpecification>	caseValue(new StringValueSpecification(condition.str()));

		caseConstraint->setSpecification(caseValue);

		std::shared_ptr<UML::Interactions::InteractionOperand>	operand(new UML::Interactions::InteractionOperand);
		std::shared_ptr<InteractionImpl>			interactionBody(new InteractionImpl);

		initializeOperand(cf, operand, interaction, interactionBody, fragment);
		initializeInteraction(interactionBody, interaction->getLifeline()[0]);

		caseConstraint->addConstrainedElement(operand);
		operand->setGuard(caseConstraint);

		buildStatement(owningClass, function, interactionBody, ifStatement->getThen());
		(void )appendLocationCommentOnce(operand, m_context->getFullLoc(ifStatement->getBeginLoc()), "");
	}

	if (ifStatement->getElse())
	{
		if (clang::isa<clang::IfStmt>(ifStatement->getElse()))
			//
			// If this is an else-if-statement, make it a continuation of the if-statement at the same level.
			//
			buildIfStmt(owningClass, function, fragment, clang::dyn_cast<clang::IfStmt>(ifStatement->getElse()));
		else
		{
			std::shared_ptr<UML::Interactions::InteractionConstraint>
			  caseConstraint(new UML::Interactions::InteractionConstraint);
			std::shared_ptr<StringValueSpecification>
			  caseValue(new StringValueSpecification(ifStatement->getThen() ?
			    "else" :							// If there's an if-statement call this
			    std::string("!(") + condition.str() + std::string(")")));	// block "else", otherwise call it the
											// negation of the expression.

			caseConstraint->setSpecification(caseValue);

			std::shared_ptr<UML::Interactions::InteractionOperand>	operand(new UML::Interactions::InteractionOperand);
			std::shared_ptr<InteractionImpl>			interactionBody(new InteractionImpl);

			initializeOperand(cf, operand, interaction, interactionBody, fragment);
			initializeInteraction(interactionBody, interaction->getLifeline()[0]);

			caseConstraint->addConstrainedElement(operand);
			operand->setGuard(caseConstraint);

			buildStatement(owningClass, function, interactionBody, ifStatement->getElse());
			(void )appendLocationCommentOnce(operand, m_context->getFullLoc(ifStatement->getElse()->getBeginLoc()),
			  "");
		}
	}
}

void TreeParserVisitor::buildSwitchStmt(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::SwitchStmt * switchStatement)
{
	std::shared_ptr<InteractionImpl>			interaction(new InteractionImpl);
	std::shared_ptr<UML::Interactions::CombinedFragment>	cf(new UML::Interactions::CombinedFragment);

	cf->setInteractionOperator(UML::Interactions::ALT);

	appendFragment(fragment, interaction, cf);
	buildExpression(owningClass, function, interaction, switchStatement->getCond());

	for (const clang::SwitchCase * switchCaseStatement = switchStatement->getSwitchCaseList();
	  switchCaseStatement != nullptr;
	  switchCaseStatement = switchCaseStatement->getNextSwitchCase())
	{
		std::shared_ptr<UML::Interactions::InteractionOperand>	operand(new UML::Interactions::InteractionOperand);
		std::shared_ptr<InteractionImpl>			interactionBody(new InteractionImpl);

		initializeOperand(cf, operand, interaction, interactionBody, fragment);
		initializeInteraction(interactionBody, interaction->getLifeline()[0]);

		std::shared_ptr<UML::Interactions::InteractionConstraint>
								caseConstraint(new UML::Interactions::InteractionConstraint);

		caseConstraint->addConstrainedElement(operand);
		operand->setGuard(caseConstraint);

		if (clang::isa<clang::CaseStmt>(switchCaseStatement))
		{
			const clang::CaseStmt *	caseStmt(clang::dyn_cast<clang::CaseStmt>(switchCaseStatement));
			std::stringstream	condition;

			//
			// We don't need the non-string version of this function here because it can't be a function call.
			//
			(void )buildExpression(owningClass, condition, caseStmt->getLHS()); // We don't need the RHS for C++, right?

			std::shared_ptr<StringValueSpecification>	caseValue(new StringValueSpecification(condition.str()));

			caseConstraint->setSpecification(caseValue);
		}
		else if (clang::isa<clang::DefaultStmt>(switchCaseStatement))
		{
			std::shared_ptr<StringValueSpecification>	caseValue(new StringValueSpecification("default"));

			caseConstraint->setSpecification(caseValue);
		}

		buildSwitchCase(owningClass, function, interactionBody, switchCaseStatement);
		(void )appendLocationCommentOnce(operand, m_context->getFullLoc(switchCaseStatement->getBeginLoc()), "");
	}
}

void TreeParserVisitor::buildWhileStmt(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::WhileStmt * whileStatement)
{
	if (!whileStatement->getBody())
		return;

	std::stringstream					condition;
	std::shared_ptr<InteractionImpl>			interaction(new InteractionImpl);
	std::shared_ptr<UML::Interactions::CombinedFragment>	cf(new UML::Interactions::CombinedFragment);

	cf->setInteractionOperator(UML::Interactions::LOOP);

	appendFragment(fragment, interaction, cf);
	//
	// We need both of these calls here, one to add any function calls to the interaction sequence,
	// and one to put the text of the expression in the ALT block in the diagram.
	//
	buildExpression(owningClass, function, interaction, whileStatement->getCond());
	(void )buildExpression(owningClass, condition, whileStatement->getCond());


	std::shared_ptr<UML::Interactions::InteractionConstraint>
							caseConstraint(new UML::Interactions::InteractionConstraint);
	std::shared_ptr<StringValueSpecification>	caseValue(new StringValueSpecification(condition.str()));

	caseConstraint->setSpecification(caseValue);

	std::shared_ptr<UML::Interactions::InteractionOperand>	operand(new UML::Interactions::InteractionOperand);
	std::shared_ptr<InteractionImpl>			interactionBody(new InteractionImpl);

	initializeOperand(cf, operand, interaction, interactionBody, fragment);
	initializeInteraction(interactionBody, interaction->getLifeline()[0]);

	caseConstraint->addConstrainedElement(operand);
	operand->setGuard(caseConstraint);

	buildStatement(owningClass, function, interactionBody, whileStatement->getBody());
	(void )appendLocationCommentOnce(operand, m_context->getFullLoc(whileStatement->getBeginLoc()), "");
}

void TreeParserVisitor::buildDoStmt(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::DoStmt * doStatement)
{
	if (!doStatement->getBody())
		return;

	std::stringstream					condition;
	std::shared_ptr<InteractionImpl>			interaction(new InteractionImpl);
	std::shared_ptr<UML::Interactions::CombinedFragment>	cf(new UML::Interactions::CombinedFragment);

	cf->setInteractionOperator(UML::Interactions::LOOP);

	appendFragment(fragment, interaction, cf);
	//
	// We need both of these calls here, one to add any function calls to the interaction sequence,
	// and one to put the text of the expression in the ALT block in the diagram.
	//
	buildExpression(owningClass, function, interaction, doStatement->getCond());
	(void )buildExpression(owningClass, condition, doStatement->getCond());


	std::shared_ptr<UML::Interactions::InteractionConstraint>
							caseConstraint(new UML::Interactions::InteractionConstraint);
	std::shared_ptr<StringValueSpecification>	caseValue(new StringValueSpecification(condition.str()));

	caseConstraint->setSpecification(caseValue);

	std::shared_ptr<UML::Interactions::InteractionOperand>	operand(new UML::Interactions::InteractionOperand);
	std::shared_ptr<InteractionImpl>			interactionBody(new InteractionImpl);

	initializeOperand(cf, operand, interaction, interactionBody, fragment);
	initializeInteraction(interactionBody, interaction->getLifeline()[0]);

	caseConstraint->addConstrainedElement(operand);
	operand->setGuard(caseConstraint);

	buildStatement(owningClass, function, interactionBody, doStatement->getBody());
	(void )appendLocationCommentOnce(operand, m_context->getFullLoc(doStatement->getBeginLoc()), "");
}

void TreeParserVisitor::buildForStmt(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::ForStmt * forStatement)
{
	buildStatement(owningClass, function, fragment, forStatement->getInit());

	std::stringstream					condition;
	std::shared_ptr<InteractionImpl>			interaction(new InteractionImpl);
	std::shared_ptr<UML::Interactions::CombinedFragment>	cf(new UML::Interactions::CombinedFragment);

	cf->setInteractionOperator(UML::Interactions::LOOP);

	appendFragment(fragment, interaction, cf);
	//
	// We need both of these calls here, one to add any function calls to the interaction sequence,
	// and one to put the text of the expression in the ALT block in the diagram.
	//
	buildExpression(owningClass, function, interaction, forStatement->getCond());
	(void )buildExpression(owningClass, condition, forStatement->getCond());


	std::shared_ptr<UML::Interactions::InteractionConstraint>
							caseConstraint(new UML::Interactions::InteractionConstraint);
	std::shared_ptr<StringValueSpecification>	caseValue(new StringValueSpecification(condition.str()));

	caseConstraint->setSpecification(caseValue);

	std::shared_ptr<UML::Interactions::InteractionOperand>	operand(new UML::Interactions::InteractionOperand);
	std::shared_ptr<InteractionImpl>			interactionBody(new InteractionImpl);

	initializeOperand(cf, operand, interaction, interactionBody, fragment);
	initializeInteraction(interactionBody, interaction->getLifeline()[0]);

	caseConstraint->addConstrainedElement(operand);
	operand->setGuard(caseConstraint);

	buildStatement(owningClass, function, interactionBody, forStatement->getBody());
	buildExpression(owningClass, function, interactionBody, forStatement->getInc());
	(void )appendLocationCommentOnce(operand, m_context->getFullLoc(forStatement->getBeginLoc()), "");
}

void TreeParserVisitor::buildCXXForRangeStmt(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::CXXForRangeStmt * cxxForRangeStatement)
{
	std::stringstream					condition;
	std::shared_ptr<InteractionImpl>			interaction(new InteractionImpl);
	std::shared_ptr<UML::Interactions::CombinedFragment>	cf(new UML::Interactions::CombinedFragment);

	cf->setInteractionOperator(UML::Interactions::LOOP);

	appendFragment(fragment, interaction, cf);
	//
	// We need both of these calls here, one to add any function calls to the interaction sequence,
	// and one to put the text of the expression in the ALT block in the diagram.
	//
	buildExpression(owningClass, function, interaction, cxxForRangeStatement->getRangeInit());
	(void )buildExpression(owningClass, condition, cxxForRangeStatement->getRangeInit());


	std::shared_ptr<UML::Interactions::InteractionConstraint>
							caseConstraint(new UML::Interactions::InteractionConstraint);
	std::shared_ptr<StringValueSpecification>	caseValue(new StringValueSpecification(condition.str()));

	caseConstraint->setSpecification(caseValue);

	std::shared_ptr<UML::Interactions::InteractionOperand>	operand(new UML::Interactions::InteractionOperand);
	std::shared_ptr<InteractionImpl>			interactionBody(new InteractionImpl);

	initializeOperand(cf, operand, interaction, interactionBody, fragment);
	initializeInteraction(interactionBody, interaction->getLifeline()[0]);

	caseConstraint->addConstrainedElement(operand);
	operand->setGuard(caseConstraint);

	buildStatement(owningClass, function, interactionBody, cxxForRangeStatement->getBody());
	(void )appendLocationCommentOnce(operand, m_context->getFullLoc(cxxForRangeStatement->getBeginLoc()), "");
}

void TreeParserVisitor::buildGotoStmt(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::GotoStmt * gotoStatement)
{
	addGotoComment(fragment, gotoStatement->getLabel()->getNameAsString().c_str());
}

void TreeParserVisitor::buildIndirectGotoStmt(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::IndirectGotoStmt * indirectGotoStatement)
{
	std::stringstream					condition;

	buildExpression(owningClass, function, fragment, indirectGotoStatement->getTarget());
	(void )buildExpression(owningClass, condition, indirectGotoStatement->getTarget());
	addGotoComment(fragment, condition.str().c_str());
}

void TreeParserVisitor::buildContinueStmt(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::ContinueStmt * continueStatement)
{
	// No-op
}

void TreeParserVisitor::buildBreakStmt(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::BreakStmt * breakStatement)
{
	// No-op
}

void TreeParserVisitor::buildReturnStmt(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::ReturnStmt * returnStatement)
{
	buildExpression(owningClass, function, fragment, returnStatement->getRetValue());

	std::shared_ptr<DummyEndpointTuple>		classTuple(findDummyClass(nullptr, "<return placeholder>"));
	std::shared_ptr<UML::Interactions::Lifeline>	otherLifeline(std::get<1>(*classTuple)->getLifeline()[0]);
	std::shared_ptr<OperationImpl>			returnStmt(std::make_shared<OperationImpl>());

	returnStmt->setName("<return>");
	returnStmt->setClassKW(std::get<1>(*classTuple));
	std::get<1>(*classTuple)->addOwnedOperation(returnStmt);
	appendFunctionCall(fragment, returnStmt, otherLifeline, m_context->getFullLoc(returnStatement->getBeginLoc()),
	  UML::Interactions::REPLY);
}

std::shared_ptr<InteractionImpl> TreeParserVisitor::buildBlockStatement
  (UML::Interactions::InteractionOperatorKind interactionOperator,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const std::string & constraintString)
{
	std::shared_ptr<InteractionImpl>			interaction(new InteractionImpl);
	std::shared_ptr<UML::Interactions::CombinedFragment>	cf(new UML::Interactions::CombinedFragment);

	cf->setInteractionOperator(interactionOperator);

	appendFragment(fragment, interaction, cf);

	std::shared_ptr<UML::Interactions::InteractionConstraint>
							caseConstraint(new UML::Interactions::InteractionConstraint);
	std::shared_ptr<StringValueSpecification>	caseValue(new StringValueSpecification(constraintString));

	caseConstraint->setSpecification(caseValue);

	std::shared_ptr<UML::Interactions::InteractionOperand>	operand(new UML::Interactions::InteractionOperand);
	std::shared_ptr<InteractionImpl>			interactionBody(new InteractionImpl);

	initializeOperand(cf, operand, interaction, interactionBody, fragment);
	initializeInteraction(interactionBody, fragment->getLifeline()[0]);

	caseConstraint->addConstrainedElement(operand);
	operand->setGuard(caseConstraint);

	return interactionBody;
}

void TreeParserVisitor::buildCapturedStmt(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::CapturedStmt * capturedStatement)
{
	buildStatement(owningClass,
	  function,
	  buildBlockStatement(UML::Interactions::SEQ, fragment, "capture"),
	  capturedStatement->getCapturedStmt());
}

void TreeParserVisitor::buildCXXCatchStmt(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::CXXCatchStmt * cxxCatchStatement)
{
	buildStatement(owningClass,
	  function,
	  buildBlockStatement(UML::Interactions::ALT, fragment, "catch"),
	  cxxCatchStatement->getHandlerBlock());
}

void TreeParserVisitor::buildCXXTryStmt(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::CXXTryStmt * cxxTryStatement)
{
	buildStatement(owningClass,
	  function,
	  buildBlockStatement(UML::Interactions::SEQ, fragment, "try"),
	  cxxTryStatement->getTryBlock());
}

void TreeParserVisitor::buildCoroutineBodyStmt(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::CoroutineBodyStmt * coroutineBodyStatement)
{
	buildStatement(owningClass, function, fragment, coroutineBodyStatement->getPromiseDeclStmt());
	buildStatement(owningClass, function, fragment, coroutineBodyStatement->getInitSuspendStmt());
	buildStatement(owningClass, function, fragment, coroutineBodyStatement->getFinalSuspendStmt());
	buildStatement(owningClass, function, fragment, coroutineBodyStatement->getExceptionHandler());
	buildStatement(owningClass, function, fragment, coroutineBodyStatement->getFallthroughHandler());
	buildExpression(owningClass, function, fragment, coroutineBodyStatement->getAllocate());
	buildExpression(owningClass, function, fragment, coroutineBodyStatement->getDeallocate());
	buildStatement(owningClass, function, fragment, coroutineBodyStatement->getResultDecl());
	buildExpression(owningClass, function, fragment, coroutineBodyStatement->getReturnValueInit());
	buildExpression(owningClass, function, fragment, coroutineBodyStatement->getReturnValue());
	buildStatement(owningClass, function, fragment, coroutineBodyStatement->getReturnStmt());
	buildStatement(owningClass, function, fragment, coroutineBodyStatement->getReturnStmtOnAllocFailure());

	std::stringstream	declString;

	//
	// Build the operand guard from the coroutine declaration.
	//
	declString << "coroutine ";
	(void )buildExpression(owningClass, declString, coroutineBodyStatement->getAllocate());
	declString << " -> ";
	(void )buildExpression(owningClass, declString, coroutineBodyStatement->getReturnValueInit());

	std::shared_ptr<InteractionImpl> interactionBody(buildBlockStatement(UML::Interactions::PAR, fragment, declString.str()));

	for (const clang::Stmt * statement : coroutineBodyStatement->children())
		buildStatement(owningClass, function, interactionBody, statement);
}

void TreeParserVisitor::buildCoreturnStmt(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::CoreturnStmt * coreturnStatement)
{
	buildExpression(owningClass, function, fragment, coreturnStatement->getOperand());
	buildExpression(owningClass, function, fragment, coreturnStatement->getPromiseCall());

	std::stringstream	declString;

	//
	// Build the operand guard from the coreturn declaration.
	//
	declString << "coreturn ";
	(void )buildExpression(owningClass, declString, coreturnStatement->getOperand());
	declString << " -> ";
	(void )buildExpression(owningClass, declString, coreturnStatement->getPromiseCall());

	std::shared_ptr<InteractionImpl> interactionBody(buildBlockStatement(UML::Interactions::PAR, fragment, declString.str()));

	for (const clang::Stmt * statement : coreturnStatement->children())
		buildStatement(owningClass, function, interactionBody, statement);
}

const std::string & TreeParserVisitor::getBinaryOperatorString(clang::BinaryOperatorKind op) const
{
	switch(op)
	{
	case clang::BO_PtrMemD:
	{
		static const std::string	str(".*");
		return str;
	}
	case clang::BO_PtrMemI:
	{
		static const std::string	str("->*");
		return str;
	}
	case clang::BO_Mul:
	{
		static const std::string	str("*");
		return str;
	}
	case clang::BO_Div:
	{
		static const std::string	str("/");
		return str;
	}
	case clang::BO_Rem:
	{
		static const std::string	str("%");
		return str;
	}
	case clang::BO_Add:
	{
		static const std::string	str("+");
		return str;
	}
	case clang::BO_Sub:
	{
		static const std::string	str("-");
		return str;
	}
	case clang::BO_Shl:
	{
		static const std::string	str("<<");
		return str;
	}
	case clang::BO_Shr:
	{
		static const std::string	str(">>");
		return str;
	}
	case clang::BO_Cmp:
	{
		static const std::string	str("<=>");
		return str;
	}
	case clang::BO_LT:
	{
		static const std::string	str("<");
		return str;
	}
	case clang::BO_GT:
	{
		static const std::string	str(">");
		return str;
	}
	case clang::BO_LE:
	{
		static const std::string	str("<=");
		return str;
	}
	case clang::BO_GE:
	{
		static const std::string	str(">=");
		return str;
	}
	case clang::BO_EQ:
	{
		static const std::string	str("==");
		return str;
	}
	case clang::BO_NE:
	{
		static const std::string	str("!=");
		return str;
	}
	case clang::BO_And:
	{
		static const std::string	str("&");
		return str;
	}
	case clang::BO_Xor:
	{
		static const std::string	str("^");
		return str;
	}
	case clang::BO_Or:
	{
		static const std::string	str("|");
		return str;
	}
	case clang::BO_LAnd:
	{
		static const std::string	str("&&");
		return str;
	}
	case clang::BO_LOr:
	{
		static const std::string	str("||");
		return str;
	}
	case clang::BO_Assign:
	{
		static const std::string	str("=");
		return str;
	}
	case clang::BO_MulAssign:
	{
		static const std::string	str("*=");
		return str;
	}
	case clang::BO_DivAssign:
	{
		static const std::string	str("/=");
		return str;
	}
	case clang::BO_RemAssign:
	{
		static const std::string	str("%=");
		return str;
	}
	case clang::BO_AddAssign:
	{
		static const std::string	str("+=");
		return str;
	}
	case clang::BO_SubAssign:
	{
		static const std::string	str("-=");
		return str;
	}
	case clang::BO_ShlAssign:
	{
		static const std::string	str("<<=");
		return str;
	}
	case clang::BO_ShrAssign:
	{
		static const std::string	str(">>=");
		return str;
	}
	case clang::BO_AndAssign:
	{
		static const std::string	str("&=");
		return str;
	}
	case clang::BO_XorAssign:
	{
		static const std::string	str("^=");
		return str;
	}
	case clang::BO_OrAssign:
	{
		static const std::string	str("|=");
		return str;
	}
	case clang::BO_Comma:
	{
		static const std::string	str(",");
		return str;
	}
	default:
	{
		static const std::string	str("?");
		return str;
	}
	}
}

const std::string & TreeParserVisitor::getUnaryOperatorString(clang::UnaryOperatorKind op) const
{
	switch(op)
	{
	case clang::UO_PostInc:
	{
		static const std::string	str("++");
		return str;
	}
	case clang::UO_PostDec:
	{
		static const std::string	str("--");
		return str;
	}
	case clang::UO_PreInc:
	{
		static const std::string	str("++");
		return str;
	}
	case clang::UO_PreDec:
	{
		static const std::string	str("--");
		return str;
	}
	case clang::UO_AddrOf:
	{
		static const std::string	str("&");
		return str;
	}
	case clang::UO_Deref:
	{
		static const std::string	str("*");
		return str;
	}
	case clang::UO_Plus:
	{
		static const std::string	str("+");
		return str;
	}
	case clang::UO_Minus:
	{
		static const std::string	str("-");
		return str;
	}
	case clang::UO_Not:
	{
		static const std::string	str("~");
		return str;
	}
	case clang::UO_LNot:
	{
		static const std::string	str("!");
		return str;
	}
	case clang::UO_Real:
	{
		static const std::string	str("__real");
		return str;
	}
	case clang::UO_Imag:
	{
		static const std::string	str("__imag");
		return str;
	}
	case clang::UO_Extension:
	{
		static const std::string	str("__extension__");
		return str;
	}
	case clang::UO_Coawait:
	{
		static const std::string	str("co_await");
		return str;
	}
	default:
	{
		static const std::string	str("?");
		return str;
	}
	}
}

const std::string & TreeParserVisitor::getOverloadedOperatorString(clang::OverloadedOperatorKind op) const
{
	switch(op)
	{
	case clang::OO_New:
	{
		static const std::string	str("new");
		return str;
	}
	case clang::OO_Delete:
	{
		static const std::string	str("delete");
		return str;
	}
	case clang::OO_Array_New:
	{
		static const std::string	str("new[]");
		return str;
	}
	case clang::OO_Array_Delete:
	{
		static const std::string	str("delete[]");
		return str;
	}
	case clang::OO_Plus:
	{
		static const std::string	str("+");
		return str;
	}
	case clang::OO_Minus:
	{
		static const std::string	str("-");
		return str;
	}
	case clang::OO_Star:
	{
		static const std::string	str("*");
		return str;
	}
	case clang::OO_Slash:
	{
		static const std::string	str("/");
		return str;
	}
	case clang::OO_Percent:
	{
		static const std::string	str("%");
		return str;
	}
	case clang::OO_Caret:
	{
		static const std::string	str("^");
		return str;
	}
	case clang::OO_Amp:
	{
		static const std::string	str("&");
		return str;
	}
	case clang::OO_Pipe:
	{
		static const std::string	str("|");
		return str;
	}
	case clang::OO_Tilde:
	{
		static const std::string	str("~");
		return str;
	}
	case clang::OO_Exclaim:
	{
		static const std::string	str("!");
		return str;
	}
	case clang::OO_Equal:
	{
		static const std::string	str("=");
		return str;
	}
	case clang::OO_Less:
	{
		static const std::string	str("<");
		return str;
	}
	case clang::OO_Greater:
	{
		static const std::string	str(">");
		return str;
	}
	case clang::OO_PlusEqual:
	{
		static const std::string	str("+=");
		return str;
	}
	case clang::OO_MinusEqual:
	{
		static const std::string	str("-=");
		return str;
	}
	case clang::OO_StarEqual:
	{
		static const std::string	str("*=");
		return str;
	}
	case clang::OO_SlashEqual:
	{
		static const std::string	str("/=");
		return str;
	}
	case clang::OO_PercentEqual:
	{
		static const std::string	str("%=");
		return str;
	}
	case clang::OO_CaretEqual:
	{
		static const std::string	str("^=");
		return str;
	}
	case clang::OO_AmpEqual:
	{
		static const std::string	str("&=");
		return str;
	}
	case clang::OO_PipeEqual:
	{
		static const std::string	str("|=");
		return str;
	}
	case clang::OO_LessLess:
	{
		static const std::string	str("<<");
		return str;
	}
	case clang::OO_GreaterGreater:
	{
		static const std::string	str(">>");
		return str;
	}
	case clang::OO_LessLessEqual:
	{
		static const std::string	str("<<=");
		return str;
	}
	case clang::OO_GreaterGreaterEqual:
	{
		static const std::string	str(">>=");
		return str;
	}
	case clang::OO_EqualEqual:
	{
		static const std::string	str("==");
		return str;
	}
	case clang::OO_ExclaimEqual:
	{
		static const std::string	str("!=");
		return str;
	}
	case clang::OO_LessEqual:
	{
		static const std::string	str("<=");
		return str;
	}
	case clang::OO_GreaterEqual:
	{
		static const std::string	str(">=");
		return str;
	}
	case clang::OO_Spaceship:
	{
		static const std::string	str("<=>");
		return str;
	}
	case clang::OO_AmpAmp:
	{
		static const std::string	str("&&");
		return str;
	}
	case clang::OO_PipePipe:
	{
		static const std::string	str("||");
		return str;
	}
	case clang::OO_PlusPlus:
	{
		static const std::string	str("++");
		return str;
	}
	case clang::OO_MinusMinus:
	{
		static const std::string	str("--");
		return str;
	}
	case clang::OO_Comma:
	{
		static const std::string	str(",");
		return str;
	}
	case clang::OO_ArrowStar:
	{
		static const std::string	str("->*");
		return str;
	}
	case clang::OO_Arrow:
	{
		static const std::string	str("->");
		return str;
	}
	case clang::OO_Call:
	{
		static const std::string	str("()");
		return str;
	}
	case clang::OO_Subscript:
	{
		static const std::string	str("[]");
		return str;
	}
	case clang::OO_Conditional:
	{
		static const std::string	str("?");
		return str;
	}
	case clang::OO_Coawait:
	{
		static const std::string	str("co_await");
		return str;
	}
	default:
	{
		static const std::string	str("?");
		return str;
	}
	}
}

std::string TreeParserVisitor::getConstructorName(const clang::FunctionDecl * constructor) const
{
	std::string	functionName;

	switch(constructor->getTemplatedKind())
	{
	case clang::FunctionDecl::TK_NonTemplate:
		functionName	= constructor->getNameAsString();
		break;
	case clang::FunctionDecl::TK_FunctionTemplate:
		LOG4CXX_ERROR(logger, __FUNCTION__ << ":  2 ");
		functionName	= constructor->getDescribedFunctionTemplate()->getNameAsString();
		break;
	case clang::FunctionDecl::TK_MemberSpecialization:
		functionName	= constructor->getInstantiatedFromMemberFunction()->getNameInfo().getName().getAsString();
		break;
	case clang::FunctionDecl::TK_FunctionTemplateSpecialization:
		functionName	= constructor->getPrimaryTemplate()->getNameAsString();
		// constructor->getTemplateSpecializationArgs()
		break;
	case clang::FunctionDecl::TK_DependentFunctionTemplateSpecialization:
		for (const clang::FunctionTemplateDecl * decl : constructor->getDependentSpecializationInfo()->getCandidates())
		{
			functionName	= decl->getNameAsString();
			break;
		}
		break;
	case clang::FunctionDecl::TK_DependentNonTemplate:
		functionName	= constructor->getNameAsString();
		break;
	}

	size_t		templateStart(functionName.find('<'));

	//
	// [Some?] templated methods ALWAYS have their template parameters appended to the name string.  Remove that.
	//
	if (templateStart != std::string::npos)
		functionName	= functionName.substr(0, templateStart);

	return functionName.empty() ? "<anonymous function>" : functionName;
}

void TreeParserVisitor::buildCXXRewrittenBinaryOperator(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::CXXRewrittenBinaryOperator * cxxRewrittenBinaryOperator)
{
	buildExpression(owningClass, function, fragment, cxxRewrittenBinaryOperator->getLHS());
	buildExpression(owningClass, function, fragment, cxxRewrittenBinaryOperator->getRHS());
}

std::stringstream & TreeParserVisitor::buildCXXRewrittenBinaryOperator
  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::CXXRewrittenBinaryOperator * cxxRewrittenBinaryOperator)
{
	buildExpression(owningClass, sstream, cxxRewrittenBinaryOperator->getLHS());
	sstream << " " << getBinaryOperatorString(cxxRewrittenBinaryOperator->getOperator()) << " ";
	buildExpression(owningClass, sstream, cxxRewrittenBinaryOperator->getRHS());

	return sstream;
}

void TreeParserVisitor::buildCXXBoolLiteralExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::CXXBoolLiteralExpr * cxxBoolLiteralExpr)
{
	// No-op
}

std::stringstream & TreeParserVisitor::buildCXXBoolLiteralExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::CXXBoolLiteralExpr * cxxBoolLiteralExpr)
{
	sstream << (cxxBoolLiteralExpr->getValue() ? "true" : "false");
	return sstream;
}

void TreeParserVisitor::buildCXXNullPtrLiteralExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::CXXNullPtrLiteralExpr * cxxNullPtrLiteralExpr)
{
	// No-op
}

std::stringstream & TreeParserVisitor::buildCXXNullPtrLiteralExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::CXXNullPtrLiteralExpr * cxxNullPtrLiteralExpr)
{
	sstream << "nullptr";
	return sstream;
}

void TreeParserVisitor::buildCXXStdInitializerListExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::CXXStdInitializerListExpr * cxxStdInitializerListExpr)
{
	buildExpression(owningClass, function, fragment, cxxStdInitializerListExpr->getSubExpr());
}

std::stringstream & TreeParserVisitor::buildCXXStdInitializerListExpr
  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::CXXStdInitializerListExpr * cxxStdInitializerListExpr)
{
	sstream << "{ ";
	buildExpression(owningClass, sstream, cxxStdInitializerListExpr->getSubExpr());
	sstream << " }";

	return sstream;
}

void TreeParserVisitor::buildCXXTypeidExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::CXXTypeidExpr * cxxTypeidExpr)
{
	if (!cxxTypeidExpr->isTypeOperand())
		buildExpression(owningClass, function, fragment, cxxTypeidExpr->getExprOperand());
}

std::stringstream & TreeParserVisitor::buildCXXTypeidExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::CXXTypeidExpr * cxxTypeidExpr)
{
	sstream << "typeid(";

	if (!cxxTypeidExpr->isTypeOperand())
		buildExpression(owningClass, sstream, cxxTypeidExpr->getExprOperand());
	else
	{
		auto [operandType, operandTypeName, operandCardinality]	=
		  buildType(cxxTypeidExpr->getTypeOperand(*m_context), owningClass);

		sstream << operandTypeName;
	}

	sstream << ")";

	return sstream;
}

void TreeParserVisitor::buildCXXThisExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::CXXThisExpr * cxxThisExpr)
{
	// No-op, this [pun intended] is essentially a literal value.
}

std::stringstream & TreeParserVisitor::buildCXXThisExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::CXXThisExpr * cxxThisExpr)
{
	sstream << "this";
	return sstream;
}

void TreeParserVisitor::buildCXXThrowExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::CXXThrowExpr * cxxThrowExpr)
{
	buildExpression(owningClass, function, fragment, cxxThrowExpr->getSubExpr());
}

std::stringstream & TreeParserVisitor::buildCXXThrowExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::CXXThrowExpr * cxxThrowExpr)
{
	sstream << "throw ";
	buildExpression(owningClass, sstream, cxxThrowExpr->getSubExpr());

	return sstream;
}

void TreeParserVisitor::buildCXXDefaultArgExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::CXXDefaultArgExpr * cxxDefaultArgExpr)
{
	buildExpression(owningClass, function, fragment, cxxDefaultArgExpr->getExpr());
}

std::stringstream & TreeParserVisitor::buildCXXDefaultArgExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::CXXDefaultArgExpr * cxxDefaultArgExpr)
{
	buildExpression(owningClass, sstream, cxxDefaultArgExpr->getExpr());
	return sstream;
}

void TreeParserVisitor::buildCXXDefaultInitExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::CXXDefaultInitExpr * cxxDefaultInitExpr)
{
	buildExpression(owningClass, function, fragment, cxxDefaultInitExpr->getExpr());
}

std::stringstream & TreeParserVisitor::buildCXXDefaultInitExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::CXXDefaultInitExpr * cxxDefaultInitExpr)
{
	buildExpression(owningClass, sstream, cxxDefaultInitExpr->getExpr());
	return sstream;
}

void TreeParserVisitor::buildCXXBindTemporaryExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::CXXBindTemporaryExpr * cxxBindTemporaryExpr)
{
	buildExpression(owningClass, function, fragment, cxxBindTemporaryExpr->getSubExpr());
}

std::stringstream & TreeParserVisitor::buildCXXBindTemporaryExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::CXXBindTemporaryExpr * cxxBindTemporaryExpr)
{
	buildExpression(owningClass, sstream, cxxBindTemporaryExpr->getSubExpr());
	return sstream;
}

void TreeParserVisitor::buildCXXConstructExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::CXXConstructExpr * cxxConstructExpr)
{
	for (const clang::Expr * arg : cxxConstructExpr->arguments())
		buildExpression(owningClass, function, fragment, arg);

	clang::CXXConstructorDecl *	constructor(cxxConstructExpr->getConstructor());
	clang::CXXRecordDecl *		calledClass(constructor ? constructor->getParent() : nullptr);

	if (calledClass)
	{
		std::shared_ptr<DummyEndpointTuple>		classTuple(findDummyClass(calledClass,
								  getPseudoQualifiedName(calledClass)));
		std::shared_ptr<UML::Interactions::Lifeline>	otherLifeline(std::get<1>(*classTuple)->getLifeline()[0]);
		std::shared_ptr<OperationImpl>			op(buildOperation(getConstructorName(constructor),
								  std::shared_ptr<UML::CommonStructure::Type>(),
								  std::get<1>(*classTuple),
								  constructor));

		appendFunctionCall(fragment, op, otherLifeline, m_context->getFullLoc(cxxConstructExpr->getBeginLoc()),
		  UML::Interactions::CREATEMESSAGE);
	}
}

std::stringstream & TreeParserVisitor::buildCXXConstructExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::CXXConstructExpr * cxxConstructExpr)
{
	clang::CXXConstructorDecl *	constructor(cxxConstructExpr->getConstructor());
	clang::CXXRecordDecl *		calledClass(constructor ? constructor->getParent() : nullptr);

	sstream << getConstructorName(constructor) << "(";

	for (const clang::Expr * arg : cxxConstructExpr->arguments())
		buildExpression(owningClass, sstream, arg);

	sstream << ")";

	return sstream;
}

void TreeParserVisitor::buildCXXInheritedCtorInitExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::CXXInheritedCtorInitExpr * cxxInheritedCtorInitExpr)
{
	// No-op
}

std::stringstream & TreeParserVisitor::buildCXXInheritedCtorInitExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::CXXInheritedCtorInitExpr * cxxInheritedCtorInitExpr)
{
	// No-op

	return sstream;
}

void TreeParserVisitor::buildLambdaExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::LambdaExpr * lambdaExpr)
{
	buildStatement(owningClass,
	  function,
	  buildBlockStatement(UML::Interactions::ALT, fragment, "capture"),
	  lambdaExpr->getBody());
}

std::stringstream & TreeParserVisitor::buildLambdaExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::LambdaExpr * lambdaExpr)
{
	return sstream;
}

void TreeParserVisitor::buildCXXScalarValueInitExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::CXXScalarValueInitExpr * cxxScalarValueInitExpr)
{
	for (const clang::Stmt * stmt : cxxScalarValueInitExpr->children())
		buildStatement(owningClass, function, fragment, stmt);
}
 
std::stringstream & TreeParserVisitor::buildCXXScalarValueInitExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::CXXScalarValueInitExpr * cxxScalarValueInitExpr)
{
	return sstream;
}
 
void TreeParserVisitor::buildCXXNewExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::CXXNewExpr * cxxNewExpr)
{
	buildExpression(owningClass, function, fragment, cxxNewExpr->getInitializer());

	if (cxxNewExpr->getConstructExpr())
		buildExpression(owningClass, function, fragment, cxxNewExpr->getConstructExpr());
}

std::stringstream & TreeParserVisitor::buildCXXNewExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::CXXNewExpr * cxxNewExpr)
{
	return sstream;
}

void TreeParserVisitor::buildCXXDeleteExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::CXXDeleteExpr * cxxDeleteExpr)
{
	if (!cxxDeleteExpr->getDestroyedType().getTypePtrOrNull())
	{
		LOG4CXX_WARN(logger, __FUNCTION__ << ":  Delete of type identified by template parameter.  "
		  "Future work to find the type for this particular method instantiation.");
		return;
	}
	else if (!cxxDeleteExpr->getDestroyedType()->isClassType() &&
	  !cxxDeleteExpr->getDestroyedType()->isRecordType() &&
	  !cxxDeleteExpr->getDestroyedType()->isUnionType() &&
	  !cxxDeleteExpr->getDestroyedType()->isStructureType())
	{
		LOG4CXX_WARN(logger, __FUNCTION__ <<
		  ":  Delete of templated type.  Future work to find the type for this particular template instantiation.");
		return;
	}

	//
	// fragment-(D)->existingOrder-(B)->messageOccurrenceSpecification/after-(C)->existingOrder/toAfter
	//         -(E)->newOrder-(F)->messageOccurrenceSpecification/before-(H)->message-(I)
	//                                                                  -(G)->newOrder/toBefore
	//                       -(K)->existingFinish/after-(L)->newOrder/toAfter
	//
	std::shared_ptr<UML::Interactions::BehaviorExecutionSpecification>
	  existingBeSpec(getBehaviorSpecification(fragment));
	std::shared_ptr<UML::Interactions::ExecutionOccurrenceSpecification>
	  existingFinish
	    (std::dynamic_pointer_cast<UML::Interactions::ExecutionOccurrenceSpecification>(existingBeSpec->getFinish()));
	std::shared_ptr<UML::Interactions::GeneralOrdering>
	  existingOrder(existingFinish->getToAfter()[0]);
	std::shared_ptr<UML::Interactions::DestructionOccurrenceSpecification>
	  messageOccurrenceSpecification(new UML::Interactions::DestructionOccurrenceSpecification);
	std::shared_ptr<UML::Interactions::GeneralOrdering>
	  newOrder(new UML::Interactions::GeneralOrdering);
	std::shared_ptr<MessageImpl>
	  message(new MessageImpl);

	message->setMessageSort(UML::Interactions::DELETEMESSAGE);
	message->setMessageKind(UML::Interactions::COMPLETE);

	fragment->addGeneralOrdering(newOrder);				// (E)  (D) is already set on entering this function.
	newOrder->setBefore(messageOccurrenceSpecification);		// (F)
	newOrder->setAfter(existingFinish);				// (K)
	messageOccurrenceSpecification->addToBefore(newOrder);		// (G)
	existingFinish->removeToAfter(existingOrder);			// (L) Breaks the old connection before making the new one.
	existingFinish->addToAfter(newOrder);				// (L)
	existingOrder->setAfter(messageOccurrenceSpecification);	// (B)
	messageOccurrenceSpecification->addToAfter(existingOrder);	// (C)
	messageOccurrenceSpecification->setMessage(message);		// (H)
	message->setSendEvent(messageOccurrenceSpecification);		// (H)

	std::shared_ptr<UML::Interactions::DestructionOccurrenceSpecification>
	  receiver(new UML::Interactions::DestructionOccurrenceSpecification);
	std::shared_ptr<OperationImpl>			calledOperation(new OperationImpl);
	clang::CXXRecordDecl *				destroyedClass(cxxDeleteExpr->getDestroyedType()->getAsCXXRecordDecl());
	std::shared_ptr<DummyEndpointTuple>		classTuple(findDummyClass(destroyedClass,
							  getPseudoQualifiedName(destroyedClass)));
	std::shared_ptr<UML::Interactions::Lifeline>	otherLifeline(std::get<1>(*classTuple)->getLifeline()[0]);

	receiver->setMessage(message);
	receiver->setCoveredRedefined(otherLifeline);
	message->setReceiveEvent(receiver);
	message->setSignature(calledOperation);
	calledOperation->setName("<delete>");
	//
	// Eventually match the disjoint otherLifeline and calledOperation with the real operation in the real class
	// when creating the diagram.  This will probably need some more parameter specification to deal with overloaded
	// functions.
	//
}

std::stringstream & TreeParserVisitor::buildCXXDeleteExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::CXXDeleteExpr * cxxDeleteExpr)
{
	return sstream;
}

void TreeParserVisitor::buildCXXPseudoDestructorExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::CXXPseudoDestructorExpr * cxxPseudoDestructorExpr)
{
	// No-op
}
 
std::stringstream & TreeParserVisitor::buildCXXPseudoDestructorExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::CXXPseudoDestructorExpr * cxxPseudoDestructorExpr)
{
	// No-op

	return sstream;
}
 
void TreeParserVisitor::buildTypeTraitExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::TypeTraitExpr * typeTraitExpr)
{
	// No-op
}

std::stringstream & TreeParserVisitor::buildTypeTraitExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::TypeTraitExpr * typeTraitExpr)
{
	clang::PrintingPolicy	policy(m_context->getLangOpts());
	std::string		separator;

	policy.SuppressScope	= false;

	sstream << clang::getTraitName(typeTraitExpr->getTrait()) << "(";

	for (unsigned i = 0; i < typeTraitExpr->getNumArgs(); ++i)
	{
		auto [traitType, traitTypeName, traitCardinality] = buildType(typeTraitExpr->getArg(i)->getType(), owningClass);

		sstream << separator << traitTypeName;
		separator = ", ";
	}

	return sstream;
}

void TreeParserVisitor::buildArrayTypeTraitExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::ArrayTypeTraitExpr * arrayTypeTraitExpr)
{
	// No-op
}

std::stringstream & TreeParserVisitor::buildArrayTypeTraitExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::ArrayTypeTraitExpr * arrayTypeTraitExpr)
{
	// No-op

	return sstream;
}

void TreeParserVisitor::buildExpressionTraitExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::ExpressionTraitExpr * expressionTraitExpr)
{
	// No-op
}

std::stringstream & TreeParserVisitor::buildExpressionTraitExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::ExpressionTraitExpr * expressionTraitExpr)
{
	// No-op

	return sstream;
}

void TreeParserVisitor::buildOverloadExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::OverloadExpr * overloadExpr)
{
	// No-op
}
 
std::stringstream & TreeParserVisitor::buildOverloadExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::OverloadExpr * overloadExpr)
{
	// No-op

	return sstream;
}
 
void TreeParserVisitor::buildDependentScopeDeclRefExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::DependentScopeDeclRefExpr * dependentScopeDeclRefExpr)
{
	// No-op
}
 
std::stringstream & TreeParserVisitor::buildDependentScopeDeclRefExpr
  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::DependentScopeDeclRefExpr * dependentScopeDeclRefExpr)
{
	// No-op

	return sstream;
}
 
void TreeParserVisitor::buildCXXUnresolvedConstructExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::CXXUnresolvedConstructExpr * cxxUnresolvedConstructExpr)
{
	// No-op

}
 
std::stringstream & TreeParserVisitor::buildCXXUnresolvedConstructExpr
  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::CXXUnresolvedConstructExpr * cxxUnresolvedConstructExpr)
{
	// No-op
	return sstream;
}
 
void TreeParserVisitor::buildCXXDependentScopeMemberExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::CXXDependentScopeMemberExpr * cxxDependentScopeMemberExpr)
{
	// No-op

}

std::stringstream & TreeParserVisitor::buildCXXDependentScopeMemberExpr
  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::CXXDependentScopeMemberExpr * cxxDependentScopeMemberExpr)
{
	// No-op
	return sstream;
}

void TreeParserVisitor::buildCXXNoexceptExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::CXXNoexceptExpr * cxxNoexceptExpr)
{
	// No-op
}

std::stringstream & TreeParserVisitor::buildCXXNoexceptExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::CXXNoexceptExpr * cxxNoexceptExpr)
{
	// No-op

	return sstream;
}

void TreeParserVisitor::buildPackExpansionExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::PackExpansionExpr * packExpansionExpr)
{
	buildExpression(owningClass, function, fragment, packExpansionExpr->getPattern());
}
 
std::stringstream & TreeParserVisitor::buildPackExpansionExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::PackExpansionExpr * packExpansionExpr)
{
	buildExpression(owningClass, sstream, packExpansionExpr->getPattern());

	return sstream;
}
 
void TreeParserVisitor::buildSizeOfPackExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::SizeOfPackExpr * sizeOfPackExpr)
{
	// No-op
}

std::stringstream & TreeParserVisitor::buildSizeOfPackExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::SizeOfPackExpr * sizeOfPackExpr)
{
	// No-op

	return sstream;
}

void TreeParserVisitor::buildSubstNonTypeTemplateParmExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::SubstNonTypeTemplateParmExpr * substNonTypeTemplateParmExpr)
{
	buildExpression(owningClass, function, fragment, substNonTypeTemplateParmExpr->getReplacement());
}

std::stringstream & TreeParserVisitor::buildSubstNonTypeTemplateParmExpr
  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::SubstNonTypeTemplateParmExpr * substNonTypeTemplateParmExpr)
{
	buildExpression(owningClass, sstream, substNonTypeTemplateParmExpr->getReplacement());

	return sstream;
}

void TreeParserVisitor::buildSubstNonTypeTemplateParmPackExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::SubstNonTypeTemplateParmPackExpr * substNonTypeTemplateParmPackExpr)
{
	// No-op
}
 
std::stringstream & TreeParserVisitor::buildSubstNonTypeTemplateParmPackExpr
  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::SubstNonTypeTemplateParmPackExpr * substNonTypeTemplateParmPackExpr)
{
	// No-op

	return sstream;
}
 
void TreeParserVisitor::buildFunctionParmPackExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::FunctionParmPackExpr * functionParmPackExpr)
{
	// No-op
}

std::stringstream & TreeParserVisitor::buildFunctionParmPackExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::FunctionParmPackExpr * functionParmPackExpr)
{
	// No-op

	return sstream;
}

void TreeParserVisitor::buildMaterializeTemporaryExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::MaterializeTemporaryExpr * materializeTemporaryExpr)
{
	buildExpression(owningClass, function, fragment, materializeTemporaryExpr->getSubExpr());
}

std::stringstream & TreeParserVisitor::buildMaterializeTemporaryExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::MaterializeTemporaryExpr * materializeTemporaryExpr)
{
	buildExpression(owningClass, sstream, materializeTemporaryExpr->getSubExpr());

	return sstream;
}

void TreeParserVisitor::buildCXXFoldExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::CXXFoldExpr * cxxFoldExpr)
{
	if (cxxFoldExpr->getLHS())
		buildExpression(owningClass, function, fragment, cxxFoldExpr->getLHS());
	if (cxxFoldExpr->getRHS())
		buildExpression(owningClass, function, fragment, cxxFoldExpr->getRHS());
	if (cxxFoldExpr->getPattern())
		buildExpression(owningClass, function, fragment, cxxFoldExpr->getPattern());
	if (cxxFoldExpr->getInit())
		buildExpression(owningClass, function, fragment, cxxFoldExpr->getInit());
}

std::stringstream & TreeParserVisitor::buildCXXFoldExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::CXXFoldExpr * cxxFoldExpr)
{
	if (cxxFoldExpr->getLHS())
		buildExpression(owningClass, sstream, cxxFoldExpr->getLHS());
	if (cxxFoldExpr->getRHS())
		buildExpression(owningClass, sstream, cxxFoldExpr->getRHS());
	if (cxxFoldExpr->getPattern())
		buildExpression(owningClass, sstream, cxxFoldExpr->getPattern());
	if (cxxFoldExpr->getInit())
		buildExpression(owningClass, sstream, cxxFoldExpr->getInit());

	return sstream;
}

void TreeParserVisitor::buildCoroutineSuspendExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::CoroutineSuspendExpr * coroutineSuspendExpr)
{
	if (coroutineSuspendExpr->getCommonExpr())
		buildExpression(owningClass, function, fragment, coroutineSuspendExpr->getCommonExpr());
	if (coroutineSuspendExpr->getReadyExpr())
		buildExpression(owningClass, function, fragment, coroutineSuspendExpr->getReadyExpr());
	if (coroutineSuspendExpr->getSuspendExpr())
		buildExpression(owningClass, function, fragment, coroutineSuspendExpr->getSuspendExpr());
	if (coroutineSuspendExpr->getResumeExpr())
		buildExpression(owningClass, function, fragment, coroutineSuspendExpr->getResumeExpr());
	if (coroutineSuspendExpr->getOperand())
		buildExpression(owningClass, function, fragment, coroutineSuspendExpr->getOperand());
}

std::stringstream & TreeParserVisitor::buildCoroutineSuspendExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::CoroutineSuspendExpr * coroutineSuspendExpr)
{
	if (coroutineSuspendExpr->getCommonExpr())
		buildExpression(owningClass, sstream, coroutineSuspendExpr->getCommonExpr());
	if (coroutineSuspendExpr->getReadyExpr())
		buildExpression(owningClass, sstream, coroutineSuspendExpr->getReadyExpr());
	if (coroutineSuspendExpr->getSuspendExpr())
		buildExpression(owningClass, sstream, coroutineSuspendExpr->getSuspendExpr());
	if (coroutineSuspendExpr->getResumeExpr())
		buildExpression(owningClass, sstream, coroutineSuspendExpr->getResumeExpr());
	if (coroutineSuspendExpr->getOperand())
		buildExpression(owningClass, sstream, coroutineSuspendExpr->getOperand());

	return sstream;
}

void TreeParserVisitor::buildDependentCoawaitExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::DependentCoawaitExpr * dependentCoawaitExpr)
{
	if (dependentCoawaitExpr->getOperand())
		buildExpression(owningClass, function, fragment, dependentCoawaitExpr->getOperand());
}

std::stringstream & TreeParserVisitor::buildDependentCoawaitExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::DependentCoawaitExpr * dependentCoawaitExpr)
{
	if (dependentCoawaitExpr->getOperand())
		buildExpression(owningClass, sstream, dependentCoawaitExpr->getOperand());

	return sstream;
}

void TreeParserVisitor::buildFullExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::FullExpr * fullExpr)
{
	buildExpression(owningClass, function, fragment, fullExpr->getSubExpr());
}

std::stringstream & TreeParserVisitor::buildFullExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::FullExpr * fullExpr)
{
	buildExpression(owningClass, sstream, fullExpr->getSubExpr());

	return sstream;
}

void TreeParserVisitor::buildOpaqueValueExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::OpaqueValueExpr * opaqueValueExpr)
{
	buildExpression(owningClass, function, fragment, opaqueValueExpr->getSourceExpr());
}
 
std::stringstream & TreeParserVisitor::buildOpaqueValueExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::OpaqueValueExpr * opaqueValueExpr)
{
	buildExpression(owningClass, sstream, opaqueValueExpr->getSourceExpr());

	return sstream;
}
 
void TreeParserVisitor::buildDeclRefExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::DeclRefExpr * declRefExpr)
{
	// No-op
}

std::stringstream & TreeParserVisitor::buildDeclRefExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::DeclRefExpr * declRefExpr)
{
	sstream << 
	  (declRefExpr->hasQualifier() ? extractNestedName(declRefExpr->getQualifier()) : "") <<
	  declRefExpr->getNameInfo().getName().getAsString();

	return sstream;
}

void TreeParserVisitor::buildIntegerLiteral(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::IntegerLiteral * integerLiteral)
{
	// No-op
}

///
/// Retrieve the original literal text from source code.
/// Works for IntegerLiteral, FloatingLiteral, CharacterLiteral, StringLiteral, etc.
/// This function is necessary because the "normal" getValue approaches do not work well.
///
std::string TreeParserVisitor::getLiteralText(const clang::Expr *literal) const
{
	if (!literal)
		return "";

	const clang::SourceManager &	sm(m_context->getSourceManager());
	const clang::LangOptions &	langOpts(m_context->getLangOpts());
	clang::SourceLocation		begin(literal->getBeginLoc());
	clang::SourceLocation		end(literal->getEndLoc());

	if (!begin.isValid() || !end.isValid())
		return "";

	// Normalize macro locations to spelling locations
	begin	= sm.getSpellingLoc(begin);
	end	= sm.getSpellingLoc(end);

	// Try to get text using Lexer
	clang::SourceLocation	endTokenLoc(clang::Lexer::getLocForEndOfToken(end, 0, sm, langOpts));

	// Dceompose locations into (FileID, OFfset)
	std::pair<clang::FileID, unsigned>	beginInfo(sm.getDecomposedLoc(begin));
	std::pair<clang::FileID, unsigned>	endInfo(sm.getDecomposedLoc(end));

	// Ensure both locations are from the same file and valid
	if (beginInfo.first == endInfo.first && beginInfo.first.isValid())
	{
		clang::StringRef	buffer(sm.getBufferData(beginInfo.first));

		unsigned	beginOffset(beginInfo.second);
		unsigned	endOffset(endInfo.second);

		if (beginOffset < buffer.size() && endOffset <= buffer.size() && beginOffset < endOffset)
		{
			return buffer.slice(beginOffset, endOffset).str();
		}
	}

	// Fallback:  Use raw lexer from begin location
	std::pair<clang::FileID, unsigned>	locInfo(sm.getDecomposedSpellingLoc(begin));

	if (locInfo.first.isInvalid())
		return "";

	clang::StringRef	buffer(sm.getBufferData(locInfo.first));
	const char *		tokenStart(buffer.data() + locInfo.second);
	clang::Lexer		lex(begin, langOpts, buffer.begin(), tokenStart, buffer.end());
	clang::Token		tok;

	lex.LexFromRawLexer(tok);

	if (tok.isLiteral())
	{
		return std::string(tok.getLiteralData(), tok.getLength());
	}

	return "";
}

std::stringstream & TreeParserVisitor::buildIntegerLiteral(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::IntegerLiteral * integerLiteral)
{
	sstream << getLiteralText(integerLiteral);

	return sstream;
}

void TreeParserVisitor::buildFixedPointLiteral(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::FixedPointLiteral * fixedPointLiteral)
{
	// No-op
}

std::stringstream & TreeParserVisitor::buildFixedPointLiteral(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::FixedPointLiteral * fixedPointLiteral)
{
	sstream << getLiteralText(fixedPointLiteral);

	return sstream;
}

void TreeParserVisitor::buildCharacterLiteral(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::CharacterLiteral * characterLiteral)
{
	// No-op
}

std::stringstream & TreeParserVisitor::buildCharacterLiteral(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::CharacterLiteral * characterLiteral)
{
	sstream << getLiteralText(characterLiteral);

	return sstream;
}

void TreeParserVisitor::buildFloatingLiteral(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::FloatingLiteral * floatingLiteral)
{
	// No-op
}

std::stringstream & TreeParserVisitor::buildFloatingLiteral(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::FloatingLiteral * floatingLiteral)
{
	sstream << getLiteralText(floatingLiteral);

	return sstream;
}

void TreeParserVisitor::buildImaginaryLiteral(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::ImaginaryLiteral * imaginaryLiteral)
{
	// No-op
}
 
std::stringstream & TreeParserVisitor::buildImaginaryLiteral(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::ImaginaryLiteral * imaginaryLiteral)
{
	sstream << getLiteralText(imaginaryLiteral);

	return sstream;
}
 
void TreeParserVisitor::buildStringLiteral(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::StringLiteral * stringLiteral)
{
	// No-op
}
 
std::stringstream & TreeParserVisitor::buildStringLiteral(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::StringLiteral * stringLiteral)
{
	sstream << getLiteralText(stringLiteral);

	return sstream;
}
 
void TreeParserVisitor::buildPredefinedExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::PredefinedExpr * predefinedExpr)
{
	// No-op
}

std::stringstream & TreeParserVisitor::buildPredefinedExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::PredefinedExpr * predefinedExpr)
{
	std::stringstream				functionName;

	buildStringLiteral(owningClass, functionName, predefinedExpr->getFunctionName());

	sstream << " " << functionName.str() << " ";

	return sstream;
}

void TreeParserVisitor::buildParenExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::ParenExpr * parenExpr)
{
	buildExpression(owningClass, function, fragment, parenExpr->getSubExpr());
}
 
std::stringstream & TreeParserVisitor::buildParenExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::ParenExpr * parenExpr)
{
	sstream << "(";

	buildExpression(owningClass, sstream, parenExpr->getSubExpr());

	sstream << ")";

	return sstream;
}
 
void TreeParserVisitor::buildUnaryOperator(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::UnaryOperator * unaryOperator)
{
	buildExpression(owningClass, function, fragment, unaryOperator->getSubExpr());
}
 
std::stringstream & TreeParserVisitor::buildUnaryOperator(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::UnaryOperator * unaryOperator)
{
	sstream << getUnaryOperatorString(unaryOperator->getOpcode());

	buildExpression(owningClass, sstream, unaryOperator->getSubExpr());

	return sstream;
}
 
void TreeParserVisitor::buildOffsetOfExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::OffsetOfExpr * offsetOfExpr)
{
	for (unsigned i = 0; i < offsetOfExpr->getNumExpressions(); i++)
		buildExpression(owningClass, function, fragment, offsetOfExpr->getIndexExpr(i));
}

std::stringstream & TreeParserVisitor::buildOffsetOfExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::OffsetOfExpr * offsetOfExpr)
{
	sstream << "offsetof(";

	for (unsigned i = 0; i < offsetOfExpr->getNumExpressions(); i++)
	{
		if (i > 0)
			sstream << ", ";

		buildExpression(owningClass, sstream, offsetOfExpr->getIndexExpr(i));
	}

	sstream << ")";

	return sstream;
}

void TreeParserVisitor::buildUnaryExprOrTypeTraitExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::UnaryExprOrTypeTraitExpr * unaryExprOrTypeTraitExpr)
{
	if (!unaryExprOrTypeTraitExpr->isArgumentType())
		buildExpression(owningClass, function, fragment, unaryExprOrTypeTraitExpr->getArgumentExpr());
}

std::stringstream & TreeParserVisitor::buildUnaryExprOrTypeTraitExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::UnaryExprOrTypeTraitExpr * unaryExprOrTypeTraitExpr)
{
	sstream << "sizeof(";

	if (!unaryExprOrTypeTraitExpr->isArgumentType())
		buildExpression(owningClass, sstream, unaryExprOrTypeTraitExpr->getArgumentExpr());
	else
	{
		auto [argumentType, argumentTypeName, argumentCardinality]	=
		  buildType(unaryExprOrTypeTraitExpr->getArgumentType(), owningClass);

		sstream << argumentTypeName;
	}

	sstream << ")";

	return sstream;
}

void TreeParserVisitor::buildArraySubscriptExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::ArraySubscriptExpr * arraySubscriptExpr)
{
	buildExpression(owningClass, function, fragment, arraySubscriptExpr->getBase());
	buildExpression(owningClass, function, fragment, arraySubscriptExpr->getIdx());
}

std::stringstream & TreeParserVisitor::buildArraySubscriptExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::ArraySubscriptExpr * arraySubscriptExpr)
{
	buildExpression(owningClass, sstream, arraySubscriptExpr->getBase());

	sstream << "[";

	buildExpression(owningClass, sstream, arraySubscriptExpr->getIdx());

	sstream << "]";

	return sstream;
}

void TreeParserVisitor::buildMatrixSubscriptExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::MatrixSubscriptExpr * matrixSubscriptExpr)
{
	buildExpression(owningClass, function, fragment, matrixSubscriptExpr->getBase());
	buildExpression(owningClass, function, fragment, matrixSubscriptExpr->getRowIdx());
	buildExpression(owningClass, function, fragment, matrixSubscriptExpr->getColumnIdx());
}

std::stringstream & TreeParserVisitor::buildMatrixSubscriptExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::MatrixSubscriptExpr * matrixSubscriptExpr)
{
	buildExpression(owningClass, sstream, matrixSubscriptExpr->getBase());

	sstream << "[";

	buildExpression(owningClass, sstream, matrixSubscriptExpr->getRowIdx());

	sstream << " /*row*/, ";

	buildExpression(owningClass, sstream, matrixSubscriptExpr->getColumnIdx());

	sstream << " /*column*/]";

	return sstream;
}

void TreeParserVisitor::buildCallExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::CallExpr * callExpr)
{
	for (const clang::Expr * arg : callExpr->arguments())
		buildExpression(owningClass, function, fragment, arg);

	std::shared_ptr<DummyEndpointTuple>		classTuple;

	if (const clang::CXXMemberCallExpr * memberExpr = clang::dyn_cast<clang::CXXMemberCallExpr>(callExpr))
		classTuple	= findDummyClass(memberExpr->getRecordDecl(),
		  getPseudoQualifiedName(memberExpr->getRecordDecl()));
	else if (const clang::CXXOperatorCallExpr * operatorExpr = clang::dyn_cast<clang::CXXOperatorCallExpr>(callExpr))
	{
		if (operatorExpr->getDirectCallee())
		{
			if (const clang::CXXMethodDecl* methodDecl =
			  clang::dyn_cast<clang::CXXMethodDecl>(operatorExpr->getDirectCallee()))
				classTuple	= findDummyClass(methodDecl->getParent(),
				  getPseudoQualifiedName(methodDecl->getParent()));
			else
				classTuple	= findDummyClass(nullptr, OPERATOR_CLASS_LABEL);
		}
		else
			classTuple	= findDummyClass(nullptr, OPERATOR_CLASS_LABEL);
	}
	else if (const clang::UserDefinedLiteral * udLiteral = clang::dyn_cast<clang::UserDefinedLiteral>(callExpr))
	{
		classTuple	= findDummyClass(nullptr, UTILITY_CLASS_LABEL);

		if (udLiteral->getLiteralOperatorKind() == clang::UserDefinedLiteral::LOK_Raw ||
		  udLiteral->getLiteralOperatorKind() == clang::UserDefinedLiteral::LOK_Template)
		{
		}
		else
			buildExpression(owningClass, function, fragment, udLiteral->getCookedLiteral());
	}
	else // free function
		classTuple	= findDummyClass(nullptr, UTILITY_CLASS_LABEL);

	std::shared_ptr<UML::Interactions::Interaction>	dummyClass(std::get<1>(*classTuple));
	std::shared_ptr<UML::Interactions::Lifeline>	otherLifeline(dummyClass->getLifeline()[0]);
	std::string					functionName;
	std::shared_ptr<OperationImpl>			op;

	if (const clang::FunctionDecl * functionDecl = callExpr->getDirectCallee())
	{
		auto [resultType, resultTypeName, resultCardinality]	= buildType(functionDecl->getReturnType(), dummyClass);

		functionName	= getConstructorName(functionDecl);
		op		= buildOperation(functionName, resultType, dummyClass, functionDecl);
	}
	else if (const clang::CXXMemberCallExpr * memberExpr = clang::dyn_cast<clang::CXXMemberCallExpr>(callExpr))
	{
		auto [resultType, resultTypeName, resultCardinality]	=
		  buildType(memberExpr->getMethodDecl()->getReturnType(), dummyClass);

		functionName	= memberExpr->getMethodDecl()->getNameInfo().getName().getAsString();
		op		= buildOperation(functionName, resultType, dummyClass, memberExpr->getMethodDecl());
	}
	else if (const clang::CXXOperatorCallExpr * operatorExpr = clang::dyn_cast<clang::CXXOperatorCallExpr>(callExpr))
	{
		if (operatorExpr->getDirectCallee())
		{
			auto [resultType, resultTypeName, resultCardinality]	=
			  buildType(operatorExpr->getDirectCallee()->getReturnType(), dummyClass);

			functionName	= std::string("operator") + getOverloadedOperatorString(operatorExpr->getOperator());
			op		= buildOperation(functionName, resultType, dummyClass, operatorExpr->getDirectCallee());
		}
		else
		{
			functionName	= std::string("operator") + getOverloadedOperatorString(operatorExpr->getOperator());

			if (operatorExpr->getCallee())
				buildExpression(owningClass, function, fragment, operatorExpr->getCallee());

			op		= std::make_shared<OperationImpl>();
			op->setName(functionName);
			op->setClassKW(dummyClass);
			dummyClass->addOwnedOperation(op);
		}
	}
	else if (const clang::UserDefinedLiteral * udLiteral = clang::dyn_cast<clang::UserDefinedLiteral>(callExpr))
	{
		functionName	= udLiteral->getUDSuffix()->getName();

		if (udLiteral->getDirectCallee())
		{
			auto [resultType, resultTypeName, resultCardinality]	=
			  buildType(udLiteral->getDirectCallee()->getReturnType(), dummyClass);

			op		= buildOperation(functionName, resultType, dummyClass, udLiteral->getDirectCallee());
		}
		else
		{
			if (udLiteral->getCallee())
				buildExpression(owningClass, function, fragment, udLiteral->getCallee());

			op		= std::make_shared<OperationImpl>();
			op->setName(functionName);
			op->setClassKW(dummyClass);
			dummyClass->addOwnedOperation(op);
		}
	}
	else
	{
		functionName	= "<unnamed function>";
		op		= std::make_shared<OperationImpl>();
		op->setName(functionName);
		op->setClassKW(dummyClass);
		dummyClass->addOwnedOperation(op);
	}

	appendFunctionCall(fragment, op, otherLifeline, m_context->getFullLoc(callExpr->getBeginLoc()),
	  UML::Interactions::SYNCHCALL);
}
 
std::stringstream & TreeParserVisitor::buildCallExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::CallExpr * callExpr)
{
	std::string	functionName;
	bool		isInfixBinaryOp(false);
	bool		isOperator(false);

	if (const clang::FunctionDecl * function = callExpr->getDirectCallee())
		functionName	= getConstructorName(function);
	else if (const clang::CXXMemberCallExpr * memberExpr = clang::dyn_cast<clang::CXXMemberCallExpr>(callExpr))
		functionName	= memberExpr->getMethodDecl()->getNameAsString();
	else if (const clang::CXXOperatorCallExpr * operatorExpr = clang::dyn_cast<clang::CXXOperatorCallExpr>(callExpr))
	{
		isOperator	= true;
		isInfixBinaryOp	= operatorExpr->isInfixBinaryOp();
		functionName	= getOverloadedOperatorString(operatorExpr->getOperator());
	}
	else if (const clang::UserDefinedLiteral * udLiteral = clang::dyn_cast<clang::UserDefinedLiteral>(callExpr))
		functionName	= udLiteral->getUDSuffix()->getName();
	else
		functionName	= "<unnamed function>";

	if (isInfixBinaryOp)
	{
		buildExpression(owningClass, sstream, callExpr->getArg(0));

		sstream << " " << functionName << " ";

		buildExpression(owningClass, sstream, callExpr->getArg(1));
	}
	else if (isOperator)
	{
		sstream << functionName << " ";

		buildExpression(owningClass, sstream, callExpr->getArg(0));
	}
	else if (const clang::UserDefinedLiteral * udLiteral = clang::dyn_cast<clang::UserDefinedLiteral>(callExpr))
	{
		if (udLiteral->getLiteralOperatorKind() == clang::UserDefinedLiteral::LOK_Raw ||
		  udLiteral->getLiteralOperatorKind() == clang::UserDefinedLiteral::LOK_Template)
			sstream << functionName << " ";
		else
			buildExpression(owningClass, sstream, udLiteral->getCookedLiteral());
	}
	else
	{
		if (UMLConfig().isQualifyExprCallees())
			if (const clang::CXXMemberCallExpr * memberExpr = clang::dyn_cast<clang::CXXMemberCallExpr>(callExpr))
			{
				auto dummyClass(std::make_shared<ClassImpl>());
				auto [calleeType, calleeTypeName, calleeCardinality]	=
				  buildType(memberExpr->getObjectType(), dummyClass);

				sstream << calleeTypeName << "::";
			}

		sstream << functionName << "(";

		bool	isFirstArg(true);

		for (const clang::Expr * arg : callExpr->arguments())
		{
			if (isFirstArg)
				isFirstArg	= false;
			else
				sstream << ", ";

			buildExpression(owningClass, sstream, arg);
		}
	}

	sstream << ")";

	return sstream;
}
 
void TreeParserVisitor::buildMemberExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::MemberExpr * memberExpr)
{
	buildExpression(owningClass, function, fragment, memberExpr->getBase());
}

std::stringstream & TreeParserVisitor::buildMemberExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::MemberExpr * memberExpr)
{
	buildExpression(owningClass, sstream, memberExpr->getBase());

	std::string	memberQualifier(memberExpr->hasQualifier() ? extractNestedName(memberExpr->getQualifier()) : "");
	std::string	deref;

	if (memberExpr->getBase()->getType()->isPointerType())
		deref	= "->";
	else if (memberExpr->getBase()->getType()->isReferenceType())
		deref	= ".";
	else if (memberExpr->getBase()->getType()->isMemberPointerType())
		deref	= "->";
	else
		deref	= ".";

	sstream << deref << memberQualifier << memberExpr->getMemberDecl()->getNameAsString();

	return sstream;
}

std::string TreeParserVisitor::extractNestedName(clang::NestedNameSpecifier * qualifier)
{
	switch(qualifier->getKind())
	{
	case clang::NestedNameSpecifier::Identifier:
		return std::string(qualifier->getAsIdentifier()->getName()) + "::";
	case clang::NestedNameSpecifier::Namespace:
		return getPseudoQualifiedName(qualifier->getAsNamespace()) + "::";
	case clang::NestedNameSpecifier::NamespaceAlias:
		return getPseudoQualifiedName(qualifier->getAsNamespaceAlias()) + "::";
	case clang::NestedNameSpecifier::TypeSpec:
	case clang::NestedNameSpecifier::TypeSpecWithTemplate:
	{
		std::shared_ptr<clang::QualType>
		  tempQualType(std::make_shared<clang::QualType>(qualifier->getAsType(), 0));
		auto dummyClass(std::make_shared<ClassImpl>());
		auto [nestedType, memberQualifier, nestedCardinality]	= buildType(*tempQualType, dummyClass);

		memberQualifier	+= "::";

		return memberQualifier;
	}
	case clang::NestedNameSpecifier::Global:
	case clang::NestedNameSpecifier::Super:
		return "";
	}
}

void TreeParserVisitor::buildCompoundLiteralExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::CompoundLiteralExpr * compoundLiteralExpr)
{
	buildExpression(owningClass, function, fragment, compoundLiteralExpr->getInitializer());
}

std::stringstream & TreeParserVisitor::buildCompoundLiteralExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::CompoundLiteralExpr * compoundLiteralExpr)
{
	sstream << "{ ";

	buildExpression(owningClass, sstream, compoundLiteralExpr->getInitializer());

	sstream << " }";

	return sstream;
}

void TreeParserVisitor::buildCastExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::CastExpr * castExpr)
{
	buildExpression(owningClass, function, fragment, castExpr->getSubExpr());
}

std::stringstream & TreeParserVisitor::buildCastExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::CastExpr * castExpr)
{
	if (clang::dyn_cast<clang::ImplicitCastExpr>(castExpr))
	{
		buildExpression(owningClass, sstream, castExpr->getSubExpr());
	}
	else
	{
		auto					dummyClass(std::make_shared<ClassImpl>());
		auto [castType, castTypeName, castCardinality]	= buildType(castExpr->getType(), dummyClass);

		sstream << "(" << castTypeName << ")(";

		buildExpression(owningClass, sstream, castExpr->getSubExpr());

		sstream << ")";
	}

	return sstream;
}

void TreeParserVisitor::buildBinaryOperator(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::BinaryOperator * binaryOperator)
{
	buildExpression(owningClass, function, fragment, binaryOperator->getLHS());
	buildExpression(owningClass, function, fragment, binaryOperator->getRHS());
}

std::stringstream & TreeParserVisitor::buildBinaryOperator(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::BinaryOperator * binaryOperator)
{
	buildExpression(owningClass, sstream, binaryOperator->getLHS());

	sstream << " " << getBinaryOperatorString(binaryOperator->getOpcode()) << " ";

	buildExpression(owningClass, sstream, binaryOperator->getRHS());

	return sstream;
}

void TreeParserVisitor::buildConditionalOperator(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::ConditionalOperator * conditionalOperator)
{
	buildExpression(owningClass, function, fragment, conditionalOperator->getCond());
	buildExpression(owningClass, function, fragment, conditionalOperator->getTrueExpr());
	buildExpression(owningClass, function, fragment, conditionalOperator->getFalseExpr());
}

std::stringstream & TreeParserVisitor::buildConditionalOperator(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::ConditionalOperator * conditionalOperator)
{
	buildExpression(owningClass, sstream, conditionalOperator->getCond());

	sstream << " ? ";

	buildExpression(owningClass, sstream, conditionalOperator->getTrueExpr());

	sstream << " : ";

	buildExpression(owningClass, sstream, conditionalOperator->getFalseExpr());

	return sstream;
}

void TreeParserVisitor::buildBinaryConditionalOperator(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::BinaryConditionalOperator * binaryConditionalOperator)
{
	buildExpression(owningClass, function, fragment, binaryConditionalOperator->getCond());
	if (binaryConditionalOperator->getTrueExpr())
		buildExpression(owningClass, function, fragment, binaryConditionalOperator->getTrueExpr());
	buildExpression(owningClass, function, fragment, binaryConditionalOperator->getFalseExpr());
}

std::stringstream & TreeParserVisitor::buildBinaryConditionalOperator
  (std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::BinaryConditionalOperator * binaryConditionalOperator)
{
	buildExpression(owningClass, sstream, binaryConditionalOperator->getCond());

	sstream << " ? ";

	if (binaryConditionalOperator->getTrueExpr())
		buildExpression(owningClass, sstream, binaryConditionalOperator->getTrueExpr());

	sstream << " : ";

	buildExpression(owningClass, sstream, binaryConditionalOperator->getFalseExpr());

	return sstream;
}

void TreeParserVisitor::buildAddrLabelExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::AddrLabelExpr * addrLabelExpr)
{
	buildLabelStmt(owningClass, function, fragment, addrLabelExpr->getLabel()->getStmt());
}

std::stringstream & TreeParserVisitor::buildAddrLabelExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::AddrLabelExpr * addrLabelExpr)
{
	// Parse LabelStmt to get label string.

	return sstream;
}

void TreeParserVisitor::buildStmtExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::StmtExpr * stmtExpr)
{
	buildStatement(owningClass, function, fragment, stmtExpr->getSubStmt());
}

std::stringstream & TreeParserVisitor::buildStmtExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::StmtExpr * stmtExpr)
{
	// Parse CompoundStmt to get statement string.

	return sstream;
}

void TreeParserVisitor::buildShuffleVectorExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::ShuffleVectorExpr * shuffleVectorExpr)
{
	for (unsigned i = 0; i < shuffleVectorExpr->getNumSubExprs(); i++)
		buildExpression(owningClass, function, fragment, shuffleVectorExpr->getExpr(i));
}

std::stringstream & TreeParserVisitor::buildShuffleVectorExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::ShuffleVectorExpr * shuffleVectorExpr)
{
	bool	isFirstExpression(true);

	sstream << "__builtin_shufflevector(";

	for (unsigned i = 0; i < shuffleVectorExpr->getNumSubExprs(); i++)
	{
		if (isFirstExpression)
			isFirstExpression	= false;
		else
			sstream << ", ";

		buildExpression(owningClass, sstream, shuffleVectorExpr->getExpr(i));
	}

	sstream << ")";

	return sstream;
}

void TreeParserVisitor::buildConvertVectorExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::ConvertVectorExpr * convertVectorExpr)
{
	buildExpression(owningClass, function, fragment, convertVectorExpr->getSrcExpr());
}

std::stringstream & TreeParserVisitor::buildConvertVectorExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::ConvertVectorExpr * convertVectorExpr)
{
	sstream << "__builtin_convertvector(";

	buildExpression(owningClass, sstream, convertVectorExpr->getSrcExpr());

	sstream << ")";

	return sstream;
}

void TreeParserVisitor::buildChooseExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::ChooseExpr * chooseExpr)
{
	buildExpression(owningClass, function, fragment, chooseExpr->getCond());
	buildExpression(owningClass, function, fragment, chooseExpr->getLHS());
	buildExpression(owningClass, function, fragment, chooseExpr->getRHS());
}

std::stringstream & TreeParserVisitor::buildChooseExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::ChooseExpr * chooseExpr)
{
	sstream << "__builtin_choose_expr(";

	buildExpression(owningClass, sstream, chooseExpr->getCond());

	sstream << ", ";

	buildExpression(owningClass, sstream, chooseExpr->getLHS());

	sstream << ", ";

	buildExpression(owningClass, sstream, chooseExpr->getRHS());

	sstream << ")";

	return sstream;
}

void TreeParserVisitor::buildGNUNullExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::GNUNullExpr * gNUNullExpr)
{
	// No-op
}

std::stringstream & TreeParserVisitor::buildGNUNullExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::GNUNullExpr * gNUNullExpr)
{
	sstream << "__null";

	return sstream;
}

void TreeParserVisitor::buildVAArgExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::VAArgExpr * vAArgExpr)
{
	buildExpression(owningClass, function, fragment, vAArgExpr->getSubExpr());
}

std::stringstream & TreeParserVisitor::buildVAArgExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::VAArgExpr * vAArgExpr)
{
	sstream << "__builtin_va_arg(";

	buildExpression(owningClass, sstream, vAArgExpr->getSubExpr());

	sstream << ")";

	return sstream;
}

void TreeParserVisitor::buildSourceLocExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::SourceLocExpr * sourceLocExpr)
{
	// No-op
}

std::stringstream & TreeParserVisitor::buildSourceLocExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::SourceLocExpr * sourceLocExpr)
{
	sstream << sourceLocExpr->getBuiltinStr().str() << "()";

	return sstream;
}

void TreeParserVisitor::buildInitListExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::InitListExpr * initListExpr)
{
	for (const clang::Expr * init : initListExpr->inits())
		buildExpression(owningClass, function, fragment, init);

	if (initListExpr->getArrayFiller())
		buildExpression(owningClass, function, fragment, initListExpr->getArrayFiller());
}
 
std::stringstream & TreeParserVisitor::buildInitListExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::InitListExpr * initListExpr)
{
	sstream << "{ ";

	bool	isFirstInit(true);

	for (const clang::Expr * init : initListExpr->inits())
	{
		if (isFirstInit)
			isFirstInit	= false;
		else
			sstream << ", ";

		buildExpression(owningClass, sstream, init);
	}

	if (initListExpr->getArrayFiller())
	{
		if (!isFirstInit)
			sstream << ", ";

		buildExpression(owningClass, sstream, initListExpr->getArrayFiller());
	}

	return sstream;
}
 
void TreeParserVisitor::buildDesignatedInitExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::DesignatedInitExpr * designatedInitExpr)
{
	// Future growth for this C-only expression.
}

std::stringstream & TreeParserVisitor::buildDesignatedInitExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::DesignatedInitExpr * designatedInitExpr)
{
	// Future growth for this C-only expression.
	return sstream;
}

void TreeParserVisitor::buildNoInitExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::NoInitExpr * noInitExpr)
{
	// No-op
}

std::stringstream & TreeParserVisitor::buildNoInitExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::NoInitExpr * noInitExpr)
{
	// No-op

	return sstream;
}

void TreeParserVisitor::buildDesignatedInitUpdateExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::DesignatedInitUpdateExpr * designatedInitUpdateExpr)
{
	// Future growth for this C-only expression.
}

std::stringstream & TreeParserVisitor::buildDesignatedInitUpdateExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::DesignatedInitUpdateExpr * designatedInitUpdateExpr)
{
	// Future growth for this C-only expression.

	return sstream;
}

void TreeParserVisitor::buildArrayInitLoopExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::ArrayInitLoopExpr * arrayInitLoopExpr)
{
	buildExpression(owningClass, function, fragment, arrayInitLoopExpr->getCommonExpr());

	std::shared_ptr<InteractionImpl>			interaction(new InteractionImpl);
	std::shared_ptr<UML::Interactions::CombinedFragment>	cf(new UML::Interactions::CombinedFragment);

	cf->setInteractionOperator(UML::Interactions::LOOP);

	appendFragment(fragment, interaction, cf);

	llvm::SmallVector<char>				llvmString(1 + arrayInitLoopExpr->getArraySize().getBitWidth() *3 / 10);

	arrayInitLoopExpr->getArraySize().toStringUnsigned(llvmString);

	std::string							cString(llvmString.begin(), llvmString.end());
	std::shared_ptr<UML::Interactions::InteractionConstraint>	caseConstraint(new UML::Interactions::InteractionConstraint);
	std::shared_ptr<StringValueSpecification>			caseValue(new StringValueSpecification(cString));

	caseConstraint->setSpecification(caseValue);

	std::shared_ptr<UML::Interactions::InteractionOperand>		operand(new UML::Interactions::InteractionOperand);
	std::shared_ptr<InteractionImpl>				interactionBody(new InteractionImpl);

	initializeOperand(cf, operand, interaction, interactionBody, fragment);
	initializeInteraction(interactionBody, interaction->getLifeline()[0]);

	caseConstraint->addConstrainedElement(operand);
	operand->setGuard(caseConstraint);

	buildExpression(owningClass, function, interactionBody, arrayInitLoopExpr->getSubExpr());
}

std::stringstream & TreeParserVisitor::buildArrayInitLoopExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::ArrayInitLoopExpr * arrayInitLoopExpr)
{
	sstream << "while(";

	buildExpression(owningClass, sstream, arrayInitLoopExpr->getCommonExpr());

	sstream << ") { ";

	buildExpression(owningClass, sstream, arrayInitLoopExpr->getSubExpr());

	sstream << " } /* loop initializer */";

	return sstream;
}

void TreeParserVisitor::buildArrayInitIndexExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::ArrayInitIndexExpr * arrayInitIndexExpr)
{
	// Future growth for this C-only expression.
}

std::stringstream & TreeParserVisitor::buildArrayInitIndexExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::ArrayInitIndexExpr * arrayInitIndexExpr)
{
	// Future growth for this C-only expression.

	return sstream;
}

void TreeParserVisitor::buildImplicitValueInitExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::ImplicitValueInitExpr * implicitValueInitExpr)
{
	// No-op
}
 
std::stringstream & TreeParserVisitor::buildImplicitValueInitExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::ImplicitValueInitExpr * implicitValueInitExpr)
{
	// No-op

	return sstream;
}
 
void TreeParserVisitor::buildParenListExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::ParenListExpr * parenListExpr)
{
	//
	// For some reason the exprs() method is not marked const, so we can't use the range-for loop.
	//
	for (unsigned i = 0; i < parenListExpr->getNumExprs(); i++)
		buildExpression(owningClass, function, fragment, parenListExpr->getExpr(i));
}
 
std::stringstream & TreeParserVisitor::buildParenListExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::ParenListExpr * parenListExpr)
{
	sstream << "(";

	bool	isFirstExpr(true);

	for (unsigned i = 0; i < parenListExpr->getNumExprs(); i++)
	{
		if (isFirstExpr)
			isFirstExpr	= false;
		else
			sstream << ", ";

		buildExpression(owningClass, sstream, parenListExpr->getExpr(i));
	}

	sstream << ")";

	return sstream;
}
 
void TreeParserVisitor::buildGenericSelectionExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::GenericSelectionExpr * genericSelectionExpr)
{
	// Future growth for this C-mostly expression.
}

std::stringstream & TreeParserVisitor::buildGenericSelectionExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::GenericSelectionExpr * genericSelectionExpr)
{
	// Future growth for this C-mostly expression.

	return sstream;
}

void TreeParserVisitor::buildExtVectorElementExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::ExtVectorElementExpr * extVectorElementExpr)
{
	// Future growth for this language extension expression.
}

std::stringstream & TreeParserVisitor::buildExtVectorElementExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::ExtVectorElementExpr * extVectorElementExpr)
{
	// Future growth for this language extension expression.

	return sstream;
}

void TreeParserVisitor::buildBlockExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::BlockExpr * blockExpr)
{
	// Future growth for this language extension expression.
}

std::stringstream & TreeParserVisitor::buildBlockExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::BlockExpr * blockExpr)
{
	// Future growth for this language extension expression.

	return sstream;
}

void TreeParserVisitor::buildAsTypeExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::AsTypeExpr * asTypeExpr)
{
	// Future growth for this OpenCL language extension expression.
}
 
std::stringstream & TreeParserVisitor::buildAsTypeExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::AsTypeExpr * asTypeExpr)
{
	// Future growth for this OpenCL language extension expression.

	return sstream;
}
 
void TreeParserVisitor::buildPseudoObjectExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::PseudoObjectExpr * pseudoObjectExpr)
{
	// Future growth for this intermediate evaluation expression.
}

std::stringstream & TreeParserVisitor::buildPseudoObjectExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::PseudoObjectExpr * pseudoObjectExpr)
{
	// Future growth for this intermediate evaluation expression.

	return sstream;
}

void TreeParserVisitor::buildAtomicExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::shared_ptr<OperationImpl> function,
  std::shared_ptr<UML::Interactions::Interaction> fragment,
  const clang::AtomicExpr * atomicExpr)
{
	// Future growth for these builtin atomic functions.
}

std::stringstream & TreeParserVisitor::buildAtomicExpr(std::shared_ptr<UML::StructuredClassifiers::Class> owningClass,
  std::stringstream & sstream,
  const clang::AtomicExpr * atomicExpr)
{
	// Future growth for these builtin atomic functions.

	return sstream;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Function Parsiong
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
