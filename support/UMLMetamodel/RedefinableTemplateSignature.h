///
/// @header UML::Classification::RedefinableTemplateSignature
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
/// @class RedefinableTemplateSignature
///
/// @description
///
/// A RedefinableTemplateSignature supports the addition of formal template parameters in a specialization of a template classifier.
///
/// Rule:  redefines_parents
/// Description:
///	If any of the parent Classifiers are a template, then the extendedSignature must include the signature of that Classifier.
/// Body:
///	classifier.allParents()->forAll(c | c.ownedTemplateSignature->notEmpty() implies self->closure(extendedSignature)->includes(c.ownedTemplateSignature))
///

#ifndef UML_CLASSIFICATION_REDEFINABLETEMPLATESIGNATURE
#define UML_CLASSIFICATION_REDEFINABLETEMPLATESIGNATURE

#include <RedefinableElement.h>
#include <TemplateSignature.h>
#include <ClassificationEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace Classification
	{
		class Classifier;
		class RedefinableTemplateSignature;
		class RedefinableElement;
	}
	namespace CommonStructure
	{
		class TemplateParameter;
	}
}

namespace UML
{
namespace Classification
{

class RedefinableTemplateSignature :
  public virtual RedefinableElement,
  public virtual UML::CommonStructure::TemplateSignature
{
protected:
	mutable std::shared_ptr<UML::Classification::Classifier>	_classifier;
	///
	/// @var classifier
	/// @description
	/// Attribute classifier has the following properties:
	///   Subsets attribute UML::Classification::RedefinableElement::redefinitionContext
	///   Redefines attribute UML::CommonStructure::TemplateSignature::_template
	///
	/// The Classifier that owns this RedefinableTemplateSignature.
	///

	mutable std::vector<std::shared_ptr<UML::Classification::RedefinableTemplateSignature>>	_extendedSignature;
	///
	/// @var extendedSignature
	/// @description
	/// Attribute extendedSignature has the following properties:
	///   Subsets attribute UML::Classification::RedefinableElement::redefinedElement
	///
	/// The signatures extended by this RedefinableTemplateSignature.
	///

	mutable std::vector<std::shared_ptr<UML::CommonStructure::TemplateParameter>>	_inheritedParameter;
	///
	/// @var inheritedParameter
	/// @description
	/// Attribute inheritedParameter has the following properties:
	///   Subsets attribute UML::CommonStructure::TemplateSignature::parameter
	///   Derived
	///   Read Only
	///
	/// The formal template parameters of the extended signatures.
	///

public:
	RedefinableTemplateSignature(void);
	///
	/// @var classifier
	/// @description
	/// Attribute classifier has the following properties:
	///   Subsets attribute UML::Classification::RedefinableElement::redefinitionContext
	///   Redefines attribute UML::CommonStructure::TemplateSignature::_template
	///
	/// The Classifier that owns this RedefinableTemplateSignature.
	///
	virtual std::shared_ptr<UML::Classification::Classifier> 	getClassifier(void) const;

	virtual void	setClassifier(std::shared_ptr<UML::Classification::Classifier> newClassifier);
	virtual void	clearClassifier(void);

	///
	/// @var extendedSignature
	/// @description
	/// Attribute extendedSignature has the following properties:
	///   Subsets attribute UML::Classification::RedefinableElement::redefinedElement
	///
	/// The signatures extended by this RedefinableTemplateSignature.
	///
	virtual const std::vector<std::shared_ptr<UML::Classification::RedefinableTemplateSignature>> & 	getExtendedSignature(void) const;

	virtual void	addExtendedSignature(std::shared_ptr<UML::Classification::RedefinableTemplateSignature> newExtendedSignature);
	virtual void	removeExtendedSignature(std::shared_ptr<UML::Classification::RedefinableTemplateSignature> oldExtendedSignature);
	virtual void	clearExtendedSignature(void);

	///
	/// @var inheritedParameter
	/// @description
	/// Attribute inheritedParameter has the following properties:
	///   Subsets attribute UML::CommonStructure::TemplateSignature::parameter
	///   Derived
	///   Read Only
	///
	/// The formal template parameters of the extended signatures.
	///
	virtual const std::vector<std::shared_ptr<UML::CommonStructure::TemplateParameter>> & 	getInheritedParameter(void) const;

protected:
	virtual void	addInheritedParameter(std::shared_ptr<UML::CommonStructure::TemplateParameter> newInheritedParameter);
	virtual void	removeInheritedParameter(std::shared_ptr<UML::CommonStructure::TemplateParameter> oldInheritedParameter);
	virtual void	clearInheritedParameter(void);
public:

	///
	/// @method inheritedParameter
	/// @return std::vector<std::shared_ptr<UML::CommonStructure::TemplateParameter>>
	/// @description
	///
	/// Derivation for RedefinableTemplateSignature::/inheritedParameter
	///
	virtual std::vector<std::shared_ptr<UML::CommonStructure::TemplateParameter>>	inheritedParameter(void);

	///
	/// @method isConsistentWith
	/// @return bool
	/// @param redefiningElement : const std::shared_ptr<UML::Classification::RedefinableElement> &
	/// @description
	///
	/// The query isConsistentWith() specifies, for any two RedefinableTemplateSignatures in a context in which redefinition is possible, whether redefinition would be logically consistent. A redefining template signature is always consistent with a redefined template signature, as redefinition only adds new formal parameters.
	///
	virtual bool	isConsistentWith(const std::shared_ptr<UML::Classification::RedefinableElement> & redefiningElement);
};

} // Classification
} // UML

#endif // UML_CLASSIFICATION_REDEFINABLETEMPLATESIGNATURE
