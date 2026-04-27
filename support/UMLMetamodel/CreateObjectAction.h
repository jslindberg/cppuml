///
/// @header UML::Actions::CreateObjectAction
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
/// @class CreateObjectAction
///
/// @description
///
/// A CreateObjectAction is an Action that creates an instance of the specified Classifier.
///
/// Rule:  classifier_not_abstract
/// Description:
///	The classifier cannot be abstract.
/// Body:
///	not classifier.isAbstract 
///
/// Rule:  multiplicity
/// Description:
///	The multiplicity of the result OutputPin is 1..1.
/// Body:
///	result.is(1,1)
///
/// Rule:  classifier_not_association_class
/// Description:
///	The classifier cannot be an AssociationClass.
/// Body:
///	not classifier.oclIsKindOf(AssociationClass)
///
/// Rule:  same_type
/// Description:
///	The type of the result OutputPin must be the same as the classifier of the CreateObjectAction.
/// Body:
///	result.type = classifier
///

#ifndef UML_ACTIONS_CREATEOBJECTACTION
#define UML_ACTIONS_CREATEOBJECTACTION

#include <Action.h>
#include <ActionsEnumerations.h>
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
	namespace Actions
	{
		class OutputPin;
	}
}

namespace UML
{
namespace Actions
{

class CreateObjectAction :
  public virtual Action
{
protected:
	mutable std::shared_ptr<UML::Classification::Classifier>	_classifier;
	///
	/// @var classifier
	/// @description
	/// Attribute classifier has no special properties.
	///
	/// The Classifier to be instantiated.
	///

	mutable std::shared_ptr<UML::Actions::OutputPin>	_result;
	///
	/// @var result
	/// @description
	/// Attribute result has the following properties:
	///   Subsets attribute UML::Actions::Action::output
	///
	/// The OutputPin on which the newly created object is placed.
	///

public:
	CreateObjectAction(void);
	///
	/// @var classifier
	/// @description
	/// Attribute classifier has no special properties.
	///
	/// The Classifier to be instantiated.
	///
	virtual std::shared_ptr<UML::Classification::Classifier> 	getClassifier(void) const;

	virtual void	setClassifier(std::shared_ptr<UML::Classification::Classifier> newClassifier);
	virtual void	clearClassifier(void);

	///
	/// @var result
	/// @description
	/// Attribute result has the following properties:
	///   Subsets attribute UML::Actions::Action::output
	///
	/// The OutputPin on which the newly created object is placed.
	///
	virtual std::shared_ptr<UML::Actions::OutputPin> 	getResult(void) const;

	virtual void	setResult(std::shared_ptr<UML::Actions::OutputPin> newResult);
	virtual void	clearResult(void);

};

} // Actions
} // UML

#endif // UML_ACTIONS_CREATEOBJECTACTION
