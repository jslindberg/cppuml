// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 
// Program:  PlantUML-Generation Plugin
// File:     Parser for gcc tree objects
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

#include "TreeParser.h"
#include "TreeParserClass.h"
#include "TreeParserComments.h"
#include "TreeParserOperation.h"
#include "TreeParserStatement.h"
#include "TreeParserType.h"
#include "TreeParserTypes.h"
#include "NameIdentity.h"
#include "OperationIdentity.h"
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
#include <Dependency.h>
#include <Operation.h>
#include <Stereotype.h>
#include <Interaction.h>
#include <Lifeline.h>
#include <BehaviorExecutionSpecification.h>

#include <llvm/Support/Debug.h>			// for LLVM_DEBUG

#include <clang/AST/Comment.h>			// for RawComment, comments::FullComment
#include <clang/AST/RawCommentList.h>		// for RawCommentList, RawComment
#include <clang/Basic/SourceManager.h>		// for SourceManager, FileID
#include <clang/Lex/Preprocessor.h>		// for Preprocessor
#include <clang/AST/ASTContext.h>		// for ASTContext, LangOptions
#include <clang/AST/Stmt.h>			// for Stmt
#include <clang/AST/StmtCXX.h>			// for CXXTryStmt, CXXCatchStmt, etc.

#include <iostream>
#include <sstream>
#include <algorithm>
#include <iterator>
#include <cstdlib>
#include <limits>
#include <cassert>
#include <cstring>
#include <tuple>

#define DEBUG_TYPE "TreeParserVisitor"

using namespace TreeParserClass;
using namespace TreeParserComments;
using namespace TreeParserOperation;
using namespace TreeParserStatement;
using namespace TreeParserType;

TreeParserVisitor::TreeParserVisitor(UMLConfig & config) : m_config(config)
{
	//
	// Ensure that the global namespace is the first one in the list of namespaces.
	//
	std::shared_ptr<PackageImpl>		newPackage(std::make_shared<PackageImpl>());
	std::vector<std::string>		nameParts;
	std::shared_ptr<NamespaceRecord>	namespaceRecord(std::make_shared<NamespaceRecord>(NamespaceRecord{
	  "",
	  nameParts,
	  newPackage
	}));
	indexNamespaceRecord(namespaceRecord);
	newPackage->setName("");

	std::shared_ptr<UML::CommonStructure::Comment>	locationComment(std::make_shared<UML::CommonStructure::Comment>());

	std::stringstream		ss;

	ss << COMMENT_START << "\n" << "  <Global>";

	locationComment->setBody(ss.str());
	newPackage->addOwnedComment(locationComment);
	locationComment->addAnnotatedElement(newPackage);
}

void TreeParserVisitor::indexNamespaceRecord(std::shared_ptr<NamespaceRecord> namespaceRecord)
{
	if (!namespaceRecord)
		return;

	if (auto found = m_namespacesByQualifiedName.find(namespaceRecord->fullyQualifiedName);
	  found != m_namespacesByQualifiedName.end())
	{
		assert(found->second == namespaceRecord &&
		  "Attempted to index a second NamespaceRecord for the same fully qualified name.");
		return;
	}

	m_namespaces.push_back(namespaceRecord);
	m_namespacesByQualifiedName[namespaceRecord->fullyQualifiedName] = namespaceRecord;
}

void TreeParserVisitor::indexClassRecord(std::shared_ptr<ClassRecord> classRecord)
{
	if (!classRecord)
		return;

	if (auto found = m_classesByQualifiedName.find(classRecord->fullyQualifiedName);
	  found != m_classesByQualifiedName.end())
	{
		assert(found->second == classRecord &&
		  "Attempted to index a second ClassRecord for the same fully qualified name.");
		return;
	}

	m_classList.push_back(classRecord);
	m_classesByQualifiedName[classRecord->fullyQualifiedName] = classRecord;
}

void TreeParserVisitor::setContext(clang::ASTContext * context)
{
	m_context	= context;
}

void TreeParserVisitor::setPreprocessor(clang::Preprocessor * preprocessor)
{
	m_preprocessor	= preprocessor;
}

void TreeParserVisitor::setDiagnosticsEngine(clang::DiagnosticsEngine * de)
{
	m_diagnosticsEngine	= de;
	m_warningDiagnostic	= de->getCustomDiagID(clang::DiagnosticsEngine::Warning, "AST Parsing warning:  %0");
	m_errorDiagnostic	= de->getCustomDiagID(clang::DiagnosticsEngine::Warning, "AST Parsing error:  %0");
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
			std::shared_ptr<NamespaceRecord>	namespaceRecord(std::make_shared<NamespaceRecord>(NamespaceRecord{
			  intermediateName.str(),
			  nameParts,
			  newPackage
			}));

			indexNamespaceRecord(namespaceRecord);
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

		std::shared_ptr<ClassRecord>	intermediateRecord(findClass(intermediateFQN.str()));
		std::shared_ptr<PackageImpl>
		  containingNS(std::dynamic_pointer_cast<PackageImpl>(findContainingNamespace(intermediateRecord->nameParts)));

		assert(containingNS && "Unable to find namespace for despite having just done that.");

		if (intermediateRecord->node)
			parentClass = intermediateRecord->node;
		else
		{
			std::shared_ptr<ClassImpl> newClass(std::make_shared<ClassImpl>());

			assert(!intermediateRecord->node || intermediateRecord->node == newClass);
			intermediateRecord->node = newClass;
			parentClass = newClass;
			newClass->setName(intermediateRecord->nameParts.back());
		}

		if (!parentClass->getOwner())
		{
			std::shared_ptr<ClassImpl> parentClassImpl(std::dynamic_pointer_cast<ClassImpl>(parentClass));

			assert(parentClassImpl && "Expected ClassImpl when materializing containing class.");

			parentClassImpl->setOwner(containingNS);
			parentClassImpl->setNamespaceKW(containingNS);
			containingNS->addOwnedType(parentClassImpl);
		}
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
	auto found(m_namespacesByQualifiedName.find(fullyQualifiedName));

	if (found != m_namespacesByQualifiedName.end())
		return found->second->node;

	return std::shared_ptr<UML::CommonStructure::Namespace>();
}

std::shared_ptr<UML::Packages::Package> TreeParserVisitor::getGlobalNamespace(void)
{
	return std::dynamic_pointer_cast<UML::Packages::Package>(m_namespaces[0]->node);
}

std::shared_ptr<UML::Packages::Package> TreeParserVisitor::getGlobalNamespace(void) const
{
	return std::dynamic_pointer_cast<UML::Packages::Package>(m_namespaces[0]->node);
}

std::shared_ptr<UML::Packages::Package>
  TreeParserVisitor::ensureNamespaceChain(const std::vector<std::string> & nameParts,
  const clang::FullSourceLoc & location)
{
	std::shared_ptr<PackageImpl>	parentNamespace(std::dynamic_pointer_cast<PackageImpl>(getGlobalNamespace()));

	for (std::vector<std::string>::size_type namePartIndex = 0; namePartIndex < nameParts.size(); ++namePartIndex)
	{
		std::stringstream		qualifiedName;
		std::string			separator;

		for (std::vector<std::string>::size_type i = 0; i <= namePartIndex; ++i)
		{
			qualifiedName << separator << nameParts[i];
			separator	= "::";
		}

		std::shared_ptr<PackageImpl>
		  existingPackage(std::dynamic_pointer_cast<PackageImpl>(findNamespace(qualifiedName.str())));

		if (existingPackage)
		{
			parentNamespace	= existingPackage;
			continue;
		}

		std::shared_ptr<PackageImpl>	newPackage(std::make_shared<PackageImpl>());
		std::vector<std::string>	qualifiedParts(nameParts.begin(), nameParts.begin() + namePartIndex + 1);
		std::shared_ptr<NamespaceRecord>	namespaceRecord(std::make_shared<NamespaceRecord>(NamespaceRecord{
		  qualifiedName.str(),
		  qualifiedParts,
		  newPackage
		}));

		indexNamespaceRecord(namespaceRecord);
		newPackage->setName(nameParts[namePartIndex]);
		newPackage->setNestingPackage(parentNamespace);
		newPackage->setOwner(parentNamespace);
		parentNamespace->addNestedPackage(newPackage);
		(void )appendLocationCommentOnce(m_config, newPackage, location, "");

		parentNamespace	= newPackage;
	}

	return parentNamespace;
}

// Type references in a later method definition can be reached while visiting its earlier declaration.
// Establish only the scopes identified by Clang; do not infer namespaces/classes from unvisited name parts.
void TreeParserVisitor::ensureDeclarationContext(const clang::DeclContext * context)
{
	if (!context || context->isTranslationUnit())
		return;

	if (const clang::NamespaceDecl * declaration = clang::dyn_cast<clang::NamespaceDecl>(context))
	{
		ensureNamespaceChain(buildNameStringVector(getPseudoQualifiedName(declaration)),
		  m_context->getFullLoc(declaration->getBeginLoc()));

		return;
	}

	ensureDeclarationContext(context->getParent());

	if (const clang::CXXRecordDecl * declaration = clang::dyn_cast<clang::CXXRecordDecl>(context))
	{
		std::shared_ptr<ClassRecord>	record(findClass(getRecordIdentity(m_recordOrdinals, declaration)));

		if (!record->node)
		{
			std::shared_ptr<ClassImpl>	newClass(std::make_shared<ClassImpl>());

			newClass->setName(record->nameParts.back());
			record->node	= newClass;
		}

		// This is an ownership placeholder, not a visited definition or evidence of usable analysis content.
		initializeClassOwnership(record->node, record->nameParts, this);
	}
}

std::shared_ptr<DummyEndpointRecord> TreeParserVisitor::findDummyClass(const clang::CXXRecordDecl * dummyClass,
  const std::string & fullyQualifiedName)
{
	if (auto found = m_dummyEndpointsByQualifiedName.find(fullyQualifiedName);
	  found != m_dummyEndpointsByQualifiedName.end())
		return found->second;

	m_dummyEndpoints.emplace_back
	  (std::make_shared<DummyEndpointRecord>(DummyEndpointRecord{
	    fullyQualifiedName,
	    std::make_shared<UML::Interactions::Interaction>()
	  }));
	m_dummyEndpointsByQualifiedName[fullyQualifiedName] = m_dummyEndpoints.back();

	std::shared_ptr<UML::Interactions::Interaction> &	endpointInteraction(m_dummyEndpoints.back()->interaction);
	std::shared_ptr<UML::Interactions::Lifeline>		lifeline(new UML::Interactions::Lifeline);

	if (dummyClass)
	{
		addTemplateParameters(endpointInteraction, dummyClass->getDescribedClassTemplate(), this);
		addTemplateArguments(endpointInteraction, getClassTemplateArguments(dummyClass), this);
	}

	endpointInteraction->setName(fullyQualifiedName);
	//
	// Dummy endpoints own their receiver Lifelines without an execution specification.
	// The exporter resolves the target class through Lifeline::interaction.
	//
	endpointInteraction->addLifeline(lifeline);
	endpointInteraction->addCovered(lifeline);
	lifeline->setInteraction(endpointInteraction);
	lifeline->addCoveredBy(endpointInteraction);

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
		UMLConfig & config(m_config);

		m_commentedFiles.insert(m_context->getFullLoc(declaration->getBeginLoc()).getFileID());

			for (const std::pair<unsigned, clang::RawComment *> & comment : *rcl)
			{
				clang::RawComment *	rc(comment.second);

				if (rc && !rc->isInvalid())
				{
					clang::SourceRange	rawRange(rc->getSourceRange());
					clang::FullSourceLoc	fullLocation(m_context->getFullLoc(rawRange.getBegin()));
					clang::FullSourceLoc	endLocation(m_context->getFullLoc(rawRange.getEnd()));

					LLVM_DEBUG({llvm::dbgs() << "\tRaw Comment A (" << comment.first << " = " <<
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
					  "):  " << rc->getRawText(localContext.getSourceManager()).str();});

					recordComment
					  (m_config, fullLocation.getFileEntryRef() ? fullLocation.getFileEntryRef()->getName().str():"<unspecified>",
					  fullLocation.getSpellingLineNumber(),
					  fullLocation.getSpellingColumnNumber(),
					  endLocation.getSpellingLineNumber(),
					  endLocation.getSpellingColumnNumber(),
					  rc->getRawText(localContext.getSourceManager()).str());
					config.extractLocalFlags
					  (fullLocation.getFileEntryRef() ? fullLocation.getFileEntryRef()->getName().str():"<unspecified>",
					  fullLocation.getSpellingLineNumber(),
					  fullLocation.getSpellingColumnNumber(),
					  endLocation.getSpellingLineNumber(),
					  endLocation.getSpellingColumnNumber(),
					  rc->getRawText(localContext.getSourceManager()).str());
				}
			}
	}

	//
	// None of these three approaches ever returns a complete comment.
	// Retaining for instructional purposes.
	//
#if (0)
	LLVM_DEBUG({llvm::dbgs() << "\t            -----------------------------------------------------------------------------";});
	clang::RawComment * rc(localContext.getRawCommentForDeclNoCache(declaration));
	if (rc)
	{
		LLVM_DEBUG({llvm::dbgs() << "\tNamespace Comment:  " << rc->getBriefText(localContext);});
		LLVM_DEBUG({llvm::dbgs() << "\tNamespace Comment:  " << rc->getRawText(localContext.getSourceManager()).str();});
	}
	LLVM_DEBUG({llvm::dbgs() << "\t            -----------------------------------------------------------------------------";});

	LLVM_DEBUG({llvm::dbgs() << "\t" << localContext.DeclRawComments.size() << " Raw Comments";});
	for (const llvm::detail::DenseMapPair<const clang::Decl*, const clang::RawComment*> & rcPair : localContext.DeclRawComments)
	{
		LLVM_DEBUG({llvm::dbgs() << "\tRaw Comment B:  " << rcPair.second->getRawText(localContext.getSourceManager()).str();});
	}
	LLVM_DEBUG({llvm::dbgs() << "\t            -----------------------------------------------------------------------------";});

	LLVM_DEBUG({llvm::dbgs() << "\t" << localContext.ParsedComments.size() << " Full Comments";});
	for (const llvm::detail::DenseMapPair<const clang::Decl *, clang::comments::FullComment *> & fcPair :
	  localContext.ParsedComments)
	{
		LLVM_DEBUG({llvm::dbgs() << "\tFull Comment:  " << fcPair.second;});
	}
	LLVM_DEBUG({llvm::dbgs() << "\t            =============================================================================";});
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
	clang::FullSourceLoc	fullLocation(m_context->getFullLoc(declaration->getBeginLoc()));

	LLVM_DEBUG({llvm::dbgs() << "Namespace " << name << " is " << fullyQualifiedName;});

	std::shared_ptr<PackageImpl> existingPackage(dynamic_pointer_cast<PackageImpl>(findNamespace(fullyQualifiedName)));

	if (existingPackage)
	{
		if (!declaration->isNested())
			(void )appendLocationCommentOnce(m_config, existingPackage, fullLocation, "");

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

	std::vector<std::string>	nameParts(buildNameStringVector(fullyQualifiedName));
	std::shared_ptr<UML::Packages::Package>	newPackage(ensureNamespaceChain(nameParts, fullLocation));

	assert(newPackage && newPackage->getName() == name && "Containing namespace not found.");
	(void )appendLocationCommentOnce(m_config, newPackage, fullLocation, "");

	// put the newClass stuff from collectClassesAndNS in the VisitCXXRecordDecl function

	return true;
}

void TreeParserVisitor::listNamespaces(void) const
{
	if (m_namespaces.empty())
		return;

	LLVM_DEBUG( \
	{ \
		for (const std::shared_ptr<NamespaceRecord> p : m_namespaces) \
		{ \
			std::shared_ptr<UML::CommonStructure::Comment>	comment(getLocationComment(p->node)); \
			\
			llvm::dbgs() << "Namespace:  " << p->node->getName() << "\n" << \
			  (comment ? comment->getBody() : ""); \
		} \
		\
		llvm::dbgs() << ""; \
		\
		listNamespaces(m_namespaces[0]->node, 0); \
	});
}

void TreeParserVisitor::listNamespaces(std::shared_ptr<const UML::CommonStructure::Namespace> package, unsigned indents) const
{
	std::stringstream	indentation;

	for (int i = 0; i < indents; i++)
		indentation << "\t";

	std::shared_ptr<UML::CommonStructure::Comment>	comment(getLocationComment(package));

	LLVM_DEBUG({llvm::dbgs() << indentation.str() << "Namespace:  " << package->getName() << "\n" <<
	  (comment ? comment->getBody() : "");});

	for (std::shared_ptr<const UML::CommonStructure::NamedElement> p : package->getOwnedMember())
		if (std::shared_ptr<const UML::CommonStructure::Namespace> ns =
		  std::dynamic_pointer_cast<const UML::CommonStructure::Namespace>(p))
			listNamespaces(ns, indents + 1);
}

std::vector<std::shared_ptr<UML::CommonStructure::Namespace>> TreeParserVisitor::getNamespaces(void) const
{
	std::vector<std::shared_ptr<UML::CommonStructure::Namespace>>	namespaces;
	std::set<std::string>						seenQualifiedNames;

	namespaces.reserve(m_namespaces.size());

	for (const std::shared_ptr<NamespaceRecord> ns : m_namespaces)
	{
		if (!ns || !ns->node)
			continue;

		if (!seenQualifiedNames.insert(ns->fullyQualifiedName).second)
			continue;

		namespaces.emplace_back(ns->node);
	}

	return namespaces;
}

std::vector<std::shared_ptr<UML::StructuredClassifiers::Class>> TreeParserVisitor::getClasses(void) const
{
	std::vector<std::shared_ptr<UML::StructuredClassifiers::Class>>	classes;
	std::set<std::string>						seenQualifiedNames;

	classes.reserve(m_classList.size());

	for (const std::shared_ptr<ClassRecord> c : m_classList)
	{
		if (!c->node)
		{
			LLVM_DEBUG({llvm::dbgs() << "NULL CLASS FOUND:  " << c->fullyQualifiedName;});
			continue;
		}

		if (c->suppressExport)
			continue;

		if (!seenQualifiedNames.insert(c->fullyQualifiedName).second)
			continue;

		classes.emplace_back(c->node);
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
	std::string	fullyQualifiedName(getRecordIdentity(recordOrdinals(), declaration));

	if (name.empty())
	{
		if (declaration->isAnonymousStructOrUnion() && declaration->getTypedefNameForAnonDecl())
		{
			name	= declaration->getTypedefNameForAnonDecl()->getNameAsString();
		}
		else
			name	= fullyQualifiedName;

		std::size_t qLoc(name.rfind("::"));

		if (qLoc != std::string::npos)
			name	= name.substr(qLoc + 2);
	}

	std::shared_ptr<ClassRecord>	classRecord(findClass(fullyQualifiedName));

	if (declaration->isCompleteDefinition())
		m_virtualCalls.observeClass(*declaration);

	if (clang::isa<clang::ClassTemplateSpecializationDecl>(declaration))
		classRecord->suppressExport = true;

	LLVM_DEBUG({llvm::dbgs() << "Class " << name << " is " << fullyQualifiedName;});

#if (0)	// Full Location Example
	clang::FullSourceLoc		fullLocation(m_context->getFullLoc(declaration->getBeginLoc()));

	if (fullLocation.isValid())
//		llvm::outs() << "Found declaration of " << getPseudoQualifiedName(declaration) << " at " <<
		LLVM_DEBUG({llvm::dbgs() << "Found declaration of " << getPseudoQualifiedName(declaration).data() << " at " <<
		  ((fullLocation.getFileEntry() && fullLocation.getFileEntry()->getDir()) ? 
		    fullLocation.getFileEntry()->getDir()->getName().data() : "<unspecified>") << "/" <<
		  (fullLocation.getFileEntry() ? fullLocation.getFileEntry()->getName().data() : "<unspecified>") << ":" <<
		  fullLocation.getSpellingLineNumber() << ":" <<
		  fullLocation.getSpellingColumnNumber() << " (" <<
		  fullLocation.getLineNumber() << ":" <<
		  fullLocation.getColumnNumber() << ")\n";});
#endif

	const clang::FullSourceLoc &	beginLocation(m_context->getFullLoc(declaration->getBeginLoc()));
	const clang::FullSourceLoc &	endLocation(m_context->getFullLoc(declaration->getEndLoc()));
	std::shared_ptr<ClassImpl>	newClass;

	if (!classRecord->node)
	{
		newClass			= std::make_shared<ClassImpl>();

		assert(!classRecord->node || classRecord->node == newClass);
		classRecord->node		= newClass;
		newClass->setName(name);

		//
		// Record the first location that we find in case all that we encounter for a class are forward
		// declarations.  Reset this location in the full initialization below if we do find the full
		// definition.
		//
		if (m_config.getLocation(newClass).filename.empty())
			m_config.recordLocation(newClass, beginLocation, endLocation);
	}
	else
		newClass	= classRecord->node;

	(void )appendLocationCommentOnce(m_config, newClass, m_context->getFullLoc(declaration->getBeginLoc()),
	  declaration->isCompleteDefinition() ? " [Full]" : "");

	if (const clang::ClassTemplateSpecializationDecl * specializationDecl =
	  clang::dyn_cast<clang::ClassTemplateSpecializationDecl>(declaration))
		if (const clang::ClassTemplateDecl * specializedTemplate = specializationDecl->getSpecializedTemplate())
		{
			std::shared_ptr<ClassRecord>
			  rootTemplateRecord(findClass(getRecordIdentity(recordOrdinals(), specializedTemplate->getTemplatedDecl())));

			if (rootTemplateRecord->node && rootTemplateRecord->node != newClass)
				(void )appendLocationCommentOnce(m_config, rootTemplateRecord->node,
				  m_context->getFullLoc(declaration->getBeginLoc()),
				  declaration->isCompleteDefinition() ? " [Full]" : "");
		}

	addHeaderComment(m_config, newClass, m_context->getFullLoc(declaration->getBeginLoc()));
	initializeClassOwnership(newClass, classRecord->nameParts, this);

	if (!declaration->isCompleteDefinition() || classRecord->fullyInitialized)
		return true;

	if (declaration->isUnion())
		newClass->addStereotype(std::make_shared<StereotypeUnion>());

	m_config.recordLocation(newClass, beginLocation, endLocation);
	addGeneralizations(newClass, declaration, this);
	addTemplateParameters(newClass, declaration->getDescribedClassTemplate(), this);
	addPendingFriends(classRecord);
	addFriends(newClass, declaration, this);
	addAttributes(newClass, declaration, this);
	addOperations(newClass, declaration, this);

	classRecord->fullyInitialized	= true;

	return true;
}

void TreeParserVisitor::resolveGeneralizations(void)
{
	for (std::tuple<std::string, std::shared_ptr<UML::Classification::Generalization>> & unresolved :
	  m_unresolvedGeneralizations)
		if (!std::get<1>(unresolved))
		{
			LLVM_DEBUG({llvm::dbgs() << std::get<0>(unresolved) <<
			  " is somehow part of a null generalization.";});
		}
		else
		{
			std::shared_ptr<ClassRecord>	c(findClass(std::get<0>(unresolved)));

			if (!c->node)
			{
				LLVM_DEBUG({llvm::dbgs() << std::get<0>(unresolved) << " is still unresolved?!?!";});
			}
			else
				std::get<1>(unresolved)->setGeneral(c->node);
		}

}

std::shared_ptr<ClassRecord> TreeParserVisitor::findClass(const std::string & fullyQualifiedName)
{
	if (auto found = m_classesByQualifiedName.find(fullyQualifiedName); found != m_classesByQualifiedName.end())
		return found->second;

	std::shared_ptr<ClassRecord>	classRecord(std::make_shared<ClassRecord>(ClassRecord{
	  fullyQualifiedName,
	  buildNameStringVector(fullyQualifiedName),
	  std::shared_ptr<ClassImpl>()
	}));
	indexClassRecord(classRecord);

	return classRecord;
}

std::shared_ptr<OperationImpl> TreeParserVisitor::findOperationByDecl(const clang::FunctionDecl * functionDecl) const
{
	if (!functionDecl)
		return std::shared_ptr<OperationImpl>();

	const clang::FunctionDecl * canonicalDecl(functionDecl->getCanonicalDecl());
	auto			found(m_operationsByCanonicalDecl.find(canonicalDecl));

	return found == m_operationsByCanonicalDecl.end() ? std::shared_ptr<OperationImpl>() : found->second;
}

std::shared_ptr<OperationImpl> TreeParserVisitor::findOperationBySignature(std::shared_ptr<ClassImpl> owningClass,
  const std::string & signatureKey) const
{
	if (!owningClass)
		return std::shared_ptr<OperationImpl>();

	auto	classOperations(m_operationsBySignature.find(owningClass.get()));

	if (classOperations == m_operationsBySignature.end())
		return std::shared_ptr<OperationImpl>();

	auto	found(classOperations->second.find(signatureKey));

	return found == classOperations->second.end() ? std::shared_ptr<OperationImpl>() : found->second;
}

std::shared_ptr<OperationImpl> TreeParserVisitor::findOperationBySignature(std::shared_ptr<ClassImpl> owningClass,
  const clang::FunctionDecl * functionDecl)
{
	if (!owningClass || !functionDecl)
		return std::shared_ptr<OperationImpl>();

	return findOperationBySignature(owningClass, buildFunctionDeclSignatureKey(*functionDecl, this));
}

namespace
{
std::shared_ptr<OperationImpl> findMatchingOperation(std::shared_ptr<ClassImpl> owningClass,
  const clang::FunctionDecl * functionDecl,
  TreeParserVisitor * treeParser)
{
	if (!owningClass || !functionDecl)
		return std::shared_ptr<OperationImpl>();

	for (const std::shared_ptr<UML::Classification::Operation> & operation : owningClass->getOwnedOperation())
		if (const std::shared_ptr<OperationImpl> operationImpl = std::dynamic_pointer_cast<OperationImpl>(operation))
			if (operationMatchesFunctionDecl(*operationImpl, *functionDecl, treeParser))
				return operationImpl;

	return std::shared_ptr<OperationImpl>();
}

UML::CommonStructure::VisibilityKind getVisibilityFromAccessSpecifier(clang::AccessSpecifier accessSpecifier)
{
	switch(accessSpecifier)
	{
	case clang::AS_public:
		return UML::CommonStructure::PUBLIC;
	case clang::AS_protected:
		return UML::CommonStructure::PROTECTED;
	case clang::AS_private:
		return UML::CommonStructure::PRIVATE;
	case clang::AS_none:
		return UML::CommonStructure::PACKAGE;
	}
}
}

std::shared_ptr<OperationImpl> TreeParserVisitor::findModeledMethod(const clang::CXXMethodDecl & method)
{
	if (auto operation = findOperationByDecl(&method))
		return operation;

	const std::string	ownerName(getRecordIdentity(recordOrdinals(), method.getParent()));
	const auto		owner(m_classesByQualifiedName.find(ownerName));

	if (owner == m_classesByQualifiedName.end())
		return {};

	if (auto operation = findOperationBySignature(owner->second->node, &method))
		return operation;

	return findMatchingOperation(owner->second->node, &method, this);
}

void TreeParserVisitor::indexOperationDecl(const clang::FunctionDecl * functionDecl,
  std::shared_ptr<OperationImpl> operation)
{
	if (!functionDecl || !operation)
		return;

	m_operationsByCanonicalDecl[functionDecl->getCanonicalDecl()]	= operation;

	if (std::shared_ptr<ClassImpl> owningClass =
	  std::dynamic_pointer_cast<ClassImpl>(operation->getClassKW()))
		m_operationsBySignature[owningClass.get()][buildOperationSignatureKey(*operation)]	= operation;
}

#if (0)
void TreeParserVisitor::addClassTuple(std::shared_ptr<ClassRecord> newClass)
{
	m_classList.push_back(newClass);
}
#endif

void TreeParserVisitor::addPendingFriends(std::shared_ptr<ClassRecord> oldFriend)
{
	auto	multimapRange(m_pendingFriends.equal_range(oldFriend->fullyQualifiedName));

	for (std::multimap<std::string, std::pair<std::shared_ptr<ClassImpl>, std::shared_ptr<UML::Packages::Stereotype>>>::iterator
	  i=multimapRange.first;
	  i!=multimapRange.second;
	  i++)
	{
		LLVM_DEBUG({llvm::dbgs() << "\t\tRestoring " << oldFriend->fullyQualifiedName << " as friend to " <<
		  i->second.first->getName();});
		addDependencyToClass(i->second.first, oldFriend->node, i->second.second);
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
  std::shared_ptr<UML::Classification::Generalization> generalization)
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
		std::string			signatureKey(buildFunctionDeclSignatureKey(*functionDecl, this));
		clang::CXXRecordDecl *		parentClassDecl(methodDecl->getParent());
		std::string			fullyQualifiedName(getRecordIdentity(recordOrdinals(), parentClassDecl));
		std::shared_ptr<ClassRecord>	parentClass(findClass(fullyQualifiedName));

		if (!parentClass->node)
		{
			methodClass = std::make_shared<ClassImpl>();

			assert(!parentClass->node || parentClass->node == methodClass);
			parentClass->node = methodClass;

			std::string className(parentClassDecl ? parentClassDecl->getNameAsString() : "");

			if (className.empty())
				className = parentClass->nameParts.empty() ? fullyQualifiedName : parentClass->nameParts.back();

			methodClass->setName(className);
		}
		else
			methodClass = parentClass->node;

		op		= findOperationByDecl(functionDecl);

		if (!op)
			op	= findOperationBySignature(methodClass, signatureKey);

		if (!op)
			op	= findMatchingOperation(methodClass, functionDecl, this);

		if (!op)
		{
			const bool isTemplatedMethod(functionDecl->getPrimaryTemplate() ||
			  functionDecl->getTemplatedKind() != clang::FunctionDecl::TK_NonTemplate);

			if ((!parentClass->fullyInitialized || !methodDecl->isOutOfLine()) && !isTemplatedMethod)
			{
				extractConfigurationFromComments(functionDecl);

				std::string functionName(buildFunctionIdentityName(*functionDecl));
				auto [resultType, resultTypeName, resultCardinality] =
				  buildType(functionDecl->getReturnType(), methodClass, this);

				op = buildOperation(functionName, resultType, methodClass, functionDecl, this);
				indexOperationDecl(functionDecl, op);

				op->setVisibility(getVisibilityFromAccessSpecifier(methodDecl->getAccess()));
				op->setLower(resultCardinality == "*" ? 0 : 1);
				op->setIsAbstract(methodDecl->isPureVirtual());
				op->setUpper
				  (resultCardinality == "*" ? std::numeric_limits<unsigned>::max() :
				  std::atoi(resultCardinality.c_str()));

				return true;
			}

			if (isTemplatedMethod)
				return true;

			clang::FullSourceLoc		fullLocation(m_context->getFullLoc(functionDecl->getBeginLoc()));

			reportWarning(fullLocation, __FUNCTION__, ":  ",
			  "No matching operation signature found for ", methodClass->getName(), "::",
			  signatureKey);

			return true;
		}
	}
	else
	{
		std::string		signatureKey(buildFunctionDeclSignatureKey(*functionDecl, this));
		std::shared_ptr<ClassRecord>		classRecord(findClass(UTILITY_CLASS_LABEL));

		if (!classRecord->node)
		{
			std::shared_ptr<ClassImpl>	newClass(std::make_shared<ClassImpl>());

			assert(!classRecord->node || classRecord->node == newClass);
			classRecord->node	= newClass;
			classRecord->node->setName(UTILITY_CLASS_LABEL);
		}

		methodClass	= classRecord->node;
		op		= findOperationByDecl(functionDecl);

		if (!op)
			op	= findOperationBySignature(methodClass, signatureKey);

		if (!op)
			op	= findMatchingOperation(methodClass, functionDecl, this);

		if (!op)
		{
			extractConfigurationFromComments(functionDecl);

			std::string	functionName(getPseudoQualifiedFunctionName(functionDecl));

			auto [resultType, resultTypeName, resultCardinality] = buildType(functionDecl->getReturnType(), methodClass,
			  this);

			op	= buildOperation(functionName, resultType, methodClass, functionDecl, this);
			indexOperationDecl(functionDecl, op);

			op->setVisibility(UML::CommonStructure::PUBLIC);
			op->setLower(resultCardinality == "*" ? 0 : 1);
			op->setIsAbstract(false);
			op->setUpper
			  (resultCardinality == "*" ? std::numeric_limits<unsigned>::max() : std::atoi(resultCardinality.c_str()));
		}
	}

	buildFunctionBody(methodClass, op, functionDecl, this);

	return true;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Function Parsiong
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void TreeParserVisitor::reserveVirtualCall(const TreeParserVirtualDispatch::Call & call,
  std::shared_ptr<UML::Interactions::InteractionFragment> scope, const clang::FullSourceLoc & location)
{
	m_virtualCalls.reserve(call, std::move(scope), location, *this);
}

void TreeParserVisitor::endTranslationUnit()
{
	m_virtualCalls.clearTranslationUnit();
	m_operationsByCanonicalDecl.clear();
	m_recordOrdinals = {};
	m_commentedFiles.clear();
	m_cachedIgnoredMacros.clear();
	m_config.analysisContext()->comments.clear();
	m_config.analysisContext()->rawComments.clear();
	m_context = nullptr;
	m_preprocessor = nullptr;
	m_diagnosticsEngine = nullptr;
}
