///
/// @header UML::CommonStructure::TemplateBinding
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
/// @class TemplateBinding
///
/// @description
///
/// A TemplateBinding is a DirectedRelationship between a TemplateableElement and a template. A TemplateBinding specifies the TemplateParameterSubstitutions of actual parameters for the formal parameters of the template.
///
/// Rule:  parameter_substitution_formal
/// Description:
///	Each parameterSubstitution must refer to a formal TemplateParameter of the target TemplateSignature.
/// Body:
///	parameterSubstitution->forAll(b | signature.parameter->includes(b.formal))
///
/// Rule:  one_parameter_substitution
/// Description:
///	A TemplateBiinding contains at most one TemplateParameterSubstitution for each formal TemplateParameter of the target TemplateSignature.
/// Body:
///	signature.parameter->forAll(p | parameterSubstitution->select(b | b.formal = p)->size() <= 1)
///

#ifndef UML_COMMONSTRUCTURE_TEMPLATEBINDING
#define UML_COMMONSTRUCTURE_TEMPLATEBINDING

#include <DirectedRelationship.h>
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
		class TemplateableElement;
		class TemplateParameterSubstitution;
		class TemplateSignature;
	}
}

namespace UML
{
namespace CommonStructure
{

class TemplateBinding :
  public virtual DirectedRelationship
{
protected:
	mutable std::shared_ptr<UML::CommonStructure::TemplateableElement>	_boundElement;
	///
	/// @var boundElement
	/// @description
	/// Attribute boundElement has the following properties:
	///   Subsets attribute UML::CommonStructure::DirectedRelationship::source
	///   Subsets attribute UML::CommonStructure::Element::owner
	///
	/// The TemplateableElement that is bound by this TemplateBinding.
	///

	mutable std::vector<std::shared_ptr<UML::CommonStructure::TemplateParameterSubstitution>>	_parameterSubstitution;
	///
	/// @var parameterSubstitution
	/// @description
	/// Attribute parameterSubstitution has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// The TemplateParameterSubstitutions owned by this TemplateBinding.
	///

	mutable std::shared_ptr<UML::CommonStructure::TemplateSignature>	_signature;
	///
	/// @var signature
	/// @description
	/// Attribute signature has the following properties:
	///   Subsets attribute UML::CommonStructure::DirectedRelationship::target
	///
	/// The TemplateSignature for the template that is the target of this TemplateBinding.
	///

public:
	TemplateBinding(void);
	///
	/// @var boundElement
	/// @description
	/// Attribute boundElement has the following properties:
	///   Subsets attribute UML::CommonStructure::DirectedRelationship::source
	///   Subsets attribute UML::CommonStructure::Element::owner
	///
	/// The TemplateableElement that is bound by this TemplateBinding.
	///
	virtual std::shared_ptr<UML::CommonStructure::TemplateableElement> 	getBoundElement(void) const;

	virtual void	setBoundElement(std::shared_ptr<UML::CommonStructure::TemplateableElement> newBoundElement);
	virtual void	clearBoundElement(void);

	///
	/// @var parameterSubstitution
	/// @description
	/// Attribute parameterSubstitution has the following properties:
	///   Subsets attribute UML::CommonStructure::Element::ownedElement
	///
	/// The TemplateParameterSubstitutions owned by this TemplateBinding.
	///
	virtual const std::vector<std::shared_ptr<UML::CommonStructure::TemplateParameterSubstitution>> & 	getParameterSubstitution(void) const;

	virtual void	addParameterSubstitution(std::shared_ptr<UML::CommonStructure::TemplateParameterSubstitution> newParameterSubstitution);
	virtual void	removeParameterSubstitution(std::shared_ptr<UML::CommonStructure::TemplateParameterSubstitution> oldParameterSubstitution);
	virtual void	clearParameterSubstitution(void);

	///
	/// @var signature
	/// @description
	/// Attribute signature has the following properties:
	///   Subsets attribute UML::CommonStructure::DirectedRelationship::target
	///
	/// The TemplateSignature for the template that is the target of this TemplateBinding.
	///
	virtual std::shared_ptr<UML::CommonStructure::TemplateSignature> 	getSignature(void) const;

	virtual void	setSignature(std::shared_ptr<UML::CommonStructure::TemplateSignature> newSignature);
	virtual void	clearSignature(void);

};

} // CommonStructure
} // UML

#endif // UML_COMMONSTRUCTURE_TEMPLATEBINDING
