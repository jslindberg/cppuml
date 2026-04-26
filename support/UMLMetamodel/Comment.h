///
/// @header UML::CommonStructure::Comment
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class Comment
///
/// @description
///
/// A Comment is a textual annotation that can be attached to a set of Elements.
///

#ifndef UML_COMMONSTRUCTURE_COMMENT
#define UML_COMMONSTRUCTURE_COMMENT

#include <Element.h>
#include <CommonStructureEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace CommonStructure
	{
		class Element;
	}
}

namespace UML
{
namespace CommonStructure
{

class Comment :
  public virtual Element
{
protected:
	mutable std::vector<std::shared_ptr<UML::CommonStructure::Element>>	_annotatedElement;
	///
	/// @var annotatedElement
	/// @description
	/// Attribute annotatedElement has no special properties.
	///
	/// References the Element(s) being commented.
	///

	std::string	_body;
	///
	/// @var body
	/// @description
	/// Attribute body has no special properties.
	///
	/// Specifies a string that is the comment.
	///

public:
	Comment(void);
	///
	/// @var annotatedElement
	/// @description
	/// Attribute annotatedElement has no special properties.
	///
	/// References the Element(s) being commented.
	///
	virtual const std::vector<std::shared_ptr<UML::CommonStructure::Element>> & 	getAnnotatedElement(void) const;

	virtual void	addAnnotatedElement(std::shared_ptr<UML::CommonStructure::Element> newAnnotatedElement);
	virtual void	removeAnnotatedElement(std::shared_ptr<UML::CommonStructure::Element> oldAnnotatedElement);
	virtual void	clearAnnotatedElement(void);

	///
	/// @var body
	/// @description
	/// Attribute body has no special properties.
	///
	/// Specifies a string that is the comment.
	///
	virtual const std::string & 	getBody(void) const;

	virtual void	setBody(const std::string & newBody);
	virtual void	clearBody(void);

};

} // CommonStructure
} // UML

#endif // UML_COMMONSTRUCTURE_COMMENT