///
/// @header UML::CommonStructure::TemplateParameter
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
/// @class TemplateParameter
///
/// @description
///
/// A TemplateParameter exposes a ParameterableElement as a formal parameter of a template.
///
/// Rule:  must_be_compatible
/// Description:
///	The default must be compatible with the formal TemplateParameter.
/// Body:
///	default <> null implies default.isCompatibleWith(parameteredElement)
///

#ifndef UML_COMMONSTRUCTURE_TEMPLATEPARAMETER
#define UML_COMMONSTRUCTURE_TEMPLATEPARAMETER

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
		class ParameterableElement;
		class TemplateSignature;
	}
}

namespace UML
{
namespace CommonStructure
{

class TemplateParameter :
  public virtual Element
{
protected:
	mutable std::shared_ptr<UML::CommonStructure::ParameterableElement>	_defaultKW;
	///
	/// @var default
	/// @description
	/// Attribute default has no special properties.
	///
	/// The ParameterableElement that is the default for this formal TemplateParameter.
	///

	mutable std::shared_ptr<UML::CommonStructure::ParameterableElement>	_ownedDefault;
	///
	/// @var ownedDefault
	/// @description
	/// Attribute ownedDefault has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///   Subsets attribute UML::CommonStructure::TemplateParameter::default
	///
	/// The ParameterableElement that is owned by this TemplateParameter for the purpose of providing a default.
	///

	mutable std::shared_ptr<UML::CommonStructure::ParameterableElement>	_ownedParameteredElement;
	///
	/// @var ownedParameteredElement
	/// @description
	/// Attribute ownedParameteredElement has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///   Subsets attribute UML::CommonStructure::TemplateParameter::parameteredElement
	///
	/// The ParameterableElement that is owned by this TemplateParameter for the purpose of exposing it as the parameteredElement.
	///

	mutable std::shared_ptr<UML::CommonStructure::ParameterableElement>	_parameteredElement;
	///
	/// @var parameteredElement
	/// @description
	/// Attribute parameteredElement has no special properties.
	///
	/// The ParameterableElement exposed by this TemplateParameter.
	///

	mutable std::shared_ptr<UML::CommonStructure::TemplateSignature>	_signature;
	///
	/// @var signature
	/// @description
	/// Attribute signature has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::owner
	///   Subsets association A_parameter_templateSignature
	///
	/// The TemplateSignature that owns this TemplateParameter.
	///

public:
	TemplateParameter(void);
	///
	/// @var default
	/// @description
	/// Attribute default has no special properties.
	///
	/// The ParameterableElement that is the default for this formal TemplateParameter.
	///
	virtual std::shared_ptr<UML::CommonStructure::ParameterableElement> 	getDefaultKW(void) const;

	virtual void	setDefaultKW(std::shared_ptr<UML::CommonStructure::ParameterableElement> newDefaultKW);
	virtual void	clearDefaultKW(void);

	///
	/// @var ownedDefault
	/// @description
	/// Attribute ownedDefault has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///   Subsets attribute UML::CommonStructure::TemplateParameter::default
	///
	/// The ParameterableElement that is owned by this TemplateParameter for the purpose of providing a default.
	///
	virtual std::shared_ptr<UML::CommonStructure::ParameterableElement> 	getOwnedDefault(void) const;

	virtual void	setOwnedDefault(std::shared_ptr<UML::CommonStructure::ParameterableElement> newOwnedDefault);
	virtual void	clearOwnedDefault(void);

	///
	/// @var ownedParameteredElement
	/// @description
	/// Attribute ownedParameteredElement has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///   Subsets attribute UML::CommonStructure::TemplateParameter::parameteredElement
	///
	/// The ParameterableElement that is owned by this TemplateParameter for the purpose of exposing it as the parameteredElement.
	///
	virtual std::shared_ptr<UML::CommonStructure::ParameterableElement> 	getOwnedParameteredElement(void) const;

	virtual void	setOwnedParameteredElement(std::shared_ptr<UML::CommonStructure::ParameterableElement> newOwnedParameteredElement);
	virtual void	clearOwnedParameteredElement(void);

	///
	/// @var parameteredElement
	/// @description
	/// Attribute parameteredElement has no special properties.
	///
	/// The ParameterableElement exposed by this TemplateParameter.
	///
	virtual std::shared_ptr<UML::CommonStructure::ParameterableElement> 	getParameteredElement(void) const;

	virtual void	setParameteredElement(std::shared_ptr<UML::CommonStructure::ParameterableElement> newParameteredElement);
	virtual void	clearParameteredElement(void);

	///
	/// @var signature
	/// @description
	/// Attribute signature has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::owner
	///   Subsets association A_parameter_templateSignature
	///
	/// The TemplateSignature that owns this TemplateParameter.
	///
	virtual std::shared_ptr<UML::CommonStructure::TemplateSignature> 	getSignature(void) const;

	virtual void	setSignature(std::shared_ptr<UML::CommonStructure::TemplateSignature> newSignature);
	virtual void	clearSignature(void);

};

} // CommonStructure
} // UML

#endif // UML_COMMONSTRUCTURE_TEMPLATEPARAMETER
