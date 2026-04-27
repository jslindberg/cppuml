///
/// @header UML::Classification::ClassifierTemplateParameter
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
/// @class ClassifierTemplateParameter
///
/// @description
///
/// A ClassifierTemplateParameter exposes a Classifier as a formal template parameter.
///
/// Rule:  has_constraining_classifier
/// Description:
///	If allowSubstitutable is true, then there must be a constrainingClassifier.
/// Body:
///	allowSubstitutable implies constrainingClassifier->notEmpty()
///
/// Rule:  parametered_element_no_features
/// Description:
///	The parameteredElement has no direct features, and if constrainedElement is empty it has no generalizations.
/// Body:
///	parameteredElement.feature->isEmpty() and (constrainingClassifier->isEmpty() implies  parameteredElement.allParents()->isEmpty())
///
/// Rule:  matching_abstract
/// Description:
///	If the parameteredElement is not abstract, then the Classifier used as an argument shall not be abstract.
/// Body:
///	(not parameteredElement.isAbstract) implies templateParameterSubstitution.actual->forAll(a | not a.oclAsType(Classifier).isAbstract)
///
/// Rule:  actual_is_classifier
/// Description:
///	The argument to a ClassifierTemplateParameter is a Classifier.
/// Body:
///	 templateParameterSubstitution.actual->forAll(a | a.oclIsKindOf(Classifier))
///
/// Rule:  constraining_classifiers_constrain_args
/// Description:
///	If there are any constrainingClassifiers, then every argument must be the same as or a specialization of them, or if allowSubstitutable is true, then it can also be substitutable.
/// Body:
///	templateParameterSubstitution.actual->forAll( a |
///	  let arg : Classifier = a.oclAsType(Classifier) in
///	    constrainingClassifier->forAll(
///	      cc |  
///	         arg = cc or arg.conformsTo(cc) or (allowSubstitutable and arg.isSubstitutableFor(cc))
///	      )
///	)
///
/// Rule:  constraining_classifiers_constrain_parametered_element
/// Description:
///	If there are any constrainingClassifiers, then the parameteredElement must be the same as or a specialization of them, or if allowSubstitutable is true, then it can also be substitutable.
/// Body:
///	constrainingClassifier->forAll(
///	     cc |  parameteredElement = cc or parameteredElement.conformsTo(cc) or (allowSubstitutable and parameteredElement.isSubstitutableFor(cc))
///	)
///

#ifndef UML_CLASSIFICATION_CLASSIFIERTEMPLATEPARAMETER
#define UML_CLASSIFICATION_CLASSIFIERTEMPLATEPARAMETER

#include <TemplateParameter.h>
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
	}
}

namespace UML
{
namespace Classification
{

class ClassifierTemplateParameter :
  public virtual UML::CommonStructure::TemplateParameter
{
protected:
	bool	_allowSubstitutable;
	///
	/// @var allowSubstitutable
	/// @description
	/// Attribute allowSubstitutable has no special properties.
	///
	/// Constrains the required relationship between an actual parameter and the parameteredElement for this formal parameter.
	///

	mutable std::vector<std::shared_ptr<UML::Classification::Classifier>>	_constrainingClassifier;
	///
	/// @var constrainingClassifier
	/// @description
	/// Attribute constrainingClassifier has no special properties.
	///
	/// The classifiers that constrain the argument that can be used for the parameter. If the allowSubstitutable attribute is true, then any Classifier that is compatible with this constraining Classifier can be substituted; otherwise, it must be either this Classifier or one of its specializations. If this property is empty, there are no constraints on the Classifier that can be used as an argument.
	///

	mutable std::shared_ptr<UML::Classification::Classifier>	_parameteredElement;
	///
	/// @var parameteredElement
	/// @description
	/// Attribute parameteredElement has the following properties:
	///   Redefines attribute UML::CommonStructure::TemplateParameter::_parameteredElement
	///
	/// The Classifier exposed by this ClassifierTemplateParameter.
	///

public:
	ClassifierTemplateParameter(void);
	///
	/// @var allowSubstitutable
	/// @description
	/// Attribute allowSubstitutable has no special properties.
	///
	/// Constrains the required relationship between an actual parameter and the parameteredElement for this formal parameter.
	///
	virtual bool 	getAllowSubstitutable(void) const;

	virtual void	setAllowSubstitutable(bool newAllowSubstitutable);
	virtual void	clearAllowSubstitutable(void);

	///
	/// @var constrainingClassifier
	/// @description
	/// Attribute constrainingClassifier has no special properties.
	///
	/// The classifiers that constrain the argument that can be used for the parameter. If the allowSubstitutable attribute is true, then any Classifier that is compatible with this constraining Classifier can be substituted; otherwise, it must be either this Classifier or one of its specializations. If this property is empty, there are no constraints on the Classifier that can be used as an argument.
	///
	virtual const std::vector<std::shared_ptr<UML::Classification::Classifier>> & 	getConstrainingClassifier(void) const;

	virtual void	addConstrainingClassifier(std::shared_ptr<UML::Classification::Classifier> newConstrainingClassifier);
	virtual void	removeConstrainingClassifier(std::shared_ptr<UML::Classification::Classifier> oldConstrainingClassifier);
	virtual void	clearConstrainingClassifier(void);

	///
	/// @var parameteredElement
	/// @description
	/// Attribute parameteredElement has the following properties:
	///   Redefines attribute UML::CommonStructure::TemplateParameter::_parameteredElement
	///
	/// The Classifier exposed by this ClassifierTemplateParameter.
	///
	virtual std::shared_ptr<UML::Classification::Classifier> 	getParameteredElementRedefined(void) const;

	virtual void	setParameteredElementRedefined(std::shared_ptr<UML::Classification::Classifier> newParameteredElement);
	virtual void	clearParameteredElementRedefined(void);

};

} // Classification
} // UML

#endif // UML_CLASSIFICATION_CLASSIFIERTEMPLATEPARAMETER
