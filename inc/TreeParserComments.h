// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 
// Program:  PlantUML-Generation Plugin
// File:     Comment parsing functions
// Date:     20 August 2025
// Author:   J. S. Lindberg
// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 
#ifndef TREEPARSERCOMMENTS_H
#define TREEPARSERCOMMENTS_H

#include <TreeParserTypes.h>

#include <clang/AST/Attr.h>
#include <llvm/ADT/ArrayRef.h>

#include <string>
#include <memory>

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
	class FullSourceLoc;
	class TypedefNameDecl;
}

class TreeParserVisitor;

//
// Comment Parsing
//
bool	appendLocationCommentOnce(std::shared_ptr<UML::CommonStructure::Element> element,
	  const clang::FullSourceLoc & fullLocation, const std::string & label);

std::shared_ptr<UML::CommonStructure::Comment> getLocationComment(const std::shared_ptr<const UML::CommonStructure::Element> element);

void	mergeTypedefComment(std::shared_ptr<ClassTuple> tdClass,
	  clang::TypedefNameDecl * declaration,
	  const TreeParserVisitor * treeParser);

void	recordComment(const std::string & filename,
	  unsigned startLineNumber,
	  unsigned startColumnNumber,
	  unsigned endLineNumber,
	  unsigned endColumnNumber,
	  const std::string & comment);

void	addHeaderComment(std::shared_ptr<UML::CommonStructure::Element> element, const clang::FullSourceLoc & fullLocation);

void	addLabelComment(std::shared_ptr<UML::CommonStructure::Element> element, const char * name);

void	addGotoComment(std::shared_ptr<UML::CommonStructure::Element> element, const char * name);

void	addAttributeComment(std::shared_ptr<UML::CommonStructure::Element> element, llvm::ArrayRef<const clang::Attr *> attributes);

#endif // TREEPARSERCOMMENTS_H
