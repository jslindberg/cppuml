///
/// @header UML::CommonStructure::TemplateParameterSubstitution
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
/// @class TemplateParameterSubstitution
///
/// @description
///
/// A TemplateParameterSubstitution relates the actual parameter to a formal TemplateParameter as part of a template binding.
///
/// Rule:  must_be_compatible
/// Description:
///	The actual ParameterableElement must be compatible with the formal TemplateParameter, e.g., the actual ParameterableElement for a Class TemplateParameter must be a Class.
/// Body:
///	actual->forAll(a | a.isCompatibleWith(formal.parameteredElement))
///

#ifndef UML_COMMONSTRUCTURE_TEMPLATEPARAMETERSUBSTITUTION
#define UML_COMMONSTRUCTURE_TEMPLATEPARAMETERSUBSTITUTION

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
		class TemplateParameter;
		class TemplateBinding;
	}
}

namespace UML
{
namespace CommonStructure
{

class TemplateParameterSubstitution :
  public virtual Element
{
protected:
	mutable std::shared_ptr<UML::CommonStructure::ParameterableElement>	_actual;
	///
	/// @var actual
	/// @description
	/// Attribute actual has no special properties.
	///
	/// The ParameterableElement that is the actual parameter for this TemplateParameterSubstitution.
	///

	mutable std::shared_ptr<UML::CommonStructure::TemplateParameter>	_formal;
	///
	/// @var formal
	/// @description
	/// Attribute formal has no special properties.
	///
	/// The formal TemplateParameter that is associated with this TemplateParameterSubstitution.
	///

	mutable std::shared_ptr<UML::CommonStructure::ParameterableElement>	_ownedActual;
	///
	/// @var ownedActual
	/// @description
	/// Attribute ownedActual has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///   Subsets attribute UML::CommonStructure::TemplateParameterSubstitution::actual
	///
	/// The ParameterableElement that is owned by this TemplateParameterSubstitution as its actual parameter.
	///

	mutable std::shared_ptr<UML::CommonStructure::TemplateBinding>	_templateBinding;
	///
	/// @var templateBinding
	/// @description
	/// Attribute templateBinding has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::owner
	///
	/// The TemplateBinding that owns this TemplateParameterSubstitution.
	///

public:
	TemplateParameterSubstitution(void);
	///
	/// @var actual
	/// @description
	/// Attribute actual has no special properties.
	///
	/// The ParameterableElement that is the actual parameter for this TemplateParameterSubstitution.
	///
	virtual std::shared_ptr<UML::CommonStructure::ParameterableElement> 	getActual(void) const;

	virtual void	setActual(std::shared_ptr<UML::CommonStructure::ParameterableElement> newActual);
	virtual void	clearActual(void);

	///
	/// @var formal
	/// @description
	/// Attribute formal has no special properties.
	///
	/// The formal TemplateParameter that is associated with this TemplateParameterSubstitution.
	///
	virtual std::shared_ptr<UML::CommonStructure::TemplateParameter> 	getFormal(void) const;

	virtual void	setFormal(std::shared_ptr<UML::CommonStructure::TemplateParameter> newFormal);
	virtual void	clearFormal(void);

	///
	/// @var ownedActual
	/// @description
	/// Attribute ownedActual has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///   Subsets attribute UML::CommonStructure::TemplateParameterSubstitution::actual
	///
	/// The ParameterableElement that is owned by this TemplateParameterSubstitution as its actual parameter.
	///
	virtual std::shared_ptr<UML::CommonStructure::ParameterableElement> 	getOwnedActual(void) const;

	virtual void	setOwnedActual(std::shared_ptr<UML::CommonStructure::ParameterableElement> newOwnedActual);
	virtual void	clearOwnedActual(void);

	///
	/// @var templateBinding
	/// @description
	/// Attribute templateBinding has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::owner
	///
	/// The TemplateBinding that owns this TemplateParameterSubstitution.
	///
	virtual std::shared_ptr<UML::CommonStructure::TemplateBinding> 	getTemplateBinding(void) const;

	virtual void	setTemplateBinding(std::shared_ptr<UML::CommonStructure::TemplateBinding> newTemplateBinding);
	virtual void	clearTemplateBinding(void);

};

} // CommonStructure
} // UML

#endif // UML_COMMONSTRUCTURE_TEMPLATEPARAMETERSUBSTITUTION
