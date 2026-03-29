// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 
// Program:  PlantUML-Generation Plugin
// File:     Functions for identifying types
// Date:     25 August 2025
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
#ifndef TREEPARSERTYPE_H
#define TREEPARSERTYPE_H

#include <TreeParserTypes.h>

#include <clang/AST/DeclBase.h>
#include <clang/AST/Expr.h>
#include <clang/AST/TemplateBase.h>
#include <clang/AST/TemplateName.h>
#include <llvm/ADT/ArrayRef.h>

#include <memory>
#include <string>
#include <utility>

namespace UML
{
	namespace CommonStructure
	{
		class TemplateableElement;
		class TemplateParameter;
		class TemplateSignature;
		class Type;
	}
}

namespace clang
{
	class ArrayType;
	class BuiltinType;
	class QualType;
	class TemplateName;
	class TemplateSpecializationType;
	class TypedefNameDecl;
}

class TemplateBindingImpl;
class TemplateParameterSubstitutionImpl;
class TreeParserVisitor;

//
// Type Parsing
//

//
// Completely parse the definition of qType, recursively through all of the typedefs, subtypes, template instantiations,
// etc.  The function returns a UML Type, which may be a class previously instantiated by the CXXRecordDecl visitor
// function, or a more basic type, or a unique class for a template instantiation.  This implementation does not
// attempt to remember whether a particular template instantiation has previously been created, but just creates
// a new one each time it is needed.
//
std::tuple<std::shared_ptr<UML::CommonStructure::Type>, std::string, std::string>
								buildType(const clang::QualType & qType,
								  std::shared_ptr<UML::CommonStructure::Type> containerType,
								  TreeParserVisitor * treeParser);

//
// Create a Type for the given typeName.  This may be a basic type, enum, or other non-class type.  These types
// are created new each time one is needed.
//
std::shared_ptr<UML::CommonStructure::Type>			makeSimpleType(const std::string & typeName);

//
// Find the previously defined class during parsing given the Type.
// These functions do only the abbreviated parsing of QualType and Type necessary to find the types that can be class bases.
//
std::tuple<std::shared_ptr<ClassImpl>, std::string>		getClassFromType(const clang::QualType & type,
								  TreeParserVisitor * treeParser);

//
// Find the base template described by templateName from one of the many different ways that a template may
// be referred to by the AST.
//
std::tuple<std::shared_ptr<UML::CommonStructure::Type>, std::string>
								getTemplateFromName(const clang::TemplateName & templateName,
								  TreeParserVisitor * treeParser);

//
// Attach the template arguments in args to the appropriate template parameters in the binding.
//
void				unpackTemplateArguments(std::shared_ptr<UML::CommonStructure::TemplateableElement> baseTemplate,
				  std::shared_ptr<TemplateBindingImpl> binding,
				  const clang::ArrayRef<clang::TemplateArgument> & args,
				  TreeParserVisitor * treeParser);

#endif // TREEPARSERTYPE_H
