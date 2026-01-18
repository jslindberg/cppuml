// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 
// Program:  PlantUML-Generation Plugin
// File:     Parser for gcc tree objects
// Date:     20 July 2023
// Author:   J. S. Lindberg
// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 

#include "TreeParser.h"
#include "TreeParserClass.h"
#include "TreeParserComments.h"
#include "TreeParserOperation.h"
#include "TreeParserStatement.h"
#include "TreeParserType.h"
#include "TreeParserTypes.h"
#include "UMLConfig.h"
#include "UtilityFunctions.h"
#include "CPPStereotypes.h"
#include "UMLImplementations.h"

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

using namespace log4cxx;

static auto getLogger(const std::string & name) -> LoggerPtr
{
	static struct log4cxx_initializer
	{
		log4cxx_initializer()
		{
			log4cxx::LogManager::resetConfiguration();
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

	std::shared_ptr<UML::CommonStructure::Comment>	locationComment(std::make_shared<UML::CommonStructure::Comment>());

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

std::shared_ptr<DummyEndpointTuple> TreeParserVisitor::findDummyClass(const clang::CXXRecordDecl * dummyClass,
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
		addTemplateArguments(endpoint, getClassTemplateArguments(dummyClass), this);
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

bool TreeParserVisitor::isMacroCached(const std::string & name)
{
	return m_cachedIgnoredMacros.contains(name);
}

void TreeParserVisitor::cacheMacro(const std::string & name)
{
	m_cachedIgnoredMacros.insert(name);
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

	initializeClassOwnership(newClass, std::get<1>(*classTuple), this);

	if (declaration->isUnion())
		newClass->addStereotype(std::make_shared<StereotypeUnion>());

	UMLConfig().recordLocation(newClass, beginLocation, endLocation);
	addGeneralizations(newClass, declaration, this);
	addTemplateParameters(newClass, declaration->getDescribedClassTemplate());
	addPendingFriends(classTuple);
	addFriends(newClass, declaration, this);
	addAttributes(newClass, declaration, this);
	addOperations(newClass, declaration, this);

	return true;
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

std::shared_ptr<ClassTuple> TreeParserVisitor::findClass(const std::string & fullyQualifiedName)
{
	for (std::shared_ptr<ClassTuple> c : m_classList)
		if (std::get<0>(*c) == fullyQualifiedName)
			return c;

	std::shared_ptr<ClassTuple>	classTuple
	  (new ClassTuple(fullyQualifiedName, buildNameStringVector(fullyQualifiedName), std::shared_ptr<ClassImpl>()));
	m_classList.push_back(classTuple);

	return m_classList.back();
}

#if (0)
void TreeParserVisitor::addClasstuple(std::shared_ptr<ClassTuple> newClass)
{
	m_classList.push_back(newClass);
}
#endif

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

void TreeParserVisitor::insertPendingFriend(const std::string & friendClassName,
  std::shared_ptr<ClassImpl> newClass,
  std::shared_ptr<StereotypeFriend> friendStereotype)
{
	(void )m_pendingFriends.insert( { friendClassName, { newClass, friendStereotype } } );
}

void TreeParserVisitor::saveGeneralizationForLater(const std::string & baseClassName,
  std::shared_ptr<GeneralizationImpl> generalization)
{
	m_unresolvedGeneralizations.emplace_back(baseClassName, generalization);
}


////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Class Parsing
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Type Parsing
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Type Parsing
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

			auto [resultType, resultTypeName, resultCardinality] = buildType(functionDecl->getReturnType(), methodClass,
			  this);

			op	= buildOperation(functionName, resultType, methodClass, functionDecl, this);

			op->setVisibility(UML::CommonStructure::PUBLIC);
			op->setLower(resultCardinality == "*" ? 0 : 1);
			op->setIsAbstract(false);
			op->setUpper
			  (resultCardinality == "*" ? std::numeric_limits<unsigned>::max() : std::atoi(resultCardinality.c_str()));
		}
		else
			op	= std::dynamic_pointer_cast<OperationImpl>(*opIter);
	}

	buildFunctionBody(methodClass, op, functionDecl, this);

	return true;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Function Parsiong
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
