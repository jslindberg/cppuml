///
/// @header UML::CommonStructure::TemplateSignature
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
/// @class TemplateSignature
///
/// @description
///
/// A Template Signature bundles the set of formal TemplateParameters for a template.
///
/// Rule:  own_elements
/// Description:
///	Parameters must own the ParameterableElements they parameter or those ParameterableElements must be owned by the TemplateableElement being templated.
/// Body:
///	template.ownedElement->includesAll(parameter.parameteredElement->asSet() - parameter.ownedParameteredElement->asSet())
///
/// Rule:  unique_parameters
/// Description:
///	The names of the parameters of a TemplateSignature are unique.
/// Body:
///	parameter->forAll( p1, p2 | (p1 <> p2 and p1.parameteredElement.oclIsKindOf(NamedElement) and p2.parameteredElement.oclIsKindOf(NamedElement) ) implies
///	   p1.parameteredElement.oclAsType(NamedElement).name <> p2.parameteredElement.oclAsType(NamedElement).name)
///

#ifndef UML_COMMONSTRUCTURE_TEMPLATESIGNATURE
#define UML_COMMONSTRUCTURE_TEMPLATESIGNATURE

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
		class TemplateableElement;
	}
}

namespace UML
{
namespace CommonStructure
{

class TemplateSignature :
  public virtual Element
{
protected:
	mutable std::vector<std::shared_ptr<UML::CommonStructure::TemplateParameter>>	_ownedParameter;
	///
	/// @var ownedParameter
	/// @description
	/// Attribute ownedParameter has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///   Subsets attribute UML::CommonStructure::TemplateSignature::parameter
	///   Ordered
	///
	/// The formal parameters that are owned by this TemplateSignature.
	///

	mutable std::vector<std::shared_ptr<UML::CommonStructure::TemplateParameter>>	_parameter;
	///
	/// @var parameter
	/// @description
	/// Attribute parameter has the following properties:
	///   Ordered
	///
	/// The ordered set of all formal TemplateParameters for this TemplateSignature.
	///

	mutable std::shared_ptr<UML::CommonStructure::TemplateableElement>	_templateKW;
	///
	/// @var template
	/// @description
	/// Attribute template has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::owner
	///
	/// The TemplateableElement that owns this TemplateSignature.
	///

public:
	TemplateSignature(void);
	///
	/// @var ownedParameter
	/// @description
	/// Attribute ownedParameter has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///   Subsets attribute UML::CommonStructure::TemplateSignature::parameter
	///   Ordered
	///
	/// The formal parameters that are owned by this TemplateSignature.
	///
	virtual const std::vector<std::shared_ptr<UML::CommonStructure::TemplateParameter>> & 	getOwnedParameter(void) const;

	virtual void	addOwnedParameter(std::shared_ptr<UML::CommonStructure::TemplateParameter> newOwnedParameter);
	virtual void	removeOwnedParameter(std::shared_ptr<UML::CommonStructure::TemplateParameter> oldOwnedParameter);
	virtual void	clearOwnedParameter(void);

	///
	/// @var parameter
	/// @description
	/// Attribute parameter has the following properties:
	///   Ordered
	///
	/// The ordered set of all formal TemplateParameters for this TemplateSignature.
	///
	virtual const std::vector<std::shared_ptr<UML::CommonStructure::TemplateParameter>> & 	getParameter(void) const;

	virtual void	addParameter(std::shared_ptr<UML::CommonStructure::TemplateParameter> newParameter);
	virtual void	removeParameter(std::shared_ptr<UML::CommonStructure::TemplateParameter> oldParameter);
	virtual void	clearParameter(void);

	///
	/// @var template
	/// @description
	/// Attribute template has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::owner
	///
	/// The TemplateableElement that owns this TemplateSignature.
	///
	virtual std::shared_ptr<UML::CommonStructure::TemplateableElement> 	getTemplateKW(void) const;

	virtual void	setTemplateKW(std::shared_ptr<UML::CommonStructure::TemplateableElement> newTemplateKW);
	virtual void	clearTemplateKW(void);

};

} // CommonStructure
} // UML

#endif // UML_COMMONSTRUCTURE_TEMPLATESIGNATURE
