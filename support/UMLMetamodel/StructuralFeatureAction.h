///
/// @header UML::Actions::StructuralFeatureAction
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
/// @class StructuralFeatureAction
///
/// @description
///
/// StructuralFeatureAction is an abstract class for all Actions that operate on StructuralFeatures.
///
/// Rule:  multiplicity
/// Description:
///	The multiplicity of the object InputPin must be 1..1.
/// Body:
///	object.is(1,1)
///
/// Rule:  object_type
/// Description:
///	The structuralFeature must either be an owned or inherited feature of the type of the object InputPin, or it must be an owned end of a binary Association whose opposite end had as a type to which the type of the object InputPin conforms.
/// Body:
///	object.type.oclAsType(Classifier).allFeatures()->includes(structuralFeature) or
///		object.type.conformsTo(structuralFeature.oclAsType(Property).opposite.type)
///
/// Rule:  visibility
/// Description:
///	The visibility of the structuralFeature must allow access from the object performing the ReadStructuralFeatureAction.
/// Body:
///	structuralFeature.visibility = VisibilityKind::public or
///	_'context'.allFeatures()->includes(structuralFeature) or
///	structuralFeature.visibility=VisibilityKind::protected and
///	_'context'.conformsTo(structuralFeature.oclAsType(Property).opposite.type.oclAsType(Classifier))
///
/// Rule:  not_static
/// Description:
///	The structuralFeature must not be static.
/// Body:
///	not structuralFeature.isStatic
///
/// Rule:  one_featuring_classifier
/// Description:
///	The structuralFeature must have exactly one featuringClassifier.
/// Body:
///	structuralFeature.featuringClassifier->size() = 1
///

#ifndef UML_ACTIONS_STRUCTURALFEATUREACTION
#define UML_ACTIONS_STRUCTURALFEATUREACTION

#include <Action.h>
#include <ActionsEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace Actions
	{
		class InputPin;
	}
	namespace Classification
	{
		class StructuralFeature;
	}
}

namespace UML
{
namespace Actions
{

class StructuralFeatureAction :
  public virtual Action
{
protected:
	mutable std::shared_ptr<UML::Actions::InputPin>	_object;
	///
	/// @var object
	/// @description
	/// Attribute object has the following properties:
	///   Subsets attribute UML::Actions::Action::input
	///
	/// The InputPin from which the object whose StructuralFeature is to be read or written is obtained.
	///

	mutable std::shared_ptr<UML::Classification::StructuralFeature>	_structuralFeature;
	///
	/// @var structuralFeature
	/// @description
	/// Attribute structuralFeature has no special properties.
	///
	/// The StructuralFeature to be read or written.
	///

public:
	StructuralFeatureAction(void);
	///
	/// @var object
	/// @description
	/// Attribute object has the following properties:
	///   Subsets attribute UML::Actions::Action::input
	///
	/// The InputPin from which the object whose StructuralFeature is to be read or written is obtained.
	///
	virtual std::shared_ptr<UML::Actions::InputPin> 	getObject(void) const;

	virtual void	setObject(std::shared_ptr<UML::Actions::InputPin> newObject);
	virtual void	clearObject(void);

	///
	/// @var structuralFeature
	/// @description
	/// Attribute structuralFeature has no special properties.
	///
	/// The StructuralFeature to be read or written.
	///
	virtual std::shared_ptr<UML::Classification::StructuralFeature> 	getStructuralFeature(void) const;

	virtual void	setStructuralFeature(std::shared_ptr<UML::Classification::StructuralFeature> newStructuralFeature);
	virtual void	clearStructuralFeature(void);

};

} // Actions
} // UML

#endif // UML_ACTIONS_STRUCTURALFEATUREACTION
