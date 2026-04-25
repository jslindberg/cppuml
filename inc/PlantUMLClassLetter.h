// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 
// Program:  PlantUML-Generation Plugin
// File:     Class diagram output letter declaration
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
#ifndef PLANTUMLCLASSLETTER_H
#define PLANTUMLCLASSLETTER_H

#include "UMLExporter.h"
#include "UMLLetter.h"

#include <memory>
#include <set>
#include <sstream>
#include <string>
#include <tuple>

class PlantUMLClassNodeWriter;
class PlantUMLCommentWriter;
class PlantUMLRelationshipWriter;
class PlantUMLTextHelpers;
enum class ConfigFlags;
enum class GenVisFlags;

namespace UML
{
	namespace Classification
	{
		class Operation;
		class Property;
	}
	namespace CommonStructure
	{
		class NamedElement;
	}
	namespace StructuredClassifiers
	{
		class Class;
	}
}

class PlantUMLClassLetter : public UMLLetter
{
public:
	PlantUMLClassLetter(const UMLExportContext & context,
	  const LetterSpec & spec,
	  const PlantUMLTextHelpers & textHelpers,
	  const PlantUMLCommentWriter & commentWriter,
	  const PlantUMLRelationshipWriter & relationshipWriter,
	  const PlantUMLClassNodeWriter & classNodeWriter);

	void	writeUML(void) const override;
private:
	void				removeNSClasses(std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>> & types,
					  const std::string & topLevelNS) const;
	void				generateGeneralizations(const std::shared_ptr<const UML::StructuredClassifiers::Class> c,
					  bool isConcrete,
					  GenVisFlags genVisFlag,
					  std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>> & drawnClasses,
					  std::stringstream & outClasses,
					  std::stringstream & outGeneralizations,
					  std::set<std::string> & writtenGeneralizations) const;
	void				generateBindingRealizations
					  (std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>> & types,
					  std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>> & drawnClasses,
					  std::stringstream & outClasses,
					  std::stringstream & outGeneralizations,
					  std::set<std::string> & writtenGeneralizations) const;
	const std::tuple<const std::string, const std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>>>
					createAttributeList(const std::shared_ptr<const UML::StructuredClassifiers::Class> c,
					  bool writeComplexTypes,
					  bool isPublicOnly,
					  const std::string & indent) const;
	const std::tuple<const std::string, std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>>>
					addAttribute(const std::shared_ptr<const UML::Classification::Property> a,
					  bool writeComplexTypes) const;
	const std::tuple<const std::string, const std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>>>
					createOperationList(const std::shared_ptr<const UML::StructuredClassifiers::Class> c,
					  const std::string & indent,
					  const std::set<ConfigFlags> & localFlags) const;
	const std::tuple<const std::string, std::set<std::shared_ptr<const UML::CommonStructure::NamedElement>>>
					addOperation(const std::shared_ptr<const UML::Classification::Operation> o,
					  const std::set<ConfigFlags> & localFlags) const;

	const UMLExportContext &		m_context;
	LetterSpec				m_spec;
	const PlantUMLTextHelpers &		m_textHelpers;
	const PlantUMLCommentWriter &		m_commentWriter;
	const PlantUMLRelationshipWriter &	m_relationshipWriter;
	const PlantUMLClassNodeWriter &		m_classNodeWriter;
};

#endif // PLANTUMLCLASSLETTER_H
