// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 
// Program:  PlantUML-Generation Plugin
// File:     Class diagram output letter definitions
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

#include "PlantUMLClassLetter.h"

#include "CPPStereotypes.h"
#include "NameIdentity.h"
#include "PlantUMLHelpers.h"
#include "UMLConfig.h"
#include "UMLExporter.h"
#include "UtilityFunctions.h"

#include <Class.h>
#include <Comment.h>
#include <CommonStructureEnumerations.h>
#include <Dependency.h>
#include <Generalization.h>
#include <Operation.h>
#include <Package.h>
#include <Property.h>
#include <Substitution.h>
#include <TemplateBinding.h>
#include <ValueSpecification.h>

#include <llvm/Support/Debug.h>			// for LLVM_DEBUG
#include <llvm/Support/raw_ostream.h>		// for raw_ostream, dbgs

#include <algorithm>
#include <fstream>
#include <iostream>

#define DEBUG_TYPE "UMLExporter"

namespace
{
static const std::string	interfaceString("interface");
static const std::string	abstractString("abstract");
static const std::string	classString("class");
static const std::string	generalizationString(" -up-|> ");
static const std::string	realizationString(" .up.|> ");
static const std::string	associationString(" --> ");
static const std::string	dependencyString(" ..> ");
static const std::string	nestedString(" +-- ");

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

PlantUMLClassLetter::PlantUMLClassLetter(const UMLExportContext & context,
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

void PlantUMLClassLetter::writeUML(void) const
{
	std::stringstream							umlString;
	std::stringstream							outClasses;
	std::stringstream							outAssociations;
	std::stringstream							outDependencies;
	std::stringstream							outNestedClassifiers;
	std::stringstream							outGeneralizations;
	std::stringstream							outComments;
	std::set<std::shared_ptr<const UML::StructuredClassifiers::Class>>	classesToDraw;
	std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>>	drawnClasses;
	std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>>	drawnComments;
	std::set<std::shared_ptr<const UML::Packages::Package>>			drawnNamespaces;
	std::set<std::string>							writtenGeneralizations;
	std::set<std::string>							writtenAssociations;
	std::set<std::string>							writtenNested;

	umlString << m_textHelpers.openDiagram();

	for (const std::shared_ptr<const UML::StructuredClassifiers::Class> c : m_context.classes)
	{
		if (!c)
		{
			LLVM_DEBUG({llvm::dbgs() << "Found NULL class\n"; });
			continue;
		}

		if (m_context.config.isDrawNamedElement(c, m_spec.selectedClasses, m_context.config.getLocalFlags(c)))
		{
			classesToDraw.insert(c);
			drawnClasses.insert(c);
		}
	}

	for (const std::shared_ptr<const UML::StructuredClassifiers::Class> c : classesToDraw)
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
		{
			LLVM_DEBUG({llvm::dbgs() << c->getName() << " is PURE VIRTUAL.\n"; });
			std::tie(indent, packageClose) = m_classNodeWriter.generateClass(m_context.config, localFlags, c, interfaceString, outClasses);
		}
		else if (isAbstract(c))
		{
			LLVM_DEBUG({llvm::dbgs() << c->getName() << " is ABSTRACT.\n"; });
			std::tie(indent, packageClose) = m_classNodeWriter.generateClass(m_context.config, localFlags, c, abstractString, outClasses);
		}
		else
		{
			LLVM_DEBUG({llvm::dbgs() << c->getName() << " is CONCRETE.\n"; });
			std::tie(indent, packageClose) = m_classNodeWriter.generateClass(m_context.config, localFlags, c, classString, outClasses);
			isConcrete = true;
		}

		std::tie(attributes, attrTypes) = createAttributeList(c, m_context.config.isWriteComplexTypes(c, localFlags),
		  m_context.config.isPublicOnly(c, localFlags), indent + "\t");
		std::tie(operations, opTypes) = createOperationList(c, indent + "\t", localFlags);

		outClasses <<
		  (m_context.config.isNoAttributeBlock(c, localFlags) ? "" : attributes) <<
		  (operations.empty() ? "" : (indent + "--\n")) <<
		  (m_context.config.isNoOperationBlock(c, localFlags) ? "" : operations) <<
		  indent << "}\n" <<
		  packageClose;

		if (!m_context.config.getDrawSTD())
		{
			removeNSClasses(attrTypes, "std");
			removeNSClasses(opTypes, "std");
		}
		if (!m_context.config.getDrawGNUCXX())
		{
			removeNSClasses(attrTypes, "__gnu_cxx");
			removeNSClasses(opTypes, "__gnu_cxx");
		}

		generateGeneralizations(c, isConcrete, m_context.config.isGeneralizationVisibility(localFlags),
		  drawnClasses, outClasses, outGeneralizations, writtenGeneralizations);
		generateBindingRealizations(attrTypes, drawnClasses, outClasses, outGeneralizations, writtenGeneralizations);

		for (const std::shared_ptr<const UML::Classification::Classifier> nc : c->getNestedClassifier())
			m_relationshipWriter.addAssociation(m_context.config, c, nc, drawnClasses, outClasses, outNestedClassifiers,
			  nestedString, writtenNested);

		for (const std::shared_ptr<const UML::CommonStructure::NamedElement> attrType : attrTypes)
		{
			std::stringstream stereotypes;
			std::string attrName(buildQualifiedName(attrType));

			for (const std::shared_ptr<const UML::CommonStructure::Dependency> dep : c->getClientDependency())
				for (const std::shared_ptr<const UML::CommonStructure::NamedElement> supplier : dep->getSupplier())
					if (attrName == buildQualifiedName(supplier))
					{
						stereotypes << m_textHelpers.makeAssociationStereotypeString(dep);
						break;
					}

			m_relationshipWriter.addAssociation(m_context.config, c, attrType, drawnClasses, outClasses, outAssociations,
			  associationString, writtenAssociations, stereotypes.str());
		}

		std::for_each(attrTypes.begin(), attrTypes.end(),
		  [& opTypes] (const std::shared_ptr<const UML::CommonStructure::NamedElement> a) { opTypes.erase(a); });

		writtenAssociations.insert(writtenGeneralizations.begin(), writtenGeneralizations.end());
		writtenAssociations.insert(writtenNested.begin(), writtenNested.end());

		generateBindingRealizations(opTypes, drawnClasses, outClasses, outGeneralizations, writtenGeneralizations);

		for (const std::shared_ptr<const UML::CommonStructure::NamedElement> opType : opTypes)
		{
			std::stringstream stereotypes;
			std::string attrName(buildQualifiedName(opType));

			for (const std::shared_ptr<const UML::CommonStructure::Dependency> dep : c->getClientDependency())
				for (const std::shared_ptr<const UML::CommonStructure::NamedElement> supplier : dep->getSupplier())
					if (attrName == buildQualifiedName(supplier))
					{
						stereotypes << m_textHelpers.makeAssociationStereotypeString(dep);
						break;
					}

			m_relationshipWriter.addAssociation(m_context.config, c, opType, drawnClasses, outClasses, outDependencies,
			  dependencyString, writtenAssociations, stereotypes.str());
		}

		for (const std::shared_ptr<const UML::CommonStructure::Dependency> dep : c->getClientDependency())
		{
			std::string stereotypes(m_textHelpers.makeAssociationStereotypeString(dep));
			bool isFriendDependency(false);

			for (const std::shared_ptr<UML::Packages::Stereotype> & stereotype : dep->getStereotype())
				if (dynamic_cast<StereotypeFriend *>(stereotype.get()))
				{
					isFriendDependency = true;
					break;
				}

			for (const std::shared_ptr<const UML::CommonStructure::NamedElement> supplier : dep->getSupplier())
				if (isFriendDependency || writtenAssociations.find(buildQualifiedName(supplier)) == writtenAssociations.end())
					m_relationshipWriter.addAssociation(m_context.config, c, supplier, drawnClasses, outClasses, outDependencies,
					  dependencyString, writtenAssociations, stereotypes, dep);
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
	  "\n' ---- Associations ==============================\n" <<
	  outAssociations.str() <<
	  "\n' ---- Dependencies ==============================\n" <<
	  (m_context.config.isHideDependencies() ? "" : outDependencies.str()) <<
	  "\n' ---- Nested Classifiers ========================\n" <<
	  outNestedClassifiers.str() <<
	  "\n' ---- Comments ==================================\n" <<
	  outComments.str() <<
	  "\n" <<
	  m_textHelpers.closeDiagram();

	writeOutput(m_spec.filename, umlString);
}

void PlantUMLClassLetter::removeNSClasses(std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>> & types,
  const std::string & topLevelNS) const
{
	for (std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>>::iterator t = types.begin(); t != types.end();)
	{
		std::shared_ptr<const UML::CommonStructure::Element> ns;
		for (ns = *t; ns->getOwner(); ns = ns->getOwner())
		{
			std::shared_ptr<const UML::CommonStructure::NamedElement> namedNS
			  (std::dynamic_pointer_cast<const UML::CommonStructure::NamedElement>(ns->getOwner()));

			if (!namedNS || namedNS->getName().empty())
				break;
		}

		std::shared_ptr<const UML::CommonStructure::NamedElement> namedNS
		  (std::dynamic_pointer_cast<const UML::CommonStructure::NamedElement>(ns));

		if (namedNS->getName() == topLevelNS)
			t = types.erase(t);
		else
			t++;
	}
}

void PlantUMLClassLetter::generateGeneralizations(const std::shared_ptr<const UML::StructuredClassifiers::Class> c,
  bool isConcrete,
  GenVisFlags genVisFlag,
  std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>> & drawnClasses,
  std::stringstream & outClasses,
  std::stringstream & outGeneralizations,
  std::set<std::string> & writtenGeneralizations) const
{
	for (const std::shared_ptr<const UML::Classification::Generalization> generalization : c->getGeneralization())
	{
		std::shared_ptr<const UML::StructuredClassifiers::Class> generalClass
		  (std::dynamic_pointer_cast<const UML::StructuredClassifiers::Class>(generalization->getGeneral()));

		if (!generalClass)
			continue;

		bool generalIsConcrete(isPureVirtual(generalClass) || isAbstract(generalClass));
		if (isConcrete && generalIsConcrete)
			m_relationshipWriter.addAssociation(m_context.config, c, generalClass, drawnClasses, outClasses,
			  outGeneralizations, realizationString, writtenGeneralizations,
			  m_textHelpers.makeAssociationStereotypeString(generalization, genVisFlag));
		else
			m_relationshipWriter.addAssociation(m_context.config, c, generalClass, drawnClasses, outClasses,
			  outGeneralizations, generalizationString, writtenGeneralizations,
			  m_textHelpers.makeAssociationStereotypeString(generalization, genVisFlag));

		generateGeneralizations(generalClass, generalIsConcrete, genVisFlag, drawnClasses, outClasses, outGeneralizations,
		  writtenGeneralizations);
	}
}

void PlantUMLClassLetter::generateBindingRealizations
  (std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>> & types,
  std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>> & drawnClasses,
  std::stringstream & outClasses,
  std::stringstream & outGeneralizations,
  std::set<std::string> & writtenGeneralizations) const
{
	for (const std::shared_ptr<const UML::CommonStructure::NamedElement> type : types)
		if (std::shared_ptr<const UML::CommonStructure::TemplateableElement> te =
		  std::dynamic_pointer_cast<const UML::CommonStructure::TemplateableElement>(type))
			for (const std::shared_ptr<const UML::CommonStructure::TemplateBinding> binding : te->getTemplateBinding())
				if (std::shared_ptr<const UML::CommonStructure::NamedElement> generalClass =
				  std::dynamic_pointer_cast<const UML::CommonStructure::NamedElement>(binding->getBoundElement()))
					m_relationshipWriter.addAssociation(m_context.config, type, generalClass, drawnClasses, outClasses,
					  outGeneralizations, realizationString, writtenGeneralizations);
}

const std::tuple<const std::string, const std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>>>
  PlantUMLClassLetter::createAttributeList(const std::shared_ptr<const UML::StructuredClassifiers::Class> c,
  bool writeComplexTypes,
  bool isPublicOnly,
  const std::string & indent) const
{
	std::stringstream							attributeList;
	std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>>	typeList;

	for (const std::shared_ptr<const UML::Classification::Property> a : c->getOwnedAttributeRedefined())
		if (a->getVisibility() == UML::CommonStructure::PUBLIC || isPublicOnly)
		{
			auto [attribute, types] = addAttribute(a, writeComplexTypes);
			attributeList << indent << attribute;
			typeList.merge(types);
		}

	return std::make_tuple(attributeList.str(), typeList);
}

const std::tuple<const std::string, std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>>>
  PlantUMLClassLetter::addAttribute(const std::shared_ptr<const UML::Classification::Property> a,
  bool writeComplexTypes) const
{
	std::string								typeString;
	std::stringstream							multiplicity;
	std::stringstream							defaultValue;
	std::stringstream							properties;
	std::string								propertyString;
	std::string								propertySeparator;
	std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>>	typeNames;

	if (a->getType())
	{
		static const std::string separator(" : ");
		std::tie(typeString, typeNames) = m_textHelpers.rebuildTypeString(a->getType(), true, true, true);
		typeString = separator + typeString;
	}

	if (a->getLower() == 0 && a->getUpper() == 0)
	{
	}
	else if (a->getLower() == 0)
		multiplicity << "[0.." << a->getUpper() << "]";
	else if (a->getLower() == a->getUpper())
	{
		if (a->getUpper() > 1)
			multiplicity << "[" << a->getUpper() << "]";
	}
	else
		multiplicity << "[" << a->getLower() << ".." << a->getUpper() << "]";

	if (a->getDefaultValue())
		defaultValue << " = " << a->getDefaultValue()->stringValue();

	for (const std::shared_ptr<UML::Packages::Stereotype> s : a->getStereotype())
	{
		properties << propertySeparator << m_textHelpers.getStereotypeString(s);
		propertySeparator = ", ";
	}

	if (!properties.str().empty())
		propertyString = "{ " + properties.str() + " }";

	if (writeComplexTypes)
		return std::make_tuple(std::string("{field} ") +
		  m_textHelpers.getVisibilityString(a->getVisibility()) +
		  a->getName() + typeString + multiplicity.str() + defaultValue.str() + propertyString + "\n", typeNames);

	return std::make_tuple(a->getName() + typeString + "\n", typeNames);
}

const std::tuple<const std::string, const std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>>>
  PlantUMLClassLetter::createOperationList(const std::shared_ptr<const UML::StructuredClassifiers::Class> c,
  const std::string & indent,
  const std::set<ConfigFlags> & localFlags) const
{
	std::stringstream							operationList;
	std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>>	allTypeNames;

	for (const std::shared_ptr<const UML::Classification::Operation> o : c->getOwnedOperation())
		if (o->getVisibility() == UML::CommonStructure::PUBLIC || !m_context.config.isPublicOnly(c, localFlags))
		{
			auto [operation, typeNames] = addOperation(o, localFlags);
			operationList << indent << operation;
			allTypeNames.merge(typeNames);
		}

	return std::make_tuple(operationList.str(), allTypeNames);
}

const std::tuple<const std::string, std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>>>
  PlantUMLClassLetter::addOperation(const std::shared_ptr<const UML::Classification::Operation> o,
  const std::set<ConfigFlags> & localFlags) const
{
	std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>>	allTypeNames;
	std::shared_ptr<UML::CommonStructure::NamedElement>			emptyElement;
	std::stringstream							operationStream;

	std::string signature(m_textHelpers.buildOperationSignature(o,
	  allTypeNames,
	  false,
	  false,
	  m_context.config.isOperationTemplates(emptyElement, localFlags),
	  m_context.config.isOperationParameters(emptyElement, localFlags),
	  m_context.config.isOperationNames(emptyElement, localFlags),
	  m_context.config.isOperationQualifyParameters(emptyElement, localFlags),
	  true));

	operationStream << "{method} " << m_textHelpers.getVisibilityString(o->getVisibility()) << signature << "\n";
	return std::make_tuple(operationStream.str(), allTypeNames);
}
