///
/// @header UML::Actions::ReclassifyObjectAction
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
/// @class ReclassifyObjectAction
///
/// @description
///
/// A ReclassifyObjectAction is an Action that changes the Classifiers that classify an object.
///
/// Rule:  input_pin
/// Description:
///	The object InputPin has no type.
/// Body:
///	object.type = null
///
/// Rule:  classifier_not_abstract
/// Description:
///	None of the newClassifiers may be abstract.
/// Body:
///	not newClassifier->exists(isAbstract)
///
/// Rule:  multiplicity
/// Description:
///	The multiplicity of the object InputPin is 1..1.
/// Body:
///	object.is(1,1)
///

#ifndef UML_ACTIONS_RECLASSIFYOBJECTACTION
#define UML_ACTIONS_RECLASSIFYOBJECTACTION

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
		class InputPin;
	}
}

namespace UML
{
namespace Actions
{

class ReclassifyObjectAction :
  public virtual Action
{
protected:
	bool	_isReplaceAll;
	///
	/// @var isReplaceAll
	/// @description
	/// Attribute isReplaceAll has no special properties.
	///
	/// Specifies whether existing Classifiers should be removed before adding the new Classifiers.
	///

	mutable std::vector<std::shared_ptr<UML::Classification::Classifier>>	_newClassifier;
	///
	/// @var newClassifier
	/// @description
	/// Attribute newClassifier has no special properties.
	///
	/// A set of Classifiers to be added to the Classifiers of the given object.
	///

	mutable std::shared_ptr<UML::Actions::InputPin>	_object;
	///
	/// @var object
	/// @description
	/// Attribute object has the following properties:
	///   Subsets attribute UML::Actions::Action::input
	///
	/// The InputPin that holds the object to be reclassified.
	///

	mutable std::vector<std::shared_ptr<UML::Classification::Classifier>>	_oldClassifier;
	///
	/// @var oldClassifier
	/// @description
	/// Attribute oldClassifier has no special properties.
	///
	/// A set of Classifiers to be removed from the Classifiers of the given object.
	///

public:
	ReclassifyObjectAction(void);
	///
	/// @var isReplaceAll
	/// @description
	/// Attribute isReplaceAll has no special properties.
	///
	/// Specifies whether existing Classifiers should be removed before adding the new Classifiers.
	///
	virtual bool 	getIsReplaceAll(void) const;

	virtual void	setIsReplaceAll(bool newIsReplaceAll);
	virtual void	clearIsReplaceAll(void);

	///
	/// @var newClassifier
	/// @description
	/// Attribute newClassifier has no special properties.
	///
	/// A set of Classifiers to be added to the Classifiers of the given object.
	///
	virtual const std::vector<std::shared_ptr<UML::Classification::Classifier>> & 	getNewClassifier(void) const;

	virtual void	addNewClassifier(std::shared_ptr<UML::Classification::Classifier> newNewClassifier);
	virtual void	removeNewClassifier(std::shared_ptr<UML::Classification::Classifier> oldNewClassifier);
	virtual void	clearNewClassifier(void);

	///
	/// @var object
	/// @description
	/// Attribute object has the following properties:
	///   Subsets attribute UML::Actions::Action::input
	///
	/// The InputPin that holds the object to be reclassified.
	///
	virtual std::shared_ptr<UML::Actions::InputPin> 	getObject(void) const;

	virtual void	setObject(std::shared_ptr<UML::Actions::InputPin> newObject);
	virtual void	clearObject(void);

	///
	/// @var oldClassifier
	/// @description
	/// Attribute oldClassifier has no special properties.
	///
	/// A set of Classifiers to be removed from the Classifiers of the given object.
	///
	virtual const std::vector<std::shared_ptr<UML::Classification::Classifier>> & 	getOldClassifier(void) const;

	virtual void	addOldClassifier(std::shared_ptr<UML::Classification::Classifier> newOldClassifier);
	virtual void	removeOldClassifier(std::shared_ptr<UML::Classification::Classifier> oldOldClassifier);
	virtual void	clearOldClassifier(void);

};

} // Actions
} // UML

#endif // UML_ACTIONS_RECLASSIFYOBJECTACTION
