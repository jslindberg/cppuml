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

#include <ClassifierTemplateParameter.h>

#include <Classifier.h>

UML::Classification::ClassifierTemplateParameter::ClassifierTemplateParameter(void) :
  _allowSubstitutable(false)
{
}

bool UML::Classification::ClassifierTemplateParameter::getAllowSubstitutable(void) const
{
	return _allowSubstitutable;
}

void UML::Classification::ClassifierTemplateParameter::setAllowSubstitutable(bool newAllowSubstitutable)
{
	_allowSubstitutable	= newAllowSubstitutable;
}

void UML::Classification::ClassifierTemplateParameter::clearAllowSubstitutable(void)
{
	_allowSubstitutable	= false;
}

const std::vector<std::shared_ptr<UML::Classification::Classifier>> & UML::Classification::ClassifierTemplateParameter::getConstrainingClassifier(void) const
{
	return _constrainingClassifier;
}

void UML::Classification::ClassifierTemplateParameter::addConstrainingClassifier(std::shared_ptr<UML::Classification::Classifier> newConstrainingClassifier)
{
	for (std::vector<std::shared_ptr<UML::Classification::Classifier>>::iterator i = _constrainingClassifier.begin();
	  i != _constrainingClassifier.end();
	  i++)
		if (*i == newConstrainingClassifier)
			return;

	_constrainingClassifier.push_back(newConstrainingClassifier);
}

void UML::Classification::ClassifierTemplateParameter::removeConstrainingClassifier(std::shared_ptr<UML::Classification::Classifier> oldConstrainingClassifier)
{
	for (std::vector<std::shared_ptr<UML::Classification::Classifier>>::iterator i = _constrainingClassifier.begin();
	  i != _constrainingClassifier.end();
	  i++)
		if (*i == oldConstrainingClassifier)
		{
			_constrainingClassifier.erase(i);
			return;
		}
}

void UML::Classification::ClassifierTemplateParameter::clearConstrainingClassifier(void)
{
	_constrainingClassifier.clear();
}

std::shared_ptr<UML::Classification::Classifier> UML::Classification::ClassifierTemplateParameter::getParameteredElementRedefined(void) const
{
	return std::dynamic_pointer_cast<UML::Classification::Classifier>(getParameteredElement());
}

void UML::Classification::ClassifierTemplateParameter::setParameteredElementRedefined(std::shared_ptr<UML::Classification::Classifier> newParameteredElement)
{
	UML::CommonStructure::TemplateParameter::setParameteredElement(newParameteredElement);
}

void UML::Classification::ClassifierTemplateParameter::clearParameteredElementRedefined(void)
{
	UML::CommonStructure::TemplateParameter::clearParameteredElement();
}
