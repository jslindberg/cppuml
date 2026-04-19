// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 
// Program:  PlantUML-Generation Plugin
// File:     Format agnostic UML generation parts
// Date:     21 July 2024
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

#include "UMLExporter.h"
#include "UtilityFunctions.h"
#include "CPPStereotypes.h"
#include "OperationIdentity.h"

#include <Namespace.h>
#include <Class.h>
#include <DataType.h>
#include <Operation.h>
#include <Property.h>
#include <Parameter.h>
#include <Comment.h>
#include <Package.h>
#include <Generalization.h>
#include <ValueSpecification.h>
#include <Stereotype.h>
#include <TemplateSignature.h>
#include <TemplateParameter.h>
#include <TemplateBinding.h>
#include <TemplateParameterSubstitution.h>
#include <Dependency.h>
#include <CommonStructureEnumerations.h>
#include <StringExpression.h>
#include <Behavior.h>
#include <Interaction.h>
#include <CombinedFragment.h>
#include <InteractionOperand.h>
#include <GeneralOrdering.h>
#include <ExecutionOccurrenceSpecification.h>
#include <MessageOccurrenceSpecification.h>
#include <DestructionOccurrenceSpecification.h>
#include <BehaviorExecutionSpecification.h>
#include <Message.h>
#include <Lifeline.h>
#include <InteractionConstraint.h>
#include <Substitution.h>

#include <llvm/Support/Debug.h>			// for debug logging
#include <llvm/Support/raw_ostream.h>		// for error logging

#include <sstream>
#include <iostream>
#include <fstream>
#include <algorithm>
#include <cassert>
#include <queue>
#include <utility>

#define DEBUG_TYPE "UMLExporter"

static bool hasFriendStereotype(const UML::CommonStructure::Element & element)
{
	for (const std::shared_ptr<UML::Packages::Stereotype> & stereotype : element.getStereotype())
		if (dynamic_cast<StereotypeFriend *>(stereotype.get()))
			return true;

	return false;
}

static const std::string	basicTypes[]	=
{
	"bool",
	"unsigned char",
	"unsigned wchar_t",
	"signed char",
	"signed wchar_t",
	"char",
	"wchar_t",
	"char8_t",
	"char16_t",
	"char32_t",
	"unsigned short",
	"unsigned short int",
	"unsigned int",
	"unsigned long",
	"unsigned long int",
	"unsigned long long",
	"unsigned long long int",
	"short",
	"short int",
	"int",
	"long",
	"long int",
	"long long",
	"long long int",
	"signed short",
	"signed short int",
	"signed int",
	"signed long",
	"signed long int",
	"signed long long",
	"signed long long int",
	"float",
	"double",
	"long double",
	"std::nullptr_t",
	"void"
};

static const std::string	interfaceString("interface");
static const std::string	abstractString("abstract");
static const std::string	classString("class");
static const std::string	generalizationString(" -up-|> ");
static const std::string	realizationString(" .up.|> ");
static const std::string	associationString(" --> ");
static const std::string	dependencyString(" ..> ");
static const std::string	nestedString(" +-- ");

void UMLExporter::writeUML(const UMLConfig & config,
  const std::vector<std::shared_ptr<UML::CommonStructure::Namespace>> & namespaces,
  const std::vector<std::shared_ptr<UML::StructuredClassifiers::Class>> & classes) const
{
	std::stringstream	umlStringOld;
	bool			outputGenerated(false);

	//
	// Generate diagrams from --diagram command line argument.
	//
	if (config.hasDiagram(DiagramTypes::CLASS) && !classes.empty())
	{
		generateClassDiagram(config, std::set<std::string>(), namespaces, classes, umlStringOld);
		// Add output file to UMLConfig.

		outputGenerated	= true;
	}
	else if (config.hasDiagram(DiagramTypes::SEQUENCE))
	{
		generateSequenceDiagram(config, std::set<std::string>(), std::set<std::string>(), namespaces, classes, umlStringOld);

		outputGenerated	= true;
	}
	else if (config.hasDiagram(DiagramTypes::ANCESTOR))
	{
		std::set<std::shared_ptr<UML::StructuredClassifiers::Class>>	ancestors;

		gatherAncestors(config, std::set<std::string>(), classes, ancestors);
		generateGeneralizationDiagram(config, ancestors, umlStringOld);
		// Use the addAssociation logic from generateGeneralizations here to draw the right kinds of inheritance.

		outputGenerated	= true;
	}
	else if (config.hasDiagram(DiagramTypes::DESCENDANT))
	{
		std::set<std::shared_ptr<UML::StructuredClassifiers::Class>>	descendants;

		gatherDescendants(config, std::set<std::string>(), classes, descendants);
		generateGeneralizationDiagram(config, descendants, umlStringOld);

		outputGenerated	= true;
	}
	else if (config.hasDiagram(DiagramTypes::PARENTCHILD))
	{
		std::set<std::shared_ptr<UML::StructuredClassifiers::Class>>	relatives;

		gatherAncestors(config, std::set<std::string>(), classes, relatives);
		gatherDescendants(config, std::set<std::string>(), classes, relatives);
		generateGeneralizationDiagram(config, relatives, umlStringOld);

		outputGenerated	= true;
	}

	if (outputGenerated)
	{
		if (config.getOutputFilename() == "-")
			std::cout << umlStringOld.str();
		else
			writeFile(umlStringOld, config.getOutputFilename());
	}


	//
	// Generate diagrams from --class, --sequence, etc., command line arguments.
	//
	for (const UMLConfig::DiagramDescription & description : config.getClassDiagrams())
	{
		std::stringstream	umlString;

		generateClassDiagram(config, description.second, namespaces, classes, umlString);
		writeFile(umlString, description.first);
	}

	for (const UMLConfig::DiagramDescription & description : config.getSequenceDiagrams())
	{
		std::stringstream	umlString;
		std::set<std::string>	targetClasses;
		std::set<std::string>	targetFunctions;

		for (const std::string & function : description.second)
		{
			std::string::size_type	functionIndex(function.rfind("::"));

			if (functionIndex == std::string::npos)
			{
				targetClasses.insert(config.getUtilityPseudoclass());
				targetFunctions.insert(function);
			}
			else
			{
				std::string	className(function.substr(0, functionIndex));
				bool		isKnownClass(false);

				for (const std::shared_ptr<UML::StructuredClassifiers::Class> & candidate : classes)
					if (candidate && buildQualifiedName(candidate) == className)
					{
						isKnownClass	= true;
						break;
					}

				if (isKnownClass)
				{
					targetClasses.insert(className);
					targetFunctions.insert(function.substr(functionIndex + 2));
				}
				else
				{
					targetClasses.insert(function.substr(functionIndex + 2).starts_with("operator") ?
					  config.getOperatorPseudoclass() : config.getUtilityPseudoclass());
					targetFunctions.insert(function);
				}
			}
		}

		generateSequenceDiagram(config, targetClasses, targetFunctions, namespaces, classes, umlString);
		writeFile(umlString, description.first);
	}

	for (const UMLConfig::DiagramDescription & description : config.getAncestorDiagrams())
	{
		std::stringstream						umlString;
		std::set<std::shared_ptr<UML::StructuredClassifiers::Class>>	ancestors;

		gatherAncestors(config, description.second, classes, ancestors);
		generateGeneralizationDiagram(config, ancestors, umlString);
		writeFile(umlString, description.first);
	}

	for (const UMLConfig::DiagramDescription & description : config.getDescendantDiagrams())
	{
		std::stringstream						umlString;
		std::set<std::shared_ptr<UML::StructuredClassifiers::Class>>	descendants;

		gatherDescendants(config, description.second, classes, descendants);
		generateGeneralizationDiagram(config, descendants, umlString);
		writeFile(umlString, description.first);
	}

	for (const UMLConfig::DiagramDescription & description : config.getParentChildDiagrams())
	{
		std::stringstream						umlString;
		std::set<std::shared_ptr<UML::StructuredClassifiers::Class>>	relatives;

		gatherAncestors(config, description.second, classes, relatives);
		gatherDescendants(config, description.second, classes, relatives);
		generateGeneralizationDiagram(config, relatives, umlString);
		writeFile(umlString, description.first);
	}
}

void UMLExporter::writeFile(const std::stringstream & umlString, const std::string & filename) const
{
	std::ofstream	outFile(filename);

	if (outFile.is_open() && outFile.good())
	{
		outFile << umlString.str();

		if (outFile.bad())
			llvm::errs() << "Error encountered writing output to " << filename << ".\n";
	}
	else
		llvm::errs() << "Unable to open " << filename << " for writing.\n";
}

const std::string & UMLExporter::openDiagram(void) const
{
	static const std::string	beginning
	  ("@startuml\n" + (UMLConfig().getScale() < 1.0 ? ("\nscale " + std::to_string(UMLConfig().getScale()) + "\n\n") : ""));

	return beginning;
}

const std::string & UMLExporter::closeDiagram(void) const
{
	static const std::string	end("@enduml\n");

	return end;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
// Class Diagram Methods
//
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void UMLExporter::generateClassDiagram(const UMLConfig & config,
  const std::set<std::string> & targetClasses,
  const std::vector<std::shared_ptr<UML::CommonStructure::Namespace>> & namespaces,
  const std::vector<std::shared_ptr<UML::StructuredClassifiers::Class>> & classes,
  std::stringstream & umlString) const
{
	umlString << openDiagram();

	// Make list of comments by location.
	// Match comments to attribute definition by location.
	// Match comments to operation definition by location.
	// When comments are matched make comment with them and parse for configuration items and modify the configuration.
	// classneme<template parameters>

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

	//
	// Find all of the requested classes.  Put them in dranClasses so that the association functions below don't
	// try to draw them.  Put them in classesToDraw so we don't have to iterate through all of classes again.
	// It needs to be separate from drawnClasses because that is updated by the association functions.
	//
	for (const std::shared_ptr<const UML::StructuredClassifiers::Class> c : classes)
	{
		if (!c)
		{
			LLVM_DEBUG({llvm::dbgs() << "Found NULL class\n"; });
			continue;
		}

		if (config.isDrawNamedElement(c, targetClasses, config.getLocalFlags(c)))
		{
			classesToDraw.insert(c);
			drawnClasses.insert(c);
		}
	}

	for (const std::shared_ptr<const UML::StructuredClassifiers::Class> c : classesToDraw)
	{
		const std::set<ConfigFlags> &						localFlags(config.getLocalFlags(c));
		std::string								indent;
		std::string								packageClose;
		std::string								attributes;
		std::string								operations;
		std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>>	attrTypes;;
		std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>>	opTypes;;
		bool									isConcrete(false);

		if (isPureVirtual(c))
		{
			LLVM_DEBUG({llvm::dbgs() << c->getName() << " is PURE VIRTUAL.\n"; });
			std::tie(indent, packageClose)	= generateClass(config, localFlags, c, interfaceString, outClasses);
		}
		else if (isAbstract(c))
		{
			LLVM_DEBUG({llvm::dbgs() << c->getName() << " is ABSTRACT.\n"; });
			std::tie(indent, packageClose)	= generateClass(config, localFlags, c, abstractString, outClasses);
		}
		else
		{
			LLVM_DEBUG({llvm::dbgs() << c->getName() << " is CONCRETE.\n"; });
			std::tie(indent, packageClose)	= generateClass(config, localFlags, c, classString, outClasses);
			isConcrete	= true;
		}

		std::tie(attributes, attrTypes)	= createAttributeList(c, config.isWriteComplexTypes(c, localFlags),
		  config.isPublicOnly(c, localFlags), indent + "\t");
		std::tie(operations, opTypes)	= createOperationList(c, indent + "\t", localFlags);

		outClasses <<
		  (config.isNoAttributeBlock(c, localFlags) ? "" : attributes) <<
		  (operations.empty() ? "" : (indent + "--\n")) <<
		  (config.isNoOperationBlock(c, localFlags) ? "" : operations) <<
		  indent << "}\n" <<
		  packageClose;

		if (!config.getDrawSTD())
		{
			removeNSClasses(attrTypes, "std");
			removeNSClasses(opTypes, "std");
		}
		if (!config.getDrawGNUCXX())
		{
			removeNSClasses(attrTypes, "__gnu_cxx");
			removeNSClasses(opTypes, "__gnu_cxx");
		}
		generateGeneralizations(config, c, isConcrete, config.isGeneralizationVisibility(localFlags),
		  drawnClasses, outClasses, outGeneralizations, writtenGeneralizations);
		generateBindingRealizations(config, attrTypes, drawnClasses, outClasses, outGeneralizations, writtenGeneralizations);

		for (const std::shared_ptr<const UML::Classification::Classifier> nc : c->getNestedClassifier())
			addAssociation(config, c, nc, drawnClasses, outClasses, outNestedClassifiers, nestedString, writtenNested);

		for (const std::shared_ptr<const UML::CommonStructure::NamedElement> attrType : attrTypes)
		{
			std::stringstream	stereotypes;
			std::string		attrName(buildQualifiedName(attrType));

			for (const std::shared_ptr<const UML::CommonStructure::Dependency> dep : c->getClientDependency())
				for (const std::shared_ptr<const UML::CommonStructure::NamedElement> supplier : dep->getSupplier())
					if (attrName == buildQualifiedName(supplier))
					{
						stereotypes << makeAssociationStereotypeString(dep);
						break;
					}

			addAssociation(config, c, attrType, drawnClasses, outClasses, outAssociations, associationString,
			  writtenAssociations, stereotypes.str());
		}

		std::for_each(attrTypes.begin(), attrTypes.end(),
		  [& opTypes] (const std::shared_ptr<const UML::CommonStructure::NamedElement> a) { opTypes.erase(a); });

		writtenAssociations.insert(writtenGeneralizations.begin(), writtenGeneralizations.end());
		writtenAssociations.insert(writtenNested.begin(), writtenNested.end());

		generateBindingRealizations(config, opTypes, drawnClasses, outClasses, outGeneralizations, writtenGeneralizations);

		for (const std::shared_ptr<const UML::CommonStructure::NamedElement> opType : opTypes)
		{
			std::stringstream	stereotypes;
			std::string		attrName(buildQualifiedName(opType));

			for (const std::shared_ptr<const UML::CommonStructure::Dependency> dep : c->getClientDependency())
				for (const std::shared_ptr<const UML::CommonStructure::NamedElement> supplier : dep->getSupplier())
					if (attrName == buildQualifiedName(supplier))
					{
						stereotypes << makeAssociationStereotypeString(dep);
						break;
					}

			addAssociation(config, c, opType, drawnClasses, outClasses, outDependencies, dependencyString, writtenAssociations,
			  stereotypes.str());
		}

		//
		// A future refactoring might be to ensure that the clientDependency field of each class is
		// populated in TreeParserVisitor during the initialization of each Property, or that the
		// getClientDependency function properly retrieves also the Properties.  Similarly for the
		// types referenced in the operations.  Also set each Property's association field and the
		// AssociationKind flags on each end.
		//
		for (const std::shared_ptr<const UML::CommonStructure::Dependency> dep : c->getClientDependency())
		{
			std::string	stereotypes(makeAssociationStereotypeString(dep));
			bool		isFriendDependency(hasFriendStereotype(*dep));

			for (const std::shared_ptr<const UML::CommonStructure::NamedElement> supplier : dep->getSupplier())
				if (isFriendDependency || writtenAssociations.find(buildQualifiedName(supplier)) == writtenAssociations.end())
					addAssociation(config, c, supplier, drawnClasses, outClasses, outDependencies, dependencyString,
					  writtenAssociations, stereotypes, dep);
		}

		if (config.isDrawComments(c, localFlags) && drawnComments.insert(c).second)
		{
			addClassComments(c->getOwnedComment(), config.isDrawLocationComments(c, localFlags), buildAlias(c),
			  outComments);
			addTypedefComments(c, config.isDrawTypedefComments(c, localFlags), buildAlias(c), outComments);
			addStereotypeComments(c, buildAlias(c), outComments);
		}

		if (config.isDrawPackages(c, localFlags))
			for (std::shared_ptr<const UML::CommonStructure::Element> owner = c->getOwner();
			  owner;
			  owner = owner->getOwner())
			{
				std::shared_ptr<const UML::Packages::Package>
				  package(std::dynamic_pointer_cast<const UML::Packages::Package>(owner));

				if (package && !package->getName().empty() && !drawnNamespaces.contains(package))
				{
					drawnNamespaces.insert(package);

					std::stringstream ownerName;

					ownerName << "\"" << buildAlias(package) << "\"";
					addClassComments(package->getOwnedComment(), config.isDrawLocationComments(package,
					  localFlags), ownerName.str(), outComments);
				}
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
	  (config.isHideDependencies() ? "" : outDependencies.str()) <<
	  "\n' ---- Nested Classifiers ========================\n" <<
	  outNestedClassifiers.str() <<
	  "\n' ---- Comments ==================================\n" <<
	  outComments.str() <<
	  "\n" <<
	  closeDiagram();
}

std::tuple<std::string, std::string> UMLExporter::generateClass(const UMLConfig & config,
  const std::set<ConfigFlags> & localFlags,
  const std::shared_ptr<const UML::StructuredClassifiers::Class> c,
  const std::string & typeString,
  std::stringstream & outClasses) const
{
	std::string	name;
	std::string	indent;
	std::string	packageOpen;
	std::string	packageClose;

	if (config.isDrawPackages(c, localFlags))
	{
		name				= c->getName();
		std::tie(packageOpen, indent)	= buildEnclosingPackages(c);
		packageClose			= buildPackageClose(c);
	}
	else
		name	= buildQualifiedName(c);

	std::string	templateString(getTemplateBindingString(c));

	if (templateString.empty())
		templateString	= getTemplateString(c);

	std::string	alias(buildAlias(c));

	//
	// Name the class.
	//
	outClasses << packageOpen << indent << typeString << " " << alias << " as \"" << name << "\"\n";

	//
	// Add its template mapping if necessary.
	//
	if (!templateString.empty())
		outClasses << indent << typeString << " " << alias << templateString << "\n";

	//
	// Give it a body.
	//
	outClasses << indent << typeString << " " << alias << " {\n";

	return std::make_tuple(indent, packageClose);
}

void UMLExporter::removeNSClasses(std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>> & types,
  const std::string & topLevelNS) const
{
	for (std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>>::iterator t = types.begin(); t != types.end(); )
	{
		std::shared_ptr<const UML::CommonStructure::Element>	ns;
		for (ns = *t; ns->getOwner(); ns = ns->getOwner())
		{
			std::shared_ptr<const UML::CommonStructure::NamedElement>	namedNS
			  (std::dynamic_pointer_cast<const UML::CommonStructure::NamedElement>(ns->getOwner()));

			if (!namedNS || namedNS->getName().empty())
				break;
		}

		std::shared_ptr<const UML::CommonStructure::NamedElement>	namedNS
		  (std::dynamic_pointer_cast<const UML::CommonStructure::NamedElement>(ns));

		if (namedNS->getName() == topLevelNS)
			t = types.erase(t);
		else
			t++;
	}
}

void UMLExporter::generateGeneralizations(const UMLConfig & config,
  const std::shared_ptr<const UML::StructuredClassifiers::Class> c,
  bool isConcrete,
  GenVisFlags genVisFlag,
  std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>> & drawnClasses,
  std::stringstream & outClasses,
  std::stringstream & outGeneralizations,
  std::set<std::string> & writtenGeneralizations) const
{
	for (const std::shared_ptr<const UML::Classification::Generalization> generalization : c->getGeneralization())
	{
		std::shared_ptr<const UML::StructuredClassifiers::Class>
		  generalClass(std::dynamic_pointer_cast<const UML::StructuredClassifiers::Class>
		    (generalization->getGeneral()));

		if (!generalClass)
		{
			LLVM_DEBUG({llvm::dbgs() << "getGeneral does not refer to a Class.\n"; });
			continue;
		}

		//
		// Ideally you would do this by detecting that the base class is pure virtual or abstract during the
		// TreeParser::makeGeneraliztion to use an InterfaceRealization instead, but the necessary information
		// may not be there at the time of calling makeGeneralization, and the InterfaceRealization requires
		// the Contract, and therefore the class being created, to be implemented as an Interface, that the
		// parser does not readily support.
		//
		bool	generalIsConcrete(isPureVirtual(generalClass) || isAbstract(generalClass));
		if (isConcrete && generalIsConcrete)
			addAssociation(config, c, generalClass, drawnClasses, outClasses, outGeneralizations, realizationString,
			  writtenGeneralizations, makeAssociationStereotypeString(generalization, genVisFlag));
		else
			addAssociation(config, c, generalClass,  drawnClasses, outClasses, outGeneralizations, generalizationString,
			  writtenGeneralizations, makeAssociationStereotypeString(generalization, genVisFlag));

		generateGeneralizations(config, generalClass, generalIsConcrete, genVisFlag, drawnClasses, outClasses, outGeneralizations,
		  writtenGeneralizations);
	}
}

void UMLExporter::generateBindingRealizations(const UMLConfig & config,
  std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>> & types,
  std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>> & drawnClasses,
  std::stringstream & outClasses,
  std::stringstream & outGeneralizations,
  std::set<std::string> & writtenGeneralizations) const
{
	for (const std::shared_ptr<const UML::CommonStructure::NamedElement> type : types)
	{
		std::shared_ptr<const UML::CommonStructure::TemplateableElement>
		  te(std::dynamic_pointer_cast<const UML::CommonStructure::TemplateableElement>(type));

		if (te)
		{
			for (const std::shared_ptr<const UML::CommonStructure::TemplateBinding> binding :
			  te->getTemplateBinding())
			{
				std::shared_ptr<const UML::CommonStructure::NamedElement>
				  generalClass(std::dynamic_pointer_cast<const UML::CommonStructure::NamedElement>
				    (binding->getBoundElement()));

				addAssociation(config, type, generalClass, drawnClasses, outClasses, outGeneralizations, realizationString,
				  writtenGeneralizations);
			}
		}
	}
}

std::string UMLExporter::makeAssociationStereotypeString(const std::shared_ptr<const UML::CommonStructure::Element> assoc,
  GenVisFlags genVisFlag) const
{
	std::stringstream	stereotypes;
	std::string		stseparator;

	for (const std::shared_ptr<UML::Packages::Stereotype> st : assoc->getStereotype())
	{
		std::string	stName(getStereotypeString(st, genVisFlag));

		if (!stName.empty())
		{
			stereotypes << stseparator << "<<" << stName << ">>";

			stseparator = "\\n";
		}
	}

	return stereotypes.str();

}

std::string UMLExporter::getStereotypeString(const std::shared_ptr<UML::Packages::Stereotype> st, GenVisFlags genVisFlag) const
{
	if (dynamic_cast<StereotypeFriend *>(st.get()))
		return "friend";
	else if (dynamic_cast<StereotypeVirtual *>(st.get()))
		return "virtual";
	else if (dynamic_cast<StereotypeUnion *>(st.get()))
		return "union";
	else if (dynamic_cast<StereotypeImplicit *>(st.get()))
		return "implicit";
	else if (dynamic_cast<StereotypeMutable *>(st.get()))
		return "mutable";
	else if (dynamic_cast<StereotypeConst *>(st.get()))
		return "const";
	else if (dynamic_cast<StereotypeVolatile *>(st.get()))
		return "volatile";
	else if (dynamic_cast<StereotypeLValueRefQualified *>(st.get()))
		return "&";
	else if (dynamic_cast<StereotypeRValueRefQualified *>(st.get()))
		return "&&";
	else if (dynamic_cast<StereotypeVariadic *>(st.get()))
		return "variadic";
	else if (StereotypeVisibility * visibility = dynamic_cast<StereotypeVisibility *>(st.get()))
	{
		switch(visibility->getVisibility())
		{
		case UML::CommonStructure::PUBLIC:
			if (genVisFlag == GenVisFlags::ALL)
				return "public";
			break;
		case UML::CommonStructure::PRIVATE:
			if (genVisFlag == GenVisFlags::ALL || genVisFlag == GenVisFlags::NONPUBLIC)
				return "private";
			break;
		case UML::CommonStructure::PROTECTED:
			if (genVisFlag == GenVisFlags::ALL || genVisFlag == GenVisFlags::NONPUBLIC)
				return "protected";
			break;
		case UML::CommonStructure::PACKAGE:
			if (genVisFlag == GenVisFlags::ALL || genVisFlag == GenVisFlags::NONPUBLIC)
				return "package";
			break;
		}

		return "";
	}
	else
		return "unknown";
}

void UMLExporter::addAssociation(const UMLConfig & config,
  std::shared_ptr<const UML::CommonStructure::NamedElement> fromClass,
  std::shared_ptr<const UML::CommonStructure::NamedElement> toClass,
  std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>> & drawnClasses,
  std::stringstream & outClasses,
  std::stringstream & outAssociations,
  const std::string & arrowType,
  std::set<std::string> & writtenAssociations,
  const std::string & stereotypes,
  std::shared_ptr<const UML::CommonStructure::Element> association) const
{
	if (!toClass || isSimpleDrawableType(toClass))
		return;

	std::string	fromAlias(buildAlias(fromClass));
	std::string	alias(buildAlias(toClass));
	std::string	writtenTest(fromAlias + " " + alias + " " + stereotypes);
	bool		isFriendAssociation(association && hasFriendStereotype(*association));
	bool		alreadyPresent(isFriendAssociation ? false : writtenAssociations.insert(writtenTest).second);

	if ((fromAlias == alias && arrowType == dependencyString) ||
	  (arrowType == dependencyString && config.isSkipSTDObjects() &&
	  buildQualifiedName(toClass).starts_with("std::")) ||
	  (!isFriendAssociation && !alreadyPresent))
		return;

	if (drawnClasses.insert(toClass).second)
	{
		std::shared_ptr<const UML::StructuredClassifiers::Class>
		  actualClass(std::dynamic_pointer_cast<const UML::StructuredClassifiers::Class>(toClass));

		if (actualClass)
		{
			std::string	typeString;

			if (isPureVirtual(actualClass))
				typeString	= interfaceString;
			else if (isAbstract(actualClass))
				typeString	= abstractString;
			else
				typeString	= classString;

			std::string	qualifiedName(buildQualifiedName(toClass));
			std::string	templateString(getTemplateBindingString(actualClass));

			if (templateString.empty())
				templateString	= getTemplateString(actualClass);

			if (outClasses.str().find(typeString + " " + alias + " as ") == std::string::npos)
			{
				outClasses << typeString << " " << alias << " as \"" << qualifiedName << "\"\n";
				outClasses << typeString << " " << alias << templateString << "\n";
			}
		}
	}

	outAssociations << fromAlias << arrowType << alias <<
	  (stereotypes.empty() ? "" : " : ") << stereotypes << "\n";

	if (isFriendAssociation)
		for (const std::shared_ptr<const UML::CommonStructure::Comment> & comment : association->getOwnedComment())
			outAssociations << "note on link\n" <<
			  sanitizePlantUMLNoteBody(comment->getBody()) <<
			  (comment->getBody().ends_with("\n") ? "" : "\n") <<
			  "end note\n";
	}

void UMLExporter::addClassComments(const std::vector<std::shared_ptr<UML::CommonStructure::Comment>> & comments,
  bool drawLocationComments,
  const std::string & commentOwner,
  std::stringstream & outComments) const
{
if (commentOwner == "testbed_core_PublicEngine") std::cout << "Adding comments for PublicEngine" << std::endl;
	for (const std::shared_ptr<const UML::CommonStructure::Comment> comment : comments)
	{
if (commentOwner == "testbed_core_PublicEngine") std::cout << "\tFound comment" << std::endl;
		if (comment->getBody().starts_with(TYPEDEF_COMMENT_START) ||
		  (!drawLocationComments && comment->getBody().starts_with(COMMENT_START)))
{
if (commentOwner == "testbed_core_PublicEngine") std::cout << "\tSkipping comment '" << comment->getBody() << "'" << std::endl;
			continue;
}

if (commentOwner == "testbed_core_PublicEngine") std::cout << "\tDrawing comment '" << comment->getBody() << "'" << std::endl;
		outComments << "note left of " << commentOwner << "\n" <<
		  sanitizePlantUMLNoteBody(comment->getBody()) <<
		  (comment->getBody().ends_with("\n") ? "" : "\n") << "end note\n";
	}
}

void UMLExporter::addTypedefComments(const std::shared_ptr<const UML::StructuredClassifiers::Class> & c,
  bool drawTypedefComments,
  const std::string & commentOwner,
  std::stringstream & outComments) const
{
	if (!drawTypedefComments)
		return;

	for (const std::shared_ptr<const UML::CommonStructure::Comment> comment : c->getOwnedComment())
		if (comment->getBody().starts_with(TYPEDEF_COMMENT_START))
		{
			std::stringstream	typedefs;
			std::string		separator;

				outComments << "note left of " << commentOwner << "\n" <<
				  sanitizePlantUMLNoteBody(comment->getBody()) <<
				  (comment->getBody().ends_with("\n") ? "" : "\n") << "end note\n";

				break;
			}
}

void UMLExporter::addStereotypeComments(const std::shared_ptr<const UML::StructuredClassifiers::Class> & c,
  const std::string & commentOwner,
  std::stringstream & outComments) const
{
	std::stringstream							operationList;
	std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>>	allTypeNames;

	for (const std::shared_ptr<const UML::Classification::Operation> o : c->getOwnedOperation())
		if (!o->getStereotype().empty())
		{
			std::string	separator;
			bool		wroteStereotype(false);
			std::stringstream	stereotypeNote;

			for (const std::shared_ptr<UML::Packages::Stereotype> & stereotype : o->getStereotype())
			{
				if (dynamic_cast<StereotypeConst *>(stereotype.get()) ||
				  dynamic_cast<StereotypeVolatile *>(stereotype.get()) ||
				  dynamic_cast<StereotypeLValueRefQualified *>(stereotype.get()) ||
				  dynamic_cast<StereotypeRValueRefQualified *>(stereotype.get()) ||
				  dynamic_cast<StereotypeVariadic *>(stereotype.get()))
					continue;

				std::string	stereotypeString(getStereotypeString(stereotype));

				if (!stereotypeString.empty())
				{
					stereotypeNote << separator << "<<" << stereotypeString << ">>";
					separator	= " ";
					wroteStereotype	= true;
				}
			}

			if (wroteStereotype)
				outComments << "note left of " << commentOwner << "::" << o->getName() << "\n" <<
				  stereotypeNote.str() << "\nendnote\n";
		}
}

const std::tuple<const std::string, const std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>>>
  UMLExporter::createAttributeList(const std::shared_ptr<const UML::StructuredClassifiers::Class> c,
  bool writeComplexTypes,
  bool isPublicOnly,
  const std::string & indent) const
{
	std::stringstream							attributeList;
	std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>>	typeList;
	UMLConfig								config;

	for (const std::shared_ptr<const UML::Classification::Property> a : c->getOwnedAttributeRedefined())
		if (a->getVisibility() == UML::CommonStructure::PUBLIC || isPublicOnly)
		{
			auto [attribute, types]	= addAttribute(a, writeComplexTypes);

			attributeList << indent << attribute;

			typeList.merge(types);
		}

	return std::make_tuple(attributeList.str(), typeList);
}

const std::tuple<const std::string, std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>>>
  UMLExporter::addAttribute(const std::shared_ptr<const UML::Classification::Property> a, bool writeComplexTypes) const
{
	std::string								typeString;
	std::stringstream							multiplicity;
	std::stringstream							defaultValue;
	std::stringstream							properties;
	std::string								propertyString;
	std::string								propertySeparator;
	std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>>	typeNames;
	bool									isBasicType(false);

	if (a->getType())
	{
		static const std::string	separator(" : ");

		std::tie(typeString, typeNames)	= rebuildTypeString(a->getType(), true, true, true);

		typeString	= separator + typeString;
	}

	//
	// Note:  These multiplicity values cannot be drawn as cardinalities on association arrows because
	// the diagram generator only draws one association from the fromClass to the toClass, while there
	// often are multiple such associations each with a different name and cardinality.  The way to address
	// this, maybe as a future option, is to remove the attributes with class type from the attribute list
	// and draw those separately as named associations.  For now it is a conscious design decision to only
	// show that kind of named and counted association information in the attribute list.
	//
	if (a->getLower() == 0 && a->getUpper() == 0)
	{
	}
	else if (a->getLower() == 0)
		multiplicity << "[0.." << a->getUpper() << "]";
	else if (a->getLower()  == a->getUpper())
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
		properties << propertySeparator << getStereotypeString(s);
		propertySeparator	= ", ";
	}

	if (!properties.str().empty())
	{
		static const std::string	propertyOpen("{ ");
		static const std::string	propertyClose(" }");

		propertyString	= propertyOpen + properties.str() + propertyClose;
	}

	if (writeComplexTypes)
	{
		static const std::string	openReturn("{field} ");
		static const std::string	closeReturn("\n");
		std::string			returnString(openReturn +
						  getVisibilityString(a->getVisibility()) +
						  a->getName() +
						  typeString +
						  multiplicity.str() +
						  defaultValue.str() +
						  propertyString +
						  closeReturn);

		return std::make_tuple(returnString, typeNames);
	}
	else
		return std::make_tuple(a->getName() + typeString + "\n", typeNames);
}

const std::tuple<const std::string, const std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>>>
  UMLExporter::createOperationList(const std::shared_ptr<const UML::StructuredClassifiers::Class> c, const std::string & indent,
  const std::set<ConfigFlags> & localFlags)
  const
{
	std::stringstream							operationList;
	std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>>	allTypeNames;
	UMLConfig								config;

	for (const std::shared_ptr<const UML::Classification::Operation> o : c->getOwnedOperation())
		if (o->getVisibility() == UML::CommonStructure::PUBLIC || !config.isPublicOnly(c, localFlags))
		{
			auto [operation, typeNames]	= addOperation(o, localFlags);

			operationList << indent << operation;

			allTypeNames.merge(typeNames);
		}

	return std::make_tuple(operationList.str(), allTypeNames);
}

const std::tuple<const std::string, std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>>>
  UMLExporter::addOperation(const std::shared_ptr<const UML::Classification::Operation> o,
  const std::set<ConfigFlags> & localFlags) const
{
	std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>>	allTypeNames;
	std::shared_ptr<UML::CommonStructure::NamedElement>			emptyElement;

	std::stringstream	operationStream;
	UMLConfig		config;
	std::string		signature(buildOperationSignature(o,
				  allTypeNames,
				  false,								// includeClass
				  false,								// fullyQualifyClass
				  config.isOperationTemplates(emptyElement, localFlags),		// includeTemplates
				  config.isOperationParameters(emptyElement, localFlags),		// includeParameters
				  config.isOperationNames(emptyElement, localFlags),			// includeParameterNames
				  config.isOperationQualifyParameters(emptyElement, localFlags),	// fullyQualifyParameterTypes
				  true));								// includeDefaults

	operationStream << "{method} " << getVisibilityString(o->getVisibility()) << signature << std::string("\n");

	return std::make_tuple(operationStream.str(), allTypeNames);
}

std::string UMLExporter::buildOperationSignature(const std::shared_ptr<const UML::Classification::Operation> op,
  std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>> & allTypeNames,
  bool includeClass,
  bool fullyQualifyClass,
  bool includeTemplates,
  bool includeParameters,
  bool includeParameterNames,
  bool fullyQualifyParameterTypes,
  bool includeDefaults) const
{
	std::stringstream	signature;
	std::stringstream	qualifierStereotypes;

	if (includeClass)
	{
		std::string								typeString;
		std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>>	typeNames;

		std::tie(typeString, typeNames)	=
		  rebuildTypeString(op->getClassKW(), fullyQualifyClass, true, true);
		allTypeNames.merge(typeNames);

		signature << typeString << "::";
	}

	signature << op->getName();

	if (includeTemplates)
		signature << getTemplateBindingString(op);

	if (includeParameters)
	{
		signature << "(";

		bool			firstParameter(true);
		std::stringstream	returnAsParameter;

		for (const std::shared_ptr<UML::Classification::Parameter> & p : op->getOwnedParameterRedefined())
		{
			if (p->getDirection() == UML::Classification::RETURN)
			{
				std::string								typeString;
				std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>>	typeNames;

				std::tie(typeString, typeNames)	=
				  rebuildTypeString(p->getType(), fullyQualifyParameterTypes, true, true);
				returnAsParameter << typeString;
				allTypeNames.merge(typeNames);
				continue;
			}

			if (firstParameter)
				firstParameter	= false;
			else
				signature << ", ";

			if (includeParameterNames)
				signature << p->getName() << " : ";

			switch(p->getDirection())
			{
			case UML::Classification::IN:
				signature << "in ";
				break;
			case UML::Classification::INOUT:
				signature << "inout ";
				break;
			case UML::Classification::OUT:
				signature << "out ";
				break;
			case UML::Classification::RETURN:
				break;
			}

			std::string								typeString;
			std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>>	typeNames;

			std::tie(typeString, typeNames)	=
			  rebuildTypeString(p->getType(), fullyQualifyParameterTypes, true, true);
			    signature << typeString;
			    allTypeNames.merge(typeNames);

			if (includeDefaults && !p->getDefaultKW().empty())
				signature << " = " << flattenPlantUMLLineText(p->getDefaultKW());
		}

		if (firstParameter)	// i.e., there were no parameters
			signature << "void";

		signature << ")";

		if (op->getType())
		{
			std::string								typeString;
			std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>>	typeNames;

			std::tie(typeString, typeNames)	=
			  rebuildTypeString(op->getType(), fullyQualifyParameterTypes, true, true);
			signature << " : " << (typeString.empty() ? "void" : typeString);
			allTypeNames.merge(typeNames);
		}
		else if (!returnAsParameter.str().empty())
			signature << " : " << returnAsParameter.str();
		else
			signature << " : void";	// This shouldn't happen.
	}

	std::string		qualifierSeparator(" ");

	for (const std::shared_ptr<UML::Packages::Stereotype> & stereotype : op->getStereotype())
		if (dynamic_cast<StereotypeConst *>(stereotype.get()) ||
		  dynamic_cast<StereotypeVolatile *>(stereotype.get()) ||
		  dynamic_cast<StereotypeLValueRefQualified *>(stereotype.get()) ||
		  dynamic_cast<StereotypeRValueRefQualified *>(stereotype.get()) ||
		  dynamic_cast<StereotypeVariadic *>(stereotype.get()))
		{
			std::string	stereotypeString(getStereotypeString(stereotype));

			if (!stereotypeString.empty())
			{
				qualifierStereotypes << qualifierSeparator << "<<" << stereotypeString << ">>";
			}
		}

	signature << qualifierStereotypes.str();

	return signature.str();
}

const std::string UMLExporter::getVisibilityString(UML::CommonStructure::VisibilityKind vk) const
{
	static const std::string	plus("+");
	static const std::string	minus("-");
	static const std::string	sharp("#");

	switch(vk)
	{
	case UML::CommonStructure::PUBLIC:
		return plus;
	case UML::CommonStructure::PROTECTED:
		return sharp;
	case UML::CommonStructure::PRIVATE:
	default:
		return minus;
	}
}

const std::tuple<const std::string, const std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>>>
  UMLExporter::rebuildTypeString(const std::shared_ptr<const UML::CommonStructure::Type> type,
  bool qualifyType,
  bool includeTemplates,
  bool useTemplateBinding) const
{
	std::stringstream							typeStream;
	std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>>	typeNames;
	std::shared_ptr<const UML::Classification::Classifier>
	  c(std::dynamic_pointer_cast<const UML::Classification::Classifier>(type));

	if (c)
	{
		if (!isBuiltInType(type->getName()))
			typeNames.insert(type);

		//
		// TODO:  Put descent of typedefs via recursive descent of getSubstitution()->getContract()->getName() here.
		//
		if (includeTemplates && useTemplateBinding && !c->getTemplateBinding().empty())
		{
			std::string	nextSeparator;

			typeStream << (qualifyType ? buildQualifiedName(type) : type->getName()) << "<";

			for (const std::shared_ptr<UML::CommonStructure::TemplateBinding> tb : c->getTemplateBinding())
			{
				std::shared_ptr<const UML::CommonStructure::NamedElement>
				  tbbe(std::dynamic_pointer_cast<const UML::CommonStructure::NamedElement>(tb->getBoundElement()));

				if (tbbe && !isBuiltInType(tbbe->getName()))
					typeNames.insert(tbbe);

				for (const std::shared_ptr<UML::CommonStructure::TemplateParameterSubstitution> tps :
				  tb->getParameterSubstitution())
				{
					std::string	peName;

					if (tps->getFormal())
					{
						const std::shared_ptr<const UML::Classification::Property>
						  pe(std::dynamic_pointer_cast<const UML::Classification::Property>
						  (tps->getFormal()->getOwnedParameteredElement()));

						if (pe)
							peName	= pe->getName() + " : ";
					}

					const std::shared_ptr<UML::CommonStructure::Type>	ownedActualType
					  (std::dynamic_pointer_cast<UML::CommonStructure::Type>(tps->getOwnedActual()));

					typeStream << nextSeparator << peName;

					if (ownedActualType)
					{
						auto [subTypeString, subTypes] = rebuildTypeString(ownedActualType,
						  qualifyType, includeTemplates, useTemplateBinding);

						typeStream << subTypeString;

						if (!isBuiltInType(ownedActualType->getName()))
							typeNames.insert(ownedActualType);
						typeNames.insert(subTypes.begin(), subTypes.end());
					}
					else
					{
						const std::shared_ptr<UML::CommonStructure::NamedElement>	ownedActual
						  (std::dynamic_pointer_cast<UML::CommonStructure::NamedElement>
						   (tps->getOwnedActual()));
						std::string							paramName
						  (ownedActual ? buildQualifiedName(ownedActual) : "anonymous");

						typeStream << paramName;

						if (!isBuiltInType(ownedActual->getName()))
							typeNames.insert(ownedActual);
					}

					nextSeparator	= ", ";
				}
			}

			typeStream << ">";
		}
		else if (includeTemplates &&
		  c->getOwnedTemplateSignature() &&
		  !c->getOwnedTemplateSignature()->getParameter().empty())
		{
			std::string	nextSeparator;

			typeStream << (qualifyType ? buildQualifiedName(type) : type->getName()) << "<";

			for (const std::shared_ptr<const UML::CommonStructure::TemplateParameter> tp :
			  c->getOwnedTemplateSignature()->getParameter())
			{
				const std::shared_ptr<const UML::Classification::Property>
				  pe(std::dynamic_pointer_cast<const UML::Classification::Property>
				  (tp->getOwnedParameteredElement()));

				if (pe)
					typeStream << nextSeparator << pe->getName();
				else
					typeStream << nextSeparator << "anonymous";

				nextSeparator	= ", ";
			}

			typeStream << ">";
		}
		else
			typeStream << (qualifyType ? buildQualifiedName(type) : type->getName());
	}
	else if (!isBuiltInType(type->getName()))
	{
		typeStream << (qualifyType ? buildQualifiedName(type) : type->getName());

		typeNames.insert(type);
	}
	else
		typeStream << type->getName();

	return std::make_tuple(typeStream.str(), typeNames);
}

bool UMLExporter::isBuiltInType(const std::string & t) const
{
	for (const std::string & bt : basicTypes)
		if (bt == t)
			return true;

	return false;
}

bool UMLExporter::isSimpleDrawableType(const std::shared_ptr<const UML::CommonStructure::NamedElement> & type) const
{
	if (!type || isBuiltInType(type->getName()) ||
	  std::dynamic_pointer_cast<const UML::SimpleClassifiers::DataType>(type))
		return true;

	//
	// Function and function-pointer pseudo-types are synthesized into names such as "int()(int, int)".
	// These are useful in field signatures but should not become standalone diagram nodes or associations.
	//
	return type->getName().contains(")(");
}

std::string UMLExporter::getTemplateString(const std::shared_ptr<const UML::CommonStructure::TemplateableElement> templatedElement)
  const
{
	std::string			parameterSeparator("<");
	std::stringstream		templateStream;
	std::vector<std::string>	tps;

	getTemplateParameterStrings(templatedElement, tps);

	for (const std::string & p : tps)
	{
		templateStream << parameterSeparator << p;
		parameterSeparator	= ", ";
	}

	if (!tps.empty())
		templateStream << ">";

	return templateStream.str();
}

void
  UMLExporter::getTemplateParameterStrings(const std::shared_ptr<const UML::CommonStructure::TemplateableElement> templatedElement,
  std::vector<std::string> & parameterStrings) const
{
	parameterStrings.clear();

	if (!templatedElement->getOwnedTemplateSignature())
		return;

	for (const std::shared_ptr<const UML::CommonStructure::TemplateParameter> p :
	  templatedElement->getOwnedTemplateSignature()->getOwnedParameter())
	{
		std::stringstream					parameter;
		std::shared_ptr<const UML::Classification::Property>
		  property(std::dynamic_pointer_cast<UML::Classification::Property>(p->getParameteredElement()));

		if (property)
		{
			parameter << (property->getName().empty() ? "_" : property->getName());

			if (property->getType())
				parameter << " : " << property->getType()->getName();
		}

		std::shared_ptr<const UML::CommonStructure::Type>
		  def(std::dynamic_pointer_cast<UML::CommonStructure::Type>(p->getDefaultKW()));

		if (def)
			parameter << " = " << def->getName();

		if (!parameter.str().empty())
			parameterStrings.emplace_back(parameter.str());
	}
}

std::string UMLExporter::getTemplateBindingString
  (const std::shared_ptr<const UML::CommonStructure::TemplateableElement> templateElement) const
{
	std::string			parameterSeparator("<");
	std::stringstream		templateStream;
	std::vector<std::string>	tps;

	getTemplateParameterBindingStrings(templateElement, tps);

	for (const std::string & p : tps)
	{
		templateStream << parameterSeparator << p;
		parameterSeparator	= ", ";
	}

	if (!tps.empty())
		templateStream << ">";

	return templateStream.str();
}

void UMLExporter::getTemplateParameterBindingStrings
  (const std::shared_ptr<const UML::CommonStructure::TemplateableElement> templatedElement,
  std::vector<std::string> & parameterStrings) const
{
	parameterStrings.clear();

	if (templatedElement->getTemplateBinding().empty())
		return;

	for (const std::shared_ptr<UML::CommonStructure::TemplateBinding> tb : templatedElement->getTemplateBinding())
	{
		for (const std::shared_ptr<UML::CommonStructure::TemplateParameterSubstitution> tps :
		  tb->getParameterSubstitution())
		{
			const std::shared_ptr<UML::CommonStructure::Type>	ownedActualType
			  (std::dynamic_pointer_cast<UML::CommonStructure::Type>(tps->getOwnedActual()));

			if (ownedActualType)
			{
				auto [subTypeString, subTypes]	= rebuildTypeString(ownedActualType, true, true, true);

				parameterStrings.emplace_back(subTypeString);
			}
			else
			{
				const std::shared_ptr<UML::CommonStructure::NamedElement>	ownedActual
				  (std::dynamic_pointer_cast<UML::CommonStructure::NamedElement>(tps->getOwnedActual()));
				std::string							paramName
				  (ownedActual ? buildQualifiedName(ownedActual) : "anonymous");

				parameterStrings.emplace_back(paramName);
			}
		}
	}
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
// Class Diagram Methods
//
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
// Sequence Diagram Methods
//
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void UMLExporter::generateSequenceDiagram(const UMLConfig & config,
  const std::set<std::string> & targetClasses,
  const std::set<std::string> & targetFunctions,
  const std::vector<std::shared_ptr<UML::CommonStructure::Namespace>> & namespaces,
  const std::vector<std::shared_ptr<UML::StructuredClassifiers::Class>> & classes,
  std::stringstream & umlString) const
{
	umlString << openDiagram();

	if (UMLConfig().isEnableAutonumber())
		umlString << "\nautonumber\n\n";

	std::set<std::shared_ptr<const UML::StructuredClassifiers::Class>>		classesToDraw;
	SequenceDiagram									diagram(config);

	for (const std::shared_ptr<const UML::StructuredClassifiers::Class> c : classes)
	{
		if (!c)
		{
			LLVM_DEBUG({llvm::dbgs() << "Found NULL class\n"; });
			continue;
		}

		if (config.isDrawNamedElement(c, targetClasses, config.getLocalFlags(c)))
			classesToDraw.insert(c);
	}

	for (const std::shared_ptr<const UML::StructuredClassifiers::Class> c : classes)
	{
		if (!c || classesToDraw.contains(c))
			continue;

		if (c->getName() != UTILITY_CLASS_LABEL && c->getName() != OPERATOR_CLASS_LABEL)
			continue;

		const std::set<ConfigFlags> &	localFlags(config.getLocalFlags(c));

		for (const std::shared_ptr<const UML::Classification::Operation> op : c->getOwnedOperation())
			if (config.isDrawFunction(op, targetFunctions, localFlags))
			{
				classesToDraw.insert(c);
				break;
			}
	}

	//
	// The explicitly requested classes that need to be drawn first.
	//
	std::stringstream	mainOutClasses;

	for (const std::shared_ptr<const UML::StructuredClassifiers::Class> c : classesToDraw)
	{
		std::string	className(buildQualifiedName(c));
		std::string	classAlias(buildAlias(c));
		bool		anyFunctionsDrawn(false);

		diagram.initialClass	= c;

		fixReceiverName(className);

		for (const std::shared_ptr<const UML::Classification::Operation> op : c->getOwnedOperation())
		{
			const std::set<ConfigFlags> &					localFlags(config.getLocalFlags(c));

			if (config.isDrawFunction(op, targetFunctions, localFlags))
			{
				if (op->getMethod().empty())
				{
					LLVM_DEBUG({llvm::dbgs() << "Requested function " <<
					  buildQualifiedFunctionIdentifier(className, op) <<
					  " not drawn because no function body is defined.\n"; });
				}
				else
				{
					anyFunctionsDrawn	= true;
					diagram.drawnClasses.insert(c);
					drawFunction(diagram, classes, className, classAlias, "", op->getName(), op, true);
				}
			}
		}

		if (anyFunctionsDrawn)
		{
			diagram.drawnClasses.insert(c);

			std::stringstream	nameStream;

			nameStream << (UMLConfig().isSimpleSequenceObjects() ? c->getName() : className);

			if (UMLConfig().isSequenceObjectTemplates())
			{
				std::string	templateString(getTemplateBindingString(c));

				if (templateString.empty())
					templateString	= getTemplateString(c);

				nameStream << templateString;
			}

			//
			// TODO:  Put typedef descent here, too.
			//
			std::stringstream	typedefs;
			std::string		separator;

			if (!c->getSubstitution().empty())
				for (std::shared_ptr<UML::Classification::Substitution> substitution = c->getSubstitution()[0];
				  substitution;
				  substitution = substitution->getContract()->getSubstitution().empty() ?
				    std::shared_ptr<UML::Classification::Substitution>() :
				    substitution->getContract()->getSubstitution()[0])
				{
					typedefs << separator << substitution->getContract()->getName();
					separator	= "\n";
				}

			drawSequenceClass(mainOutClasses, nameStream.str(), classAlias, typedefs.str());
		}
	}

	umlString <<
	  "\n" <<
	  mainOutClasses.str() <<
	  "\n" <<
	  diagram.outClasses.str() <<
	  "\n' ---- Messages ==================================\n" <<
	  diagram.outMessages.str() <<
	  "\n" <<
	  closeDiagram();
}

void UMLExporter::fixReceiverName(std::string & name) const
{
	if (name[0] != '<')
		return;

	if (name == UTILITY_CLASS_LABEL)
		name	= UMLConfig().getUtilityPseudoclass();

	if (name == OPERATOR_CLASS_LABEL)
		name	= UMLConfig().getOperatorPseudoclass();
}

void UMLExporter::drawSequenceClass(std::stringstream & outClasses, const std::string & name, const std::string & alias,
  const std::string & typedefs) const
{
	outClasses << "participant \"" << name << "\" as " << alias << "\n";

	if (!typedefs.empty())
		outClasses << "note over " << alias << "\n" << "Typedefs:\n" << typedefs << "\nend note\n";
}

bool UMLExporter::isSequenceClassDrawn(const std::string & name,
  const std::set<std::shared_ptr<const UML::StructuredClassifiers::Class>> & drawnClasses) const
{
	for (std::shared_ptr<const UML::StructuredClassifiers::Class> receiver : drawnClasses)
		if (buildAlias(receiver) == name)
			return true;

	return false;
}

std::tuple<std::shared_ptr<const UML::StructuredClassifiers::Class>, bool /* is new */>
  UMLExporter::findActualReceiver(const std::string & receiverName,
  const std::set<std::shared_ptr<const UML::StructuredClassifiers::Class>> & drawnClasses,
  const std::vector<std::shared_ptr<UML::StructuredClassifiers::Class>> & allClasses) const
{
	for (std::shared_ptr<const UML::StructuredClassifiers::Class> receiver : drawnClasses)
		if (buildQualifiedName(receiver) == receiverName)
			return std::make_tuple(receiver, false);

	for (std::shared_ptr<UML::StructuredClassifiers::Class> receiver : allClasses)
		if (buildQualifiedName(receiver) == receiverName)
			return std::make_tuple(receiver, true);

	return std::make_tuple(std::shared_ptr<const UML::StructuredClassifiers::Class>(), false);
}

const std::string UMLExporter::buildAliasFromName(const std::string & name) const
{
	std::stringstream	alias;
	bool			firstColon(true);

	for (auto c : name)
		if (c == ':')
		{
			if (firstColon)
				alias << '_';

			firstColon	= !firstColon;
		}
		else
			alias << c;

	return alias.str();
}

bool UMLExporter::drawFunction(SequenceDiagram & diagram,
  const std::vector<std::shared_ptr<UML::StructuredClassifiers::Class>> & classes,
  const std::string & className,
  const std::string & classAlias,
  const std::string & returnAlias,
  const std::string & returnOp,
  const std::shared_ptr<const UML::Classification::Operation> op,
  bool isFirst) const
{
	bool	explicitReturn(false);

	if (op->getMethod().empty())
		return explicitReturn;

	std::shared_ptr<UML::Interactions::Interaction>				interaction
	  (std::dynamic_pointer_cast<UML::Interactions::Interaction>(op->getMethod()[0]));

	//
	// This probably is redundant with the getMethod().empty() test above.
	//
	if (!interaction)
		return explicitReturn;

	std::shared_ptr<UML::Interactions::BehaviorExecutionSpecification>	beSpec;

	for (std::shared_ptr<UML::Interactions::InteractionFragment> fragment : interaction->getFragment())
	{
		beSpec	= std::dynamic_pointer_cast<UML::Interactions::BehaviorExecutionSpecification>(fragment);

		if (beSpec)
			break;
	}

	if (!beSpec)
	{
		LLVM_DEBUG({llvm::dbgs() << "Requested function " << className << "::" << op->getName() <<
		  " not drawn because malformed function has no BehaviorExecutionSpecification.\n"; });
		return explicitReturn;
	}

	diagram.recursionStack.emplace_back(buildQualifiedFunctionIdentifier(className, op));

	std::shared_ptr<UML::Interactions::OccurrenceSpecification>		start(beSpec->getStart());
	std::shared_ptr<UML::Interactions::OccurrenceSpecification>		finish(beSpec->getFinish());

	if (isFirst && start->getToBefore()[0]->getAfter() != finish)
	{
		diagram.outMessages << "== " << buildQualifiedFunctionIdentifier(className, op) << " ==\n";
		diagram.outMessages << "[-> " << classAlias << " : " << op->getName() << "\n";
	}

	addGotoComments(interaction->getOwnedComment(), classAlias, diagram.outMessages);

	explicitReturn	|= extractStatements(diagram, classes, classAlias, returnAlias, returnOp, start, finish);

	if (isFirst && !explicitReturn && start->getToBefore()[0]->getAfter() != finish)
		diagram.outMessages << "[<-- " << classAlias << " : " << op->getName() << "\n";

	diagram.recursionStack.pop_back();

	return explicitReturn;
}

bool UMLExporter::extractStatements(SequenceDiagram & diagram,
  const std::vector<std::shared_ptr<UML::StructuredClassifiers::Class>> & classes,
  const std::string & classAlias,
  const std::string & returnAlias,
  const std::string & returnOp,
  std::shared_ptr<UML::Interactions::OccurrenceSpecification> start,
  std::shared_ptr<UML::Interactions::OccurrenceSpecification> finish) const
{
	bool	explicitReturn(false);

	//
	// Note:  This implementation expects that each OccurrenceSpecification belongs to
	// exactly one Interaction.  If that turns out to not be the case then calls
	// to getAfter will need to be replaced for a seach of the getToBefore vector for the
	// after that belongs to the current interaction.
	//
	for (std::shared_ptr<UML::Interactions::OccurrenceSpecification> occurrence = start->getToBefore()[0]->getAfter();
	  occurrence != finish;
	  occurrence = occurrence->getToBefore()[0]->getAfter())
	{
		std::shared_ptr<UML::Interactions::MessageOccurrenceSpecification> messageOccurrence
		  (std::dynamic_pointer_cast<UML::Interactions::MessageOccurrenceSpecification>(occurrence));

		if (messageOccurrence)
		{
			std::shared_ptr<UML::Interactions::Message>	message(messageOccurrence->getMessage());
			std::shared_ptr<UML::Interactions::MessageOccurrenceSpecification>
			  event(std::dynamic_pointer_cast<UML::Interactions::MessageOccurrenceSpecification>
			  (message->getReceiveEvent()));

			if (event)
			{
				if (message->getMessageSort() == UML::Interactions::REPLY)
				{
					if (returnAlias.empty())
						diagram.outMessages << " [<-- " << classAlias << " : " << returnOp << "\n";
					else
						diagram.outMessages << returnAlias << " <-- " << classAlias << " : " <<
						  returnOp << "\n";

					const std::set<ConfigFlags> &
					  localFlags(diagram.config.getLocalFlags(diagram.initialClass));

					addSequenceComments(message->getOwnedComment(),
					  diagram.config.isDrawComments(diagram.initialClass, localFlags) &&
					    diagram.config.isDrawCallLocationComments(diagram.initialClass, localFlags),
					  "",
					  diagram.outMessages);

					explicitReturn	= true;
				}
				else
					extractFunction(diagram, event, message, classes, classAlias);
			}
			else
				explicitReturn	|= extractBlock(diagram, message, classes, classAlias, returnAlias, returnOp);
		}
	}

	return explicitReturn;
}

bool UMLExporter::extractBlock(SequenceDiagram & diagram,
  std::shared_ptr<UML::Interactions::Message> message,
  const std::vector<std::shared_ptr<UML::StructuredClassifiers::Class>> & classes,
  const std::string & classAlias,
  const std::string & returnAlias,
  const std::string & returnOp) const
{
	bool	explicitReturn(false);

	std::shared_ptr<UML::Interactions::Interaction>	tmpStmt(message->getInteraction());

	for (std::shared_ptr<UML::Interactions::InteractionFragment> fragment : tmpStmt->getFragment())
		if (std::shared_ptr<UML::Interactions::CombinedFragment> cf =
		  std::dynamic_pointer_cast<UML::Interactions::CombinedFragment>(fragment))
		{
			std::string	groupType;

			switch(cf->getInteractionOperator())
			{
			case UML::Interactions::ALT:
				groupType	= "alt";
				break;
			case UML::Interactions::LOOP:
				groupType	= "loop";
				break;
			case UML::Interactions::SEQ:
			default:
				groupType	= "group";
				break;
			}

			for (std::shared_ptr<UML::Interactions::InteractionOperand> operand : cf->getOperand())
			{
				const std::set<ConfigFlags> &	localFlags(diagram.config.getLocalFlags(diagram.initialClass));

					addSequenceComments(operand->getOwnedComment(),
					  diagram.config.isDrawComments(diagram.initialClass, localFlags) &&
					    diagram.config.isDrawBlockLocationComments(diagram.initialClass, localFlags),
					  classAlias,
					  diagram.outMessages);

					if (operand->getGuard() && operand->getGuard()->getSpecification())
						diagram.outMessages << groupType << " " <<
						  flattenPlantUMLLineText(operand->getGuard()->getSpecification()->stringValue()) <<
						  "\n";
					else
						diagram.outMessages << groupType << "\n";

				for (const std::shared_ptr<UML::Interactions::InteractionFragment> fragment:
				  operand->getFragment())
					if (const std::shared_ptr<UML::Interactions::Interaction> block =
					  std::dynamic_pointer_cast<UML::Interactions::Interaction>(fragment))
					{
						std::shared_ptr<UML::Interactions::BehaviorExecutionSpecification>	beSpec;

						for (std::shared_ptr<UML::Interactions::InteractionFragment> fragment :
						  block->getFragment())
						{
							beSpec	= std::dynamic_pointer_cast
							  <UML::Interactions::BehaviorExecutionSpecification>(fragment);

							if (beSpec)
								break;
						}

						if (!beSpec)
						{
							LLVM_DEBUG({llvm::dbgs() << "Requested block in " << classAlias <<
							  " not drawn because malformed interaction has no "
							  "BehaviorExecutionSpecification.\n"; });
							continue;
						}

						std::shared_ptr<UML::Interactions::OccurrenceSpecification>
						  start(beSpec->getStart());
						std::shared_ptr<UML::Interactions::OccurrenceSpecification>
						  finish(beSpec->getFinish());

						addGotoComments(fragment->getOwnedComment(), classAlias, diagram.outMessages);

						explicitReturn	|= extractStatements(diagram, classes, classAlias,
						  returnAlias, returnOp, start, finish);
					}

				//
				// If this is an alt/else, don't close it until after all operands.
				//
				if (cf->getInteractionOperator() == UML::Interactions::ALT)
					groupType	= "else";
				else
					diagram.outMessages << "end\n";
			}

			if (cf->getInteractionOperator() == UML::Interactions::ALT)
				diagram.outMessages << "end\n";
		}

	return explicitReturn;
}

static bool isVirtualPointerDispatchMessage(const std::shared_ptr<UML::Interactions::Message> & message)
{
	for (const std::shared_ptr<UML::CommonStructure::Comment> & comment : message->getOwnedComment())
		if (comment->getBody().starts_with(VIRTUAL_POINTER_CALL_COMMENT_START))
			return true;

	return false;
}

static bool operationsMatch(const std::shared_ptr<const UML::Classification::Operation> & lhs,
  const std::shared_ptr<const UML::Classification::Operation> & rhs)
{
	return lhs && rhs && buildOperationSignatureKey(*lhs) == buildOperationSignatureKey(*rhs);
}

static bool classDerivesFrom(const std::shared_ptr<const UML::StructuredClassifiers::Class> & candidate,
  const std::shared_ptr<const UML::StructuredClassifiers::Class> & baseClass,
  std::set<const UML::StructuredClassifiers::Class *> & visited)
{
	if (!candidate || !baseClass || !visited.insert(candidate.get()).second)
		return false;

	for (const std::shared_ptr<const UML::Classification::Generalization> & generalization : candidate->getGeneralization())
		if (const std::shared_ptr<const UML::StructuredClassifiers::Class> parentClass =
		  std::dynamic_pointer_cast<const UML::StructuredClassifiers::Class>(generalization->getGeneral()))
			if (parentClass == baseClass || classDerivesFrom(parentClass, baseClass, visited))
				return true;

	return false;
}

static std::shared_ptr<const UML::Classification::Operation> resolveVirtualDispatchOperation(
  const std::shared_ptr<const UML::StructuredClassifiers::Class> & candidate,
  const std::shared_ptr<const UML::Classification::Operation> & prototype,
  std::set<const UML::StructuredClassifiers::Class *> & visited)
{
	if (!candidate || !prototype || !visited.insert(candidate.get()).second)
		return std::shared_ptr<const UML::Classification::Operation>();

	for (const std::shared_ptr<const UML::Classification::Operation> & candidateOp : candidate->getOwnedOperation())
		if (operationsMatch(candidateOp, prototype))
			return candidateOp;

	for (const std::shared_ptr<const UML::Classification::Generalization> & generalization : candidate->getGeneralization())
		if (const std::shared_ptr<const UML::StructuredClassifiers::Class> parentClass =
		  std::dynamic_pointer_cast<const UML::StructuredClassifiers::Class>(generalization->getGeneral()))
			if (const std::shared_ptr<const UML::Classification::Operation> resolvedOp =
			  resolveVirtualDispatchOperation(parentClass, prototype, visited))
				return resolvedOp;

	return std::shared_ptr<const UML::Classification::Operation>();
}

static std::vector<std::pair<std::shared_ptr<const UML::StructuredClassifiers::Class>,
  std::shared_ptr<const UML::Classification::Operation>>> collectVirtualDispatchTargets(
  const std::shared_ptr<const UML::StructuredClassifiers::Class> & baseClass,
  const std::shared_ptr<const UML::Classification::Operation> & prototype,
  const std::vector<std::shared_ptr<UML::StructuredClassifiers::Class>> & classes)
{
	std::vector<std::pair<std::shared_ptr<const UML::StructuredClassifiers::Class>,
	  std::shared_ptr<const UML::Classification::Operation>>>	targets;
	std::set<const UML::Classification::Operation *>				uniqueOperations;

	auto appendTarget =
	  [& targets, & uniqueOperations, & prototype]
	  (const std::shared_ptr<const UML::StructuredClassifiers::Class> & candidate)
	  {
		std::set<const UML::StructuredClassifiers::Class *>	visited;
		std::shared_ptr<const UML::Classification::Operation>	resolvedOp
		  (resolveVirtualDispatchOperation(candidate, prototype, visited));

		if (!resolvedOp || !uniqueOperations.insert(resolvedOp.get()).second)
			return;

		std::shared_ptr<const UML::StructuredClassifiers::Class> receiverClass
		  (std::dynamic_pointer_cast<const UML::StructuredClassifiers::Class>(resolvedOp->getClassKW()));

		targets.emplace_back(receiverClass ? receiverClass : candidate, resolvedOp);
	  };

	appendTarget(baseClass);

	for (const std::shared_ptr<UML::StructuredClassifiers::Class> & candidate : classes)
	{
		if (candidate == baseClass)
			continue;

		std::set<const UML::StructuredClassifiers::Class *>	visited;

		if (classDerivesFrom(candidate, baseClass, visited))
			appendTarget(candidate);
	}

	return targets;
}

void UMLExporter::extractFunction(SequenceDiagram & diagram,
  std::shared_ptr<UML::Interactions::MessageOccurrenceSpecification> event,
  std::shared_ptr<UML::Interactions::Message> message,
  const std::vector<std::shared_ptr<UML::StructuredClassifiers::Class>> & classes,
  const std::string & classAlias) const
{
	std::shared_ptr<UML::Interactions::Lifeline>		lifeline(event->getCoveredRedefined());
	std::shared_ptr<UML::Interactions::Interaction>		dummyReceiverClass(lifeline->getInteraction());
	std::string						actualReceiverName(dummyReceiverClass->getName());
	std::shared_ptr<const UML::StructuredClassifiers::Class> actualReceiver;
	bool							isNew(false);

	std::tie(actualReceiver, isNew)	= findActualReceiver(dummyReceiverClass->getName(), diagram.drawnClasses, classes);

	fixReceiverName(actualReceiverName);

	if (diagram.config.isSkipSTDObjects() && actualReceiverName.starts_with("std::"))
		return;

	std::string	actualReceiverAlias(actualReceiver ? buildAlias(actualReceiver) : buildAliasFromName(actualReceiverName));

	std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>>	allTypeNames;
	std::shared_ptr<const UML::Classification::Operation>			op
	  (std::dynamic_pointer_cast<UML::Classification::Operation>(message->getSignature()));

	const std::set<ConfigFlags> &	localFlags(diagram.config.getLocalFlags(diagram.initialClass));
	std::set<ConfigFlags>		funcLocalFlags;
	std::set<ConfigFlags>		classLocalFlags;

	assert(op && "Message found containing something other than an operation.");

	if (actualReceiver)
	{
		for (const std::shared_ptr<const UML::Classification::Operation> subOp : actualReceiver->getOwnedOperation())
		{
			std::string	fullName(buildQualifiedFunctionIdentifier(actualReceiverName, subOp));

			if (subOp->getName() == op->getName())
			{
				op	= subOp;
				break;
			}
		}

		funcLocalFlags	= diagram.config.getLocalFlags(op);
		classLocalFlags	= diagram.config.getLocalFlags(actualReceiver);
	}

	auto drawResolvedCall =
	  [& diagram, & classes, & classAlias, & message, & localFlags, this]
	  (const std::shared_ptr<const UML::StructuredClassifiers::Class> & resolvedReceiver,
	  const std::string & resolvedReceiverName,
	  const std::string & resolvedReceiverAlias,
	  const std::shared_ptr<const UML::Classification::Operation> & resolvedOp,
	  bool emitComments)
	  {
		std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>>	allTypeNames;
		const std::set<ConfigFlags> &	funcLocalFlags(diagram.config.getLocalFlags(resolvedOp));
		const std::set<ConfigFlags> &	classLocalFlags(diagram.config.getLocalFlags(resolvedReceiver));

		if (diagram.config.isNoDrawFunction(resolvedOp, funcLocalFlags) ||
		  diagram.config.isNoDrawFunction(resolvedReceiver, classLocalFlags))
			return;

		if (!diagram.config.isNoDrawCreate() &&
		  message->getMessageSort() == UML::Interactions::CREATEMESSAGE &&
		  classAlias != resolvedReceiverAlias)
			diagram.outMessages << "create " << resolvedReceiverAlias << "\n";

		diagram.outMessages << classAlias << " -> " << resolvedReceiverAlias <<
		  " : " <<
		  buildOperationSignature(resolvedOp,
		  allTypeNames,
		  false,
		  false,
		  diagram.config.isOperationTemplates(diagram.initialClass, localFlags),
		  diagram.config.isOperationParameters(diagram.initialClass, localFlags),
		  diagram.config.isOperationNames(diagram.initialClass, localFlags),
		  diagram.config.isOperationQualifyParameters(diagram.initialClass, localFlags),
		  false) << "\n";

		if (emitComments)
			addSequenceComments(message->getOwnedComment(),
			  diagram.config.isDrawComments(diagram.initialClass, localFlags) &&
			    diagram.config.isDrawCallLocationComments(diagram.initialClass, localFlags),
			  "",
			  diagram.outMessages);

		bool	explicitReturn(false);

		if (diagram.descent <= diagram.config.getMaxDescent() &&
		  !diagram.config.isNoDescendFunction(resolvedOp, funcLocalFlags) &&
		  !diagram.config.isNoDescendFunction(resolvedReceiver, localFlags))
		{
			std::string	fullName(buildQualifiedFunctionIdentifier(resolvedReceiverName, resolvedOp));

			if (!ifStackContains(diagram.recursionStack, fullName))
			{
				++diagram.descent;
				explicitReturn	= drawFunction(diagram, classes, resolvedReceiverName, resolvedReceiverAlias,
				  classAlias, message->getSignature()->getName(), resolvedOp, false);
				--diagram.descent;
			}
		}

		if (!explicitReturn)
			diagram.outMessages << classAlias << " <-- " << resolvedReceiverAlias << " : " <<
			  message->getSignature()->getName() << "\n";

		if (!diagram.config.isNoDrawCreate() &&
		  message->getMessageSort() == UML::Interactions::DELETEMESSAGE)
			diagram.outMessages << "destroy " << resolvedReceiverAlias << "\n";

		std::string	fixedReceiverAlias(resolvedReceiverAlias);

		fixReceiverName(fixedReceiverAlias);

		if (!isSequenceClassDrawn(fixedReceiverAlias, diagram.drawnClasses))
		{
			diagram.drawnClasses.insert(resolvedReceiver);

			std::stringstream	nameStream;

			nameStream << (UMLConfig().isSimpleSequenceObjects() ? resolvedReceiver->getName() : resolvedReceiverName);

			if (UMLConfig().isSequenceObjectTemplates())
			{
				std::string	templateString(getTemplateBindingString(resolvedReceiver));

				if (templateString.empty())
					templateString	= getTemplateString(resolvedReceiver);

				nameStream << templateString;
			}

			std::stringstream	typedefs;
			std::string		separator;

			if (!resolvedReceiver->getSubstitution().empty())
				for (std::shared_ptr<UML::Classification::Substitution> substitution = resolvedReceiver->getSubstitution()[0];
				  substitution;
				  substitution = substitution->getContract()->getSubstitution().empty() ?
				    std::shared_ptr<UML::Classification::Substitution>() :
				    substitution->getContract()->getSubstitution()[0])
				{
					typedefs << separator << substitution->getContract()->getName();
					separator	= "\n";
				}

			drawSequenceClass(diagram.outClasses, nameStream.str(), fixedReceiverAlias, typedefs.str());
		}
	  };

	if (actualReceiver && isVirtualPointerDispatchMessage(message))
	{
		const auto dispatchTargets(collectVirtualDispatchTargets(actualReceiver, op, classes));
		bool	firstTarget(true);
		std::string	groupType("alt");

		for (const auto & [resolvedReceiver, resolvedOp] : dispatchTargets)
		{
			diagram.outMessages << groupType << " virtual call in " << buildQualifiedName(resolvedReceiver) << "\n";
			drawResolvedCall(resolvedReceiver,
			  buildQualifiedName(resolvedReceiver),
			  buildAlias(resolvedReceiver),
			  resolvedOp,
			  std::exchange(firstTarget, false));
			groupType	= "else";
		}

		if (!dispatchTargets.empty())
		{
			diagram.outMessages << "end\n";
			return;
		}
	}

	if (!diagram.config.isNoDrawFunction(op, funcLocalFlags) &&
	  // Don't test for flags on the class if there isn't one.
	  ((actualReceiver && !diagram.config.isNoDrawFunction(actualReceiver, classLocalFlags)) ||
	    (!actualReceiver && !diagram.config.isNoDrawFunction(actualReceiverName))))
	{
		if (!diagram.config.isNoDrawCreate() &&
		  message->getMessageSort() == UML::Interactions::CREATEMESSAGE &&
		  classAlias != actualReceiverAlias)
			diagram.outMessages << "create " << actualReceiverAlias << "\n";

		diagram.outMessages << classAlias << " -> " << actualReceiverAlias <<
		  " : " <<
		  buildOperationSignature(op,
		  allTypeNames,
		  false,
		  false,
		  diagram.config.isOperationTemplates(diagram.initialClass, localFlags),
		  diagram.config.isOperationParameters(diagram.initialClass, localFlags),
		  diagram.config.isOperationNames(diagram.initialClass, localFlags),
		  diagram.config.isOperationQualifyParameters(diagram.initialClass, localFlags),
		  false) << "\n";

		addSequenceComments(message->getOwnedComment(),
		  diagram.config.isDrawComments(diagram.initialClass, localFlags) &&
		    diagram.config.isDrawCallLocationComments(diagram.initialClass, localFlags),
		  "",
		  diagram.outMessages);

		bool	explicitReturn(false);

		if (actualReceiver &&
		  diagram.descent <= diagram.config.getMaxDescent() &&
		  !diagram.config.isNoDescendFunction(op, funcLocalFlags) &&
		  !diagram.config.isNoDescendFunction(actualReceiver, localFlags))
			for (const std::shared_ptr<const UML::Classification::Operation> subOp :
			  actualReceiver->getOwnedOperation())
			{
				std::string			fullName(buildQualifiedFunctionIdentifier(actualReceiverName,subOp));

				if (subOp->getName() == message->getSignature()->getName() &&
				  !ifStackContains(diagram.recursionStack, fullName))
				{
					++diagram.descent;
					explicitReturn	= drawFunction(diagram, classes, actualReceiverName, actualReceiverAlias,
					  classAlias, message->getSignature()->getName(), subOp, false);
					--diagram.descent;
					break;
				}
			}

		if (!explicitReturn)
			diagram.outMessages << classAlias << " <-- " << actualReceiverAlias << " : " <<
			  message->getSignature()->getName() << "\n";

		if (!diagram.config.isNoDrawCreate() &&
		  message->getMessageSort() == UML::Interactions::DELETEMESSAGE)
			diagram.outMessages << "destroy " << actualReceiverAlias << "\n";

		if (actualReceiver)
		{

			fixReceiverName(actualReceiverAlias);

			if (isNew)
			{
				std::stringstream	nameStream;

				nameStream << (UMLConfig().isSimpleSequenceObjects() ? actualReceiver->getName():actualReceiverName);

				if (UMLConfig().isSequenceObjectTemplates())
				{
					std::string	templateString(getTemplateBindingString(actualReceiver));

					if (templateString.empty())
						templateString	= getTemplateString(actualReceiver);

					nameStream << templateString;
				}

				if (!isSequenceClassDrawn(actualReceiverAlias, diagram.drawnClasses))
				{
					diagram.drawnClasses.insert(actualReceiver);

					//
					// TODO:  Put typedef descent here, too.
					//
					std::stringstream	typedefs;
					std::string		separator;

					if (!actualReceiver->getSubstitution().empty())
						for (std::shared_ptr<UML::Classification::Substitution>
						  substitution = actualReceiver->getSubstitution()[0];
						  substitution;
						  substitution = substitution->getContract()->getSubstitution().empty() ?
						    std::shared_ptr<UML::Classification::Substitution>() :
						    substitution->getContract()->getSubstitution()[0])
						{
							typedefs << separator << substitution->getContract()->getName();
							separator	= "\n";
						}

					drawSequenceClass(diagram.outClasses, nameStream.str(), actualReceiverAlias, typedefs.str());
				}
			}
		}
		else
		{
			fixReceiverName(actualReceiverAlias);

			if (!isSequenceClassDrawn(actualReceiverAlias, diagram.drawnClasses))
			{
				drawSequenceClass(diagram.outClasses, actualReceiverName, actualReceiverAlias, "");

				std::shared_ptr<UML::StructuredClassifiers::Class> dummyClass(new UML::StructuredClassifiers::Class);

				dummyClass->setName(actualReceiverName);
				diagram.drawnClasses.insert(dummyClass);
			}
		}
	}
}

std::string UMLExporter::buildQualifiedFunctionIdentifier(const std::string & className,
  const std::shared_ptr<const UML::Classification::Operation> op) const
{
	if (op->getName().contains("::"))
		return op->getName();

	return className + "::" + op->getName();
}

bool UMLExporter::ifStackContains(const std::vector<std::string> & recursionStack, const std::string & name) const
{
	for (const std::string & candidate : recursionStack)
		if (candidate == name)
			return true;

	return false;
}

void UMLExporter::addSequenceComments(const std::vector<std::shared_ptr<UML::CommonStructure::Comment>> & comments,
  bool drawLocationComments,
  const std::string classAlias,
  std::stringstream & outMessages) const
{
	for (const std::shared_ptr<const UML::CommonStructure::Comment> comment : comments)
	{
			if (drawLocationComments && comment->getBody().starts_with(COMMENT_START))
			{
				if (classAlias.empty())
					outMessages << "note right\n" << sanitizePlantUMLNoteBody(comment->getBody()) << "\nend note\n";
				else
					outMessages << "note over " << classAlias << "\n" << sanitizePlantUMLNoteBody(comment->getBody()) <<
					  "\nend note\n";
			}
		}
}

void UMLExporter::addGotoComments(const std::vector<std::shared_ptr<UML::CommonStructure::Comment>> & comments,
  const std::string classAlias,
  std::stringstream & outMessages) const
{
	for (const std::shared_ptr<const UML::CommonStructure::Comment> comment : comments)
	{
		if (!comment->getBody().starts_with("Goto:  "))
		{
			outMessages << "note over " << classAlias << "\n" << sanitizePlantUMLNoteBody(comment->getBody()) <<
			  "\nend note\n";
		}
	}
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
// Sequence Diagram Methods
//
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
// Generalization  Diagram Methods
//
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void UMLExporter::gatherAncestors(const UMLConfig & config,
  const std::set<std::string> & targetClasses,
  const std::vector<std::shared_ptr<UML::StructuredClassifiers::Class>> & classes,
  std::set<std::shared_ptr<UML::StructuredClassifiers::Class>> & ancestors) const
{
	std::queue<std::shared_ptr<UML::StructuredClassifiers::Class>>	pendingClasses;

	for (const std::shared_ptr<UML::StructuredClassifiers::Class> c : classes)
	{
		if (!c)
		{
			LLVM_DEBUG({llvm::dbgs() << "Found NULL class\n"; });
			continue;
		}

		if (config.isDrawNamedElement(c, targetClasses, config.getLocalFlags(c)))
			pendingClasses.push(c);
	}

	while (!pendingClasses.empty())
	{
		std::shared_ptr<UML::StructuredClassifiers::Class>	c(pendingClasses.front());

		pendingClasses.pop();
		ancestors.insert(c);

		for (const std::shared_ptr<UML::Classification::Generalization> generalization : c->getGeneralization())
		{
			std::shared_ptr<UML::StructuredClassifiers::Class>
			  generalClass(std::dynamic_pointer_cast<UML::StructuredClassifiers::Class>
			    (generalization->getGeneral()));

			if (generalClass)
				pendingClasses.push(generalClass);
		}
	}
}

void UMLExporter::gatherDescendants(const UMLConfig & config,
  const std::set<std::string> & targetClasses,
  const std::vector<std::shared_ptr<UML::StructuredClassifiers::Class>> & classes,
  std::set<std::shared_ptr<UML::StructuredClassifiers::Class>> & descendants) const
{
	std::queue<std::shared_ptr<UML::StructuredClassifiers::Class>>	pendingClasses;

	for (const std::shared_ptr<UML::StructuredClassifiers::Class> c : classes)
	{
		if (!c)
		{
			LLVM_DEBUG({llvm::dbgs() << "Found NULL class\n"; });
			continue;
		}

		if (config.isDrawNamedElement(c, targetClasses, config.getLocalFlags(c)))
			pendingClasses.push(c);
	}

	while (!pendingClasses.empty())
	{
		std::shared_ptr<UML::StructuredClassifiers::Class>	c(pendingClasses.front());

		pendingClasses.pop();
		descendants.insert(c);

		for (const std::shared_ptr<UML::StructuredClassifiers::Class> d : classes)
		{
			for (const std::shared_ptr<UML::Classification::Generalization> generalization : d->getGeneralization())
			{
				std::shared_ptr<UML::StructuredClassifiers::Class>
				  generalClass(std::dynamic_pointer_cast<UML::StructuredClassifiers::Class>
				    (generalization->getGeneral()));

				if (generalClass == c)
				{
					pendingClasses.push(d);
					break;
				}
			}
		}
	}
}

void UMLExporter::generateGeneralizationDiagram(const UMLConfig & config,
  const std::set<std::shared_ptr<UML::StructuredClassifiers::Class>> & classes,
  std::stringstream & umlString) const
{
	umlString << openDiagram();

	std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>>	unusedDrawnClasses;
	std::stringstream							outClasses;
	std::stringstream							outGeneralizations;
	std::stringstream							outComments;
	std::set<std::shared_ptr<const UML::Packages::Package>>			drawnNamespaces;
	std::set<std::string>							unusedWrittenGeneralizations;
	std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>>	drawnComments;

	unusedDrawnClasses.insert(classes.begin(), classes.end());

	for (const std::shared_ptr<const UML::StructuredClassifiers::Class> c : classes)
	{
		const std::set<ConfigFlags> &						localFlags(config.getLocalFlags(c));
		std::string								indent;
		std::string								packageClose;
		std::string								attributes;
		std::string								operations;
		std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>>	attrTypes;;
		std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>>	opTypes;;
		bool									isConcrete(false);

		if (isPureVirtual(c))
		{
			LLVM_DEBUG({llvm::dbgs() << c->getName() << " is PURE VIRTUAL.\n"; });
			std::tie(indent, packageClose)	= generateClass(config, localFlags, c, interfaceString, outClasses);
		}
		else if (isAbstract(c))
		{
			LLVM_DEBUG({llvm::dbgs() << c->getName() << " is ABSTRACT.\n"; });
			std::tie(indent, packageClose)	= generateClass(config, localFlags, c, abstractString, outClasses);
		}
		else
		{
			LLVM_DEBUG({llvm::dbgs() << c->getName() << " is CONCRETE.\n"; });
			std::tie(indent, packageClose)	= generateClass(config, localFlags, c, classString, outClasses);
			isConcrete	= true;
		}

		std::tie(attributes, attrTypes)	= createAttributeList(c, config.isWriteComplexTypes(c, localFlags),
		  config.isPublicOnly(c, localFlags), indent + "\t");
		std::tie(operations, opTypes)	= createOperationList(c, indent + "\t", localFlags);

		outClasses <<
		  (config.isNoAttributeBlock(c, localFlags) ? "" : attributes) <<
		  (operations.empty() ? "" : (indent + "--\n")) <<
		  (config.isNoOperationBlock(c, localFlags) ? "" : operations) <<
		  indent << "}\n" <<
		  packageClose;

		for (const std::shared_ptr<const UML::Classification::Generalization> generalization : c->getGeneralization())
		{
			std::shared_ptr<UML::StructuredClassifiers::Class>
			  generalClass(std::dynamic_pointer_cast<UML::StructuredClassifiers::Class>
			    (generalization->getGeneral()));

			if (!generalClass || classes.find(generalClass) == classes.end())
				continue;

			//
			// See the comment about this in generateGeneralizations.
			//
			bool	generalIsConcrete(isPureVirtual(generalClass) || isAbstract(generalClass));
			if (isConcrete && generalIsConcrete)
				addAssociation(config, c, generalClass, unusedDrawnClasses, outClasses, outGeneralizations,
				  realizationString, unusedWrittenGeneralizations,
				  makeAssociationStereotypeString(generalization, config.isGeneralizationVisibility(localFlags)));
			else
				addAssociation(config, c, generalClass,  unusedDrawnClasses, outClasses, outGeneralizations,
				  generalizationString, unusedWrittenGeneralizations,
				  makeAssociationStereotypeString(generalization, config.isGeneralizationVisibility(localFlags)));
		}

		if (config.isDrawComments(c, localFlags) && drawnComments.insert(c).second)
		{
			addClassComments(c->getOwnedComment(), config.isDrawLocationComments(c, localFlags), buildAlias(c),
			  outComments);
			addTypedefComments(c, config.isDrawTypedefComments(c, localFlags), buildAlias(c), outComments);
			addStereotypeComments(c, buildAlias(c), outComments);
		}

		if (config.isDrawPackages(c, localFlags))
			for (std::shared_ptr<const UML::CommonStructure::Element> owner = c->getOwner();
			  owner;
			  owner = owner->getOwner())
			{
				std::shared_ptr<const UML::Packages::Package>
				  package(std::dynamic_pointer_cast<const UML::Packages::Package>(owner));

				if (package && !package->getName().empty() && !drawnNamespaces.contains(package))
				{
					drawnNamespaces.insert(package);

					std::stringstream ownerName;

					ownerName << "\"" << buildAlias(package) << "\"";
					addClassComments(package->getOwnedComment(), config.isDrawLocationComments(package,
					  localFlags), ownerName.str(), outComments);
				}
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
	  closeDiagram();
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
// Generalization  Diagram Methods
//
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
