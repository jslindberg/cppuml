// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 
// Program:  PlantUML-Generation Plugin
// File:     Generalization diagram output letter definitions
// Date:     19 April 2026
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

#include "PlantUMLGeneralizationLetter.h"

#include "NameIdentity.h"
#include "PlantUMLHelpers.h"
#include "UMLConfig.h"
#include "UMLExporter.h"
#include "UtilityFunctions.h"

#include <Class.h>
#include <Comment.h>
#include <CommonStructureEnumerations.h>
#include <Generalization.h>
#include <Operation.h>
#include <Package.h>
#include <Property.h>

#include <llvm/Support/Debug.h>			// for LLVM_DEBUG
#include <llvm/Support/raw_ostream.h>		// for raw_ostream, dbgs

#include <fstream>
#include <iostream>
#include <queue>

#define DEBUG_TYPE "UMLExporter"

namespace
{
static const std::string	interfaceString("interface");
static const std::string	abstractString("abstract");
static const std::string	classString("class");
static const std::string	generalizationString(" -up-|> ");
static const std::string	realizationString(" .up.|> ");

static void writeOutput(const std::string & filename, const std::stringstream & umlString)
{
	if (filename == "-")
	{
		std::cout << umlString.str();
		return;
	}

	std::ofstream outFile(filename);

	if (outFile.is_open() && outFile.good())
	{
		outFile << umlString.str();

		if (outFile.bad())
			llvm::errs() << "Error encountered writing output to " << filename << ".\n";
	}
	else
		llvm::errs() << "Unable to open " << filename << " for writing.\n";
}
}

PlantUMLGeneralizationLetter::PlantUMLGeneralizationLetter(const UMLExportContext & context,
  const LetterSpec & spec,
  const PlantUMLTextHelpers & textHelpers,
  const PlantUMLCommentWriter & commentWriter,
  const PlantUMLRelationshipWriter & relationshipWriter,
  const PlantUMLClassNodeWriter & classNodeWriter) :
	m_context(context),
	m_spec(spec),
	m_textHelpers(textHelpers),
	m_commentWriter(commentWriter),
	m_relationshipWriter(relationshipWriter),
	m_classNodeWriter(classNodeWriter)
{
}

void PlantUMLGeneralizationLetter::writeUML(void) const
{
	std::set<std::shared_ptr<UML::StructuredClassifiers::Class>> classes;

	switch (getMode())
	{
	case GeneralizationMode::Ancestor:
		gatherAncestors(classes);
		break;
	case GeneralizationMode::Descendant:
		gatherDescendants(classes);
		break;
	case GeneralizationMode::ParentChild:
		gatherAncestors(classes);
		gatherDescendants(classes);
		break;
	}

	std::stringstream umlString;
	std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>>	unusedDrawnClasses;
	std::stringstream							outClasses;
	std::stringstream							outGeneralizations;
	std::stringstream							outComments;
	std::set<std::shared_ptr<const UML::Packages::Package>>			drawnNamespaces;
	std::set<std::string>							unusedWrittenGeneralizations;
	std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>>	drawnComments;

	umlString << m_textHelpers.openDiagram();
	unusedDrawnClasses.insert(classes.begin(), classes.end());

	for (const std::shared_ptr<const UML::StructuredClassifiers::Class> c : classes)
	{
		const std::set<ConfigFlags> &						localFlags(m_context.config.getLocalFlags(c));
		std::string								indent;
		std::string								packageClose;
		std::string								attributes;
		std::string								operations;
		std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>>	attrTypes;
		std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>>	opTypes;
		bool									isConcrete(false);

		if (isPureVirtual(c))
			std::tie(indent, packageClose) = m_classNodeWriter.generateClass(m_context.config, localFlags, c, interfaceString, outClasses);
		else if (isAbstract(c))
			std::tie(indent, packageClose) = m_classNodeWriter.generateClass(m_context.config, localFlags, c, abstractString, outClasses);
		else
		{
			std::tie(indent, packageClose) = m_classNodeWriter.generateClass(m_context.config, localFlags, c, classString, outClasses);
			isConcrete = true;
		}

		for (const std::shared_ptr<const UML::Classification::Property> a : c->getOwnedAttributeRedefined())
			if (a->getVisibility() == UML::CommonStructure::PUBLIC || m_context.config.isPublicOnly(c, localFlags))
			{
				std::string typeString;
				std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>> ignoredTypes;

				if (a->getType())
				{
					std::tie(typeString, ignoredTypes) = m_textHelpers.rebuildTypeString(a->getType(), true, true, true);
					typeString = " : " + typeString;
				}

				attributes += indent + "\t{field} " + m_textHelpers.getVisibilityString(a->getVisibility()) +
				  a->getName() + typeString + "\n";
			}

		for (const std::shared_ptr<const UML::Classification::Operation> o : c->getOwnedOperation())
			if (o->getVisibility() == UML::CommonStructure::PUBLIC || !m_context.config.isPublicOnly(c, localFlags))
			{
				std::shared_ptr<UML::CommonStructure::NamedElement> emptyElement;
				std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>> allTypeNames;
				operations += indent + "\t{method} " + m_textHelpers.getVisibilityString(o->getVisibility()) +
				  m_textHelpers.buildOperationSignature(o, allTypeNames, false, false,
				  m_context.config.isOperationTemplates(emptyElement, localFlags),
				  m_context.config.isOperationParameters(emptyElement, localFlags),
				  m_context.config.isOperationNames(emptyElement, localFlags),
				  m_context.config.isOperationQualifyParameters(emptyElement, localFlags), true) + "\n";
			}

		outClasses <<
		  (m_context.config.isNoAttributeBlock(c, localFlags) ? "" : attributes) <<
		  (operations.empty() ? "" : (indent + "--\n")) <<
		  (m_context.config.isNoOperationBlock(c, localFlags) ? "" : operations) <<
		  indent << "}\n" <<
		  packageClose;

		for (const std::shared_ptr<const UML::Classification::Generalization> generalization : c->getGeneralization())
		{
			std::shared_ptr<UML::StructuredClassifiers::Class> generalClass
			  (std::dynamic_pointer_cast<UML::StructuredClassifiers::Class>(generalization->getGeneral()));

			if (!generalClass || classes.find(generalClass) == classes.end())
				continue;

			bool generalIsConcrete(isPureVirtual(generalClass) || isAbstract(generalClass));
			if (isConcrete && generalIsConcrete)
				m_relationshipWriter.addAssociation(m_context.config, c, generalClass, unusedDrawnClasses, outClasses,
				  outGeneralizations, realizationString, unusedWrittenGeneralizations,
				  m_textHelpers.makeAssociationStereotypeString(generalization,
				  m_context.config.isGeneralizationVisibility(localFlags)));
			else
				m_relationshipWriter.addAssociation(m_context.config, c, generalClass, unusedDrawnClasses, outClasses,
				  outGeneralizations, generalizationString, unusedWrittenGeneralizations,
				  m_textHelpers.makeAssociationStereotypeString(generalization,
				  m_context.config.isGeneralizationVisibility(localFlags)));
		}

		if (m_context.config.isDrawComments(c, localFlags) && drawnComments.insert(c).second)
		{
			m_commentWriter.addClassComments(c->getOwnedComment(), m_context.config.isDrawLocationComments(c, localFlags),
			  buildAlias(c), outComments);
			m_commentWriter.addTypedefComments(c, m_context.config.isDrawTypedefComments(c, localFlags), buildAlias(c),
			  outComments);
			m_commentWriter.addStereotypeComments(c, buildAlias(c), outComments);
		}

		if (m_context.config.isDrawPackages(c, localFlags))
			for (std::shared_ptr<const UML::CommonStructure::Element> owner = c->getOwner();
			  owner;
			  owner = owner->getOwner())
				if (std::shared_ptr<const UML::Packages::Package> package =
				  std::dynamic_pointer_cast<const UML::Packages::Package>(owner);
				  package && !package->getName().empty() && !drawnNamespaces.contains(package))
				{
					drawnNamespaces.insert(package);

					std::stringstream ownerName;
					ownerName << "\"" << buildAlias(package) << "\"";
					m_commentWriter.addClassComments(package->getOwnedComment(),
					  m_context.config.isDrawLocationComments(package, localFlags), ownerName.str(), outComments);
				}
	}

	umlString <<
	  "\n" <<
	  outClasses.str() <<
	  "\n' ---- Generalizations ===========================\n" <<
	  outGeneralizations.str() <<
	  "\n' ---- Comments ==================================\n" <<
	  outComments.str() <<
	  "\n" <<
	  m_textHelpers.closeDiagram();

	writeOutput(m_spec.filename, umlString);
}

void PlantUMLGeneralizationLetter::gatherAncestors
  (std::set<std::shared_ptr<UML::StructuredClassifiers::Class>> & ancestors) const
{
	std::queue<std::shared_ptr<UML::StructuredClassifiers::Class>> pendingClasses;

	for (const std::shared_ptr<UML::StructuredClassifiers::Class> c : m_context.classes)
	{
		if (!c)
			continue;

		if (m_context.config.isDrawNamedElement(c, m_spec.selectedClasses, m_context.config.getLocalFlags(c)))
			pendingClasses.push(c);
	}

	while (!pendingClasses.empty())
	{
		std::shared_ptr<UML::StructuredClassifiers::Class> c(pendingClasses.front());
		pendingClasses.pop();
		ancestors.insert(c);

		for (const std::shared_ptr<UML::Classification::Generalization> generalization : c->getGeneralization())
			if (std::shared_ptr<UML::StructuredClassifiers::Class> generalClass =
			  std::dynamic_pointer_cast<UML::StructuredClassifiers::Class>(generalization->getGeneral()))
				pendingClasses.push(generalClass);
	}
}

void PlantUMLGeneralizationLetter::gatherDescendants
  (std::set<std::shared_ptr<UML::StructuredClassifiers::Class>> & descendants) const
{
	std::queue<std::shared_ptr<UML::StructuredClassifiers::Class>> pendingClasses;

	for (const std::shared_ptr<UML::StructuredClassifiers::Class> c : m_context.classes)
	{
		if (!c)
			continue;

		if (m_context.config.isDrawNamedElement(c, m_spec.selectedClasses, m_context.config.getLocalFlags(c)))
			pendingClasses.push(c);
	}

	while (!pendingClasses.empty())
	{
		std::shared_ptr<UML::StructuredClassifiers::Class> c(pendingClasses.front());
		pendingClasses.pop();
		descendants.insert(c);

		for (const std::shared_ptr<UML::StructuredClassifiers::Class> d : m_context.classes)
			for (const std::shared_ptr<UML::Classification::Generalization> generalization : d->getGeneralization())
				if (std::shared_ptr<UML::StructuredClassifiers::Class> generalClass =
				  std::dynamic_pointer_cast<UML::StructuredClassifiers::Class>(generalization->getGeneral());
				  generalClass == c)
				{
					pendingClasses.push(d);
					break;
				}
	}
}

PlantUMLGeneralizationLetter::GeneralizationMode PlantUMLGeneralizationLetter::getMode(void) const
{
	switch (m_spec.kind)
	{
	case LetterKind::Ancestor:
		return GeneralizationMode::Ancestor;
	case LetterKind::Descendant:
		return GeneralizationMode::Descendant;
	case LetterKind::ParentChild:
	default:
		return GeneralizationMode::ParentChild;
	}
}
