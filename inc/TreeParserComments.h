// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 
// Program:  PlantUML-Generation Plugin
// File:     Comment parsing functions
// Date:     20 August 2025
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
#ifndef TREEPARSERCOMMENTS_H
#define TREEPARSERCOMMENTS_H

#include <TreeParserTypes.h>

#include <memory>
#include <string>

namespace llvm
{
	template <typename T>
	class ArrayRef;
}

namespace UML
{
	namespace Classification
	{
		class Classifier;
	}

	namespace CommonStructure
	{
		class Element;
		class Comment;
	}
}

namespace clang
{
	class Attr;
	class FullSourceLoc;
	class TypedefNameDecl;
}

class TreeParserVisitor;
class UMLConfig;

//
// Comment Parsing
//

//
// Create a UML Comment structure containing a description of the fullLocation of an Element and attach it
// to the Element.  This function may be called more than once for the same location for various different
// circumstances that may cause the class to be encountered in the AST.  It therefore checks each location
// to prevent it appearing in the comment multiple times.
//
namespace TreeParserComments
{
	std::string	locationCommentText(const UMLConfig & config, const clang::FullSourceLoc & fullLocation);

	bool	appendLocationCommentOnce(const UMLConfig & config, std::shared_ptr<UML::CommonStructure::Element> element,
		  const clang::FullSourceLoc & fullLocation, const std::string & label);

	//
	// Search the element for any previously created location comment.
	//
	std::shared_ptr<UML::CommonStructure::Comment>
	  getLocationComment(const std::shared_ptr<const UML::CommonStructure::Element> element);

	//
	// Find the source code location of the typedef in the declaration and either create a Comment or append to the
	// existing Comment attached to typedefRecord.
	//
	void	mergeTypedefComment(std::shared_ptr<ClassRecord> typedefRecord,
		  clang::TypedefNameDecl * declaration,
		  const TreeParserVisitor * treeParser);

	//
	// Add the comment to the set of block comments found in the AST.  The comments will be attached to the
	// appropriate Element later in addHeaderComment.  If the elision flag is set then the parts of
	// the comment containing directives to this program will be removed.
	//
	void	recordComment(UMLConfig & config, const std::string & filename,
		  unsigned startLineNumber,
		  unsigned startColumnNumber,
		  unsigned endLineNumber,
		  unsigned endColumnNumber,
		  const std::string & comment);

	//
	// Use the fullLocation of element to find comments related to the element.  Create a single Comment to
	// hold all such comments and attach it to the element.
	//
	void	addHeaderComment(UMLConfig & config, std::shared_ptr<UML::CommonStructure::Element> element,
		  const clang::FullSourceLoc & fullLocation);

	//
	// Attach a Comment to the element containing the name label.
	//
	void	addLabelComment(std::shared_ptr<UML::CommonStructure::Element> element, const char * name);

	//
	// Attach a Comment to the element containing the goto name label.
	//
	void	addGotoComment(std::shared_ptr<UML::CommonStructure::Element> element, const char * name);

	//
	// Attach a Comment to the element containing descriptive attributes of the element.  These are attributes
	// of the element's type in the AST, i.e., qualities of the type, not attributes or fields of a class.
	//
	void	addAttributeComment(std::shared_ptr<UML::CommonStructure::Element> element,
		  llvm::ArrayRef<const clang::Attr *> attributes);
}

#endif // TREEPARSERCOMMENTS_H
