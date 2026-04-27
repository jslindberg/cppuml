///
/// @header UML::CommonStructure::ParameterableElement
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// cppuml is free software: you can redistribute it and/or modify it under the
/// terms of the GNU Lesser General Public License as published by the Free
/// Software Foundation, either version 3 of the License, or (at your option)
/// any later version.
///
/// cppuml is distributed in the hope that it will be useful, but WITHOUT ANY
/// WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR
/// A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more
/// details.
///
/// You should have received a copy of the GNU Lesser General Public License
/// along with cppuml. If not, see <https://www.gnu.org/licenses/>.
///
/// @class ParameterableElement
///
/// @description
///
/// A ParameterableElement is an Element that can be exposed as a formal TemplateParameter for a template, or specified as an actual parameter in a binding of a template.
///

#ifndef UML_COMMONSTRUCTURE_PARAMETERABLEELEMENT
#define UML_COMMONSTRUCTURE_PARAMETERABLEELEMENT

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
		class TemplateParameter;
		class ParameterableElement;
	}
}

namespace UML
{
namespace CommonStructure
{

class ParameterableElement :
  public virtual Element
{
protected:
	mutable std::shared_ptr<UML::CommonStructure::TemplateParameter>	_owningTemplateParameter;
	///
	/// @var owningTemplateParameter
	/// @description
	/// Attribute owningTemplateParameter has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::owner
	///   Subsets attribute UML::CommonStructure::ParameterableElement::templateParameter
	///
	/// The formal TemplateParameter that owns this ParameterableElement.
	///

	mutable std::shared_ptr<UML::CommonStructure::TemplateParameter>	_templateParameter;
	///
	/// @var templateParameter
	/// @description
	/// Attribute templateParameter has no special properties.
	///
	/// The TemplateParameter that exposes this ParameterableElement as a formal parameter.
	///

public:
	ParameterableElement(void);
	///
	/// @var owningTemplateParameter
	/// @description
	/// Attribute owningTemplateParameter has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::owner
	///   Subsets attribute UML::CommonStructure::ParameterableElement::templateParameter
	///
	/// The formal TemplateParameter that owns this ParameterableElement.
	///
	virtual std::shared_ptr<UML::CommonStructure::TemplateParameter> 	getOwningTemplateParameter(void) const;

	virtual void	setOwningTemplateParameter(std::shared_ptr<UML::CommonStructure::TemplateParameter> newOwningTemplateParameter);
	virtual void	clearOwningTemplateParameter(void);

	///
	/// @var templateParameter
	/// @description
	/// Attribute templateParameter has no special properties.
	///
	/// The TemplateParameter that exposes this ParameterableElement as a formal parameter.
	///
	virtual std::shared_ptr<UML::CommonStructure::TemplateParameter> 	getTemplateParameter(void) const;

	virtual void	setTemplateParameter(std::shared_ptr<UML::CommonStructure::TemplateParameter> newTemplateParameter);
	virtual void	clearTemplateParameter(void);


	///
	/// @method isCompatibleWith
	/// @return bool
	/// @param p : const std::shared_ptr<UML::CommonStructure::ParameterableElement> &
	/// @description
	///
	/// The query isCompatibleWith() determines if this ParameterableElement is compatible with the specified ParameterableElement. By default, this ParameterableElement is compatible with another ParameterableElement p if the kind of this ParameterableElement is the same as or a subtype of the kind of p. Subclasses of ParameterableElement should override this operation to specify different compatibility constraints.
	///
	virtual bool	isCompatibleWith(const std::shared_ptr<UML::CommonStructure::ParameterableElement> & p);

	///
	/// @method isTemplateParameter
	/// @return bool
	/// @description
	///
	/// The query isTemplateParameter() determines if this ParameterableElement is exposed as a formal TemplateParameter.
	///
	virtual bool	isTemplateParameter(void);
};

} // CommonStructure
} // UML

#endif // UML_COMMONSTRUCTURE_PARAMETERABLEELEMENT
