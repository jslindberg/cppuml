///
/// @header UML::CommonStructure::TemplateableElement
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class TemplateableElement
///
/// @description
///
/// A TemplateableElement is an Element that can optionally be defined as a template and bound to other templates.
///

#ifndef UML_COMMONSTRUCTURE_TEMPLATEABLEELEMENT
#define UML_COMMONSTRUCTURE_TEMPLATEABLEELEMENT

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
		class TemplateSignature;
		class TemplateBinding;
		class ParameterableElement;
	}
}

namespace UML
{
namespace CommonStructure
{

class TemplateableElement :
  public virtual Element
{
protected:
	mutable std::shared_ptr<UML::CommonStructure::TemplateSignature>	_ownedTemplateSignature;
	///
	/// @var ownedTemplateSignature
	/// @description
	/// Attribute ownedTemplateSignature has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// The optional TemplateSignature specifying the formal TemplateParameters for this TemplateableElement. If a TemplateableElement has a TemplateSignature, then it is a template.
	///

	mutable std::vector<std::shared_ptr<UML::CommonStructure::TemplateBinding>>	_templateBinding;
	///
	/// @var templateBinding
	/// @description
	/// Attribute templateBinding has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///   Subsets association A_source_directedRelationship
	///
	/// The optional TemplateBindings from this TemplateableElement to one or more templates.
	///

public:
	TemplateableElement(void);
	///
	/// @var ownedTemplateSignature
	/// @description
	/// Attribute ownedTemplateSignature has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// The optional TemplateSignature specifying the formal TemplateParameters for this TemplateableElement. If a TemplateableElement has a TemplateSignature, then it is a template.
	///
	virtual std::shared_ptr<UML::CommonStructure::TemplateSignature> 	getOwnedTemplateSignature(void) const;

	virtual void	setOwnedTemplateSignature(std::shared_ptr<UML::CommonStructure::TemplateSignature> newOwnedTemplateSignature);
	virtual void	clearOwnedTemplateSignature(void);

	///
	/// @var templateBinding
	/// @description
	/// Attribute templateBinding has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///   Subsets association A_source_directedRelationship
	///
	/// The optional TemplateBindings from this TemplateableElement to one or more templates.
	///
	virtual const std::vector<std::shared_ptr<UML::CommonStructure::TemplateBinding>> & 	getTemplateBinding(void) const;

	virtual void	addTemplateBinding(std::shared_ptr<UML::CommonStructure::TemplateBinding> newTemplateBinding);
	virtual void	removeTemplateBinding(std::shared_ptr<UML::CommonStructure::TemplateBinding> oldTemplateBinding);
	virtual void	clearTemplateBinding(void);


	///
	/// @method isTemplate
	/// @return bool
	/// @description
	///
	/// The query isTemplate() returns whether this TemplateableElement is actually a template.
	///
	virtual bool	isTemplate(void);

	///
	/// @method parameterableElements
	/// @return std::vector<std::shared_ptr<UML::CommonStructure::ParameterableElement>>
	/// @description
	///
	/// The query parameterableElements() returns the set of ParameterableElements that may be used as the parameteredElements for a TemplateParameter of this TemplateableElement. By default, this set includes all the ownedElements. Subclasses may override this operation if they choose to restrict the set of ParameterableElements.
	///
	virtual std::vector<std::shared_ptr<UML::CommonStructure::ParameterableElement>>	parameterableElements(void);
};

} // CommonStructure
} // UML

#endif // UML_COMMONSTRUCTURE_TEMPLATEABLEELEMENT